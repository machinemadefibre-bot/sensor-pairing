package net.chint.testsensorpairing;

import android.graphics.*;
import android.hardware.Camera;
import android.hardware.camera2.*;
import android.hardware.camera2.params.OutputConfiguration;
import android.hardware.camera2.params.SessionConfiguration;
import android.media.Image;
import android.media.ImageReader;
import android.util.Range;
import android.util.Size;
import android.os.health.SystemHealthManager;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.hardware.display.DisplayManager;
import android.media.ExifInterface;
import android.os.*;
import android.text.TextUtils;
import android.view.*;
import android.widget.*;
import java.io.*;
import java.util.*;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.concurrent.atomic.AtomicBoolean;
import org.json.*;

@SuppressWarnings("deprecation")
final class LiveCamera extends LinearLayout implements SurfaceHolder.Callback,DisplayManager.DisplayListener,SensorEventListener {
    private static final AtomicInteger sequence=new AtomicInteger();
    private static final int GREEN=0xff27e679;
    private final Main main;
    final String tag;
    private final boolean single;
    private final FrameLayout area,box;
    private final LinearLayout header,top,lights;
    private final Button cancel;
    private final SurfaceView surface;
    private final View shutter;
    private boolean firstFrame=true;
    private android.animation.ValueAnimator opening;
    private final Overlay overlay;
    private final Button review;
    private final ImageButton torch;
    private final SeekBar strength;
    private volatile int requestedStrength;
    private final Runnable adjustStrength=cameraWork(this::applyStrength);
    private final TextView caption;
    private final DisplayManager displays;
    private final Paint trayPaint=new Paint(Paint.ANTI_ALIAS_FLAG);
    private final int slots,face,trayWidth;
    private int reviewId,scanned;
    private final HandlerThread thread=new HandlerThread("Preview");
    private final Handler camera;
    private volatile boolean closed;
    private volatile Frame input;

    // The camera thread owns the lens, NV21 buffer pool and last analysed frame.
    private final Camera.CameraInfo info=new Camera.CameraInfo();
    private final ArrayDeque<byte[]> free=new ArrayDeque<>();
    private Camera lens;
    private SensorManager sensors;
    private volatile Gyro gyro;
    private HandlerThread motionThread;
    private Handler motionHandler;
    private long imageTime;
    private int width,height,rotation,previewWidth,previewHeight;
    private float fieldRatio=1;
    private double focal;
    private boolean bright,queued,skipQueued,finishing;
    private Frame decoded;
    private File output;

    private static final class Mark {
        int slot;
        float x,y,radius,u,v,sentX,sentY;
        boolean lit,observed;
        CodeTrack track;
        volatile CodeTrack dot;
    }
    // Fit the small change in pose between two previews from verified
    // symbols. A projected dot never votes for its own position.
    private static final class Motion {
        double a=1,b,dx,dy;
        boolean valid;
        float mapX(float x,float y){return (float)(a*x-b*y+dx);}
        float mapY(float x,float y){return (float)(b*x+a*y+dy);}
        void fit(Mark[] marks,boolean sinceSent){
            double sx=0,sy=0,su=0,sv=0,spread=0,dot=0,cross=0;
            int n=0;
            for(Mark m:marks)if(m.lit && m.track!=null){
                double x=sinceSent?m.sentX:m.x,y=sinceSent?m.sentY:m.y;
                sx+=x;sy+=y;su+=m.u;sv+=m.v;n++;
                spread+=x*x+y*y;
                dot+=x*m.u+y*m.v;
                cross+=x*m.v-y*m.u;
            }
            valid=n>0;
            if(!valid)return;
            double d=spread*n-sx*sx-sy*sy;
            if(n>1 && d>0){
                a=(dot*n-sx*su-sy*sv)/d;
                b=(cross*n-sx*sv+sy*su)/d;
            }
            dx=(su-a*sx+b*sy)/n;dy=(sv-b*sx-a*sy)/n;
            for(Mark m:marks)if(m.lit && m.track!=null){
                float x=sinceSent?m.sentX:m.x,y=sinceSent?m.sentY:m.y;
                if(Math.hypot(mapX(x,y)-m.u,mapY(x,y)-m.v)>m.radius)valid=false;
            }
        }
    }
    private final class Frame {
        final int id=sequence.incrementAndGet();
        final byte[] data;
        final long stamp;
        long exposure;
        Gyro.Pose pose;
        String anchors;
        final Motion motion=new Motion();
        Mark[] marks;
        // Early reads can replace or withdraw a dot, never a decoder anchor.
        final Map<Integer,CodeTrack> tentative=new LinkedHashMap<>();
        void addDots(JSONArray updates)throws JSONException{
            if(updates.length()==0){
                tentative.clear();
                if(decoded!=null)for(Mark m:decoded.marks)m.dot=null;
            }
            for(int i=0;i<updates.length();i++){
                JSONArray p=updates.getJSONArray(i);
                int slot=p.getInt(0);
                if(decoded!=null)for(Mark m:decoded.marks)if(m.slot==slot)m.dot=null;
                if(p.length()==1)tentative.remove(slot);
                else tentative.put(slot,new CodeTrack(data,width,height,(float)p.getDouble(1),
                    (float)p.getDouble(2),(float)p.getDouble(3)).dot());
            }
        }
        boolean ready,requested,confirm,matched,swap,anchored,lost,waiting,holding;
        Frame(byte[] data,long stamp){this.data=data;this.stamp=stamp;}
        void positions(String json,Frame prior)throws JSONException{
            JSONArray list=new JSONArray(json);
            marks=new Mark[list.length()];
            Motion advance=new Motion();
            if(anchored && !lost)advance.fit(prior.marks,true);
            for(int i=0;i<marks.length;i++){
                JSONArray p=list.getJSONArray(i);
                Mark m=marks[i]=new Mark();
                m.x=(float)p.getDouble(0);m.y=(float)p.getDouble(1);
                m.radius=(float)p.getDouble(2);
                m.lit=p.optBoolean(3,true);
                m.slot=p.optInt(4,-1);
                m.observed=p.optBoolean(5,true);
                if(m.observed){
                    m.track=new CodeTrack(data,width,height,m.x,m.y,m.radius);
                    if(m.lit)m.dot=m.track.dot();
                    if(advance.valid)m.track.predict(advance.mapX(m.x,m.y),advance.mapY(m.x,m.y));
                }else if(advance.valid && m.lit){
                    // A remembered slot can keep a continuous track. Never
                    // build a new template from an estimated position.
                    for(Mark old:prior.marks)if(old.slot==m.slot && old.lit && old.track!=null &&
                            Math.hypot(old.sentX-m.x,old.sentY-m.y)<=m.radius){
                        m.track=old.track;m.dot=old.dot;m.x=old.sentX;m.y=old.sentY;
                        break;
                    }
                }
            }
        }
        boolean shows(int slot){
            for(Mark m:marks)if(m.slot==slot && m.dot!=null)return true;
            return false;
        }
        boolean withdraws(Frame prior){
            for(int slot:tentative.keySet())if(!shows(slot))return true;
            if(prior!=null)for(Mark m:prior.marks)if(m.dot!=null && !shows(m.slot))return true;
            return false;
        }
        String matches(){
            StringBuilder out=new StringBuilder("[");
            for(Mark m:marks)if(m.lit && m.track!=null){
                m.sentX=m.u;m.sentY=m.v;
                if(out.length()>1)out.append(',');
                out.append('[').append(m.slot).append(',').append(m.u).append(',').append(m.v).append(']');
            }
            return out.append(']').toString();
        }
        void match(byte[] preview){
            boolean live=false,intact=true;
            float[] points=new float[2];
            for(Mark m:marks){
                if(m.track!=null && m.track.locate(preview,points,0)){
                    m.u=points[0];m.v=points[1];live=true;
                }else{
                    m.track=null;
                    if(m.observed)intact=false;
                }
            }
            motion.fit(marks,false);
            matched=live && intact && (single || motion.valid);
        }
        float[] dots(byte[] preview){
            float[] points=new float[marks.length*2];
            int n=0;
            for(Mark m:marks)if(m.lit){
                if(preview==null){
                    if(m.observed){points[n++]=m.x;points[n++]=m.y;}
                }else{
                    CodeTrack dot=m.dot;
                    if(dot!=null && dot.locate(preview,points,n))n+=2;
                }
            }
            return n==points.length?points:Arrays.copyOf(points,n);
        }
    }
    private int dp(int n){return Math.round(n*getResources().getDisplayMetrics().density);}
    private void fitHeader(TextView text){
        text.setMaxLines(1);
        text.setAutoSizeTextTypeUniformWithConfiguration(dp(12),Math.max(dp(13),Math.round(text.getTextSize())),
            1,android.util.TypedValue.COMPLEX_UNIT_PX);
    }
    private Button control(String label,OnClickListener click){
        Button button=new Button(main,null,android.R.attr.borderlessButtonStyle);
        button.setText(label);button.setTextSize(17);button.setTextColor(Color.WHITE);
        button.setOnClickListener(click);
        return button;
    }
    LiveCamera(Main main,String tag,boolean single,int slots){
        super(main);
        this.main=main;this.tag=tag;this.single=single;
        face=slots>>>29;
        trayWidth=face==0?430:460;
        this.slots=slots | (15<<25);
        thread.start();camera=new Handler(thread.getLooper());
        displays=main.getSystemService(DisplayManager.class);
        setOrientation(VERTICAL);setKeepScreenOn(true);setClickable(true);
        setBackgroundColor(Color.BLACK);
        header=new LinearLayout(main);
        header.setLayoutDirection(LAYOUT_DIRECTION_LTR);
        header.setBaselineAligned(false);
        addView(header,-1,-2);
        top=new LinearLayout(main);
        top.setLayoutDirection(LAYOUT_DIRECTION_LTR);
        cancel=control("取消",v->main.endLive(this,"",0,null));
        cancel.setPadding(0,0,0,0);
        fitHeader(cancel);
        top.addView(cancel,dp(84),-1);
        caption=new TextView(main);
        caption.setTextSize(17);caption.setTextColor(Color.WHITE);
        caption.setGravity(Gravity.CENTER);fitHeader(caption);
        caption.setEllipsize(TextUtils.TruncateAt.END);
        top.addView(caption,new LayoutParams(0,-1,1));
        caption("",0);
        header.addView(top,-1,dp(48));
        area=new FrameLayout(main){
            @Override protected void onMeasure(int w,int h){
                fit(MeasureSpec.getSize(w),MeasureSpec.getSize(h));
                super.onMeasure(w,h);
            }
        };
        box=new FrameLayout(main);
        surface=new SurfaceView(main);
        surface.getHolder().addCallback(this);
        box.addView(surface);
        shutter=new View(main);
        shutter.setBackgroundColor(0xff202522);
        box.addView(shutter);
        overlay=new Overlay();
        box.addView(overlay);
        area.addView(box,new FrameLayout.LayoutParams(-1,-1,Gravity.BOTTOM|Gravity.CENTER_HORIZONTAL));

        review=control("核验",v->tap(reviewId));
        review.setTextColor(GREEN);review.setVisibility(INVISIBLE);
        review.setPadding(0,0,0,0);
        fitHeader(review);
        lights=new LinearLayout(main);
        lights.setLayoutDirection(LAYOUT_DIRECTION_LTR);
        lights.setPadding(dp(8),0,0,0);
        torch=new ImageButton(main,null,android.R.attr.borderlessButtonStyle){
            private final Paint ink=new Paint(Paint.ANTI_ALIAS_FLAG);
            private final Path bolt=new Path();
            @Override protected void onDraw(Canvas c){
                super.onDraw(c);
                c.save();
                c.translate(getWidth()*.5f,getHeight()*.5f);
                float unit=getResources().getDisplayMetrics().density;
                c.scale(unit,unit);
                bolt.rewind();
                bolt.moveTo(3,-12);bolt.lineTo(-8,2);bolt.lineTo(-1,2);
                bolt.lineTo(-3,12);bolt.lineTo(8,-2);bolt.lineTo(1,-2);bolt.close();
                ink.setStrokeJoin(Paint.Join.ROUND);
                ink.setStrokeWidth(1.8f);
                ink.setStyle(isSelected()?Paint.Style.FILL_AND_STROKE:Paint.Style.STROKE);
                ink.setColor(isSelected()?GREEN:Color.WHITE);
                c.drawPath(bolt,ink);
                c.restore();
            }
        };
        torch.setVisibility(INVISIBLE);
        torch.setOnClickListener(v->requestLight(!torch.isSelected()));
        lights.addView(torch,dp(48),-1);
        top.addView(review,dp(84),-1);
        strength=new SeekBar(main){
            private final Paint ink=new Paint(Paint.ANTI_ALIAS_FLAG);
            @Override protected synchronized void onDraw(Canvas c){
                int count=getMax()-getMin();
                float start=getPaddingLeft(),length=getWidth()-start-getPaddingRight();
                if(count<=0 || length<=0)return;
                float y=getHeight()*.5f,unit=getResources().getDisplayMetrics().density;
                float selected=start+length*(getProgress()-getMin())/count;
                ink.setStrokeCap(Paint.Cap.ROUND);
                ink.setStrokeWidth(unit*1.5f);
                ink.setColor(0xff656d69);
                c.drawLine(start,y,start+length,y,ink);
                ink.setColor(GREEN);
                c.drawLine(start,y,selected,y,ink);
                c.drawCircle(selected,y,6*unit,ink);
            }
        };
        strength.setVisibility(GONE);
        strength.setTickMark(null);
        strength.setBackground(null);
        strength.setThumb(null);
        strength.setThumbOffset(0);
        strength.setPadding(dp(8),0,dp(8),0);
        strength.setContentDescription("补光亮度");
        strength.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener(){
            @Override public void onProgressChanged(SeekBar bar,int value,boolean user){
                if(user && torch.isSelected() && bar.getVisibility()==VISIBLE)requestLight(true);
            }
            @Override public void onStartTrackingTouch(SeekBar bar){}
            @Override public void onStopTrackingTouch(SeekBar bar){}
        });
        lights.addView(strength,new LayoutParams(0,-1,1));
        LayoutParams rail=new LayoutParams(-1,dp(48));
        rail.rightMargin=single?dp(16):dp(64);
        header.addView(lights,rail);
        addView(area,new LayoutParams(-1,0,1));
    }

    @Override protected void onMeasure(int widthSpec,int heightSpec){
        int w=Math.max(0,MeasureSpec.getSize(widthSpec)-getPaddingLeft()-getPaddingRight());
        int h=Math.max(0,MeasureSpec.getSize(heightSpec)-getPaddingTop()-getPaddingBottom());
        LayoutParams controls=(LayoutParams)top.getLayoutParams();
        LayoutParams rail=(LayoutParams)lights.getLayoutParams();
        // Keep space for both actions, the status, torch, slider and tray.
        int remaining=w-rail.rightMargin;
        boolean row=w>h && remaining>=dp(400);
        header.setOrientation(row?HORIZONTAL:VERTICAL);
        controls.width=row?Math.max(dp(224),remaining*3/5):w;
        rail.width=Math.max(0,remaining-(row?controls.width:0));
        int button=Math.min(dp(84),Math.max(dp(48),(controls.width-dp(96))/2));
        cancel.getLayoutParams().width=review.getLayoutParams().width=button;
        super.onMeasure(widthSpec,heightSpec);
    }

    void expand(RectF origin){
        if(origin.isEmpty() || !android.animation.ValueAnimator.areAnimatorsEnabled())return;
        setClipBounds(new Rect());
        addOnLayoutChangeListener(new OnLayoutChangeListener(){
            @Override public void onLayoutChange(View view,int l,int t,int r,int b,int ol,int ot,int or,int ob){
                removeOnLayoutChangeListener(this);
                transformBounds(origin,1,0,250,new android.view.animation.PathInterpolator(.05f,.7f,.1f,1));
            }
        });
    }
    private void transformBounds(RectF origin,float from,float to,long duration,android.view.animation.Interpolator curve){
        Rect bounds=new Rect();
        opening=android.animation.ValueAnimator.ofFloat(from,to);
        opening.setDuration(duration);
        opening.setInterpolator(curve);
        opening.addUpdateListener(animation->{
            float q=origin.isEmpty()?0:(float)animation.getAnimatedValue();
            int w=getWidth(),h=getHeight();
            bounds.set(Math.round(w*origin.left*q),Math.round(h*origin.top*q),
                w-Math.round(w*(1-origin.right)*q),h-Math.round(h*(1-origin.bottom)*q));
            setClipBounds(q==0?null:bounds);
        });
        opening.start();
    }
    void collapse(RectF origin,Runnable remove){
        if(origin.isEmpty() || !isLaidOut() || !android.animation.ValueAnimator.areAnimatorsEnabled()){
            remove.run();return;
        }
        float q=opening==null?0:(float)opening.getAnimatedValue();
        android.view.animation.PathInterpolator curve=new android.view.animation.PathInterpolator(.3f,0,.8f,.15f);
        transformBounds(origin,q,1,200,curve);
        animate().translationX(0).translationY(0).scaleX(1).scaleY(1).setDuration(200)
            .setInterpolator(curve).withEndAction(remove).start();
    }

    private interface Work {void run()throws IOException,JSONException;}
    private void submit(Work task){camera.post(cameraWork(task));}
    private Runnable cameraWork(Work task){
        return ()->{
            if(closed || finishing)return;
            try{task.run();}
            catch(IOException | JSONException | RuntimeException e){
                fail(output==null?"实时取景失败":"相机照片保存失败");
            }
        };
    }
    private void fail(String message){
        main.runOnUiThread(()->main.endLive(this,"",0,message));
    }
    // At most one pending UI delivery per visual stream. Control and
    // recognition callbacks retain their original ordering.
    private final class Latest {
        private final java.util.concurrent.atomic.AtomicReference<Runnable> update=
            new java.util.concurrent.atomic.AtomicReference<>();
        void post(Runnable next){
            if(update.getAndSet(next)==null)ui(()->update.getAndSet(null).run());
        }
    }
    private final Latest reviewUpdate=new Latest(),opticalUpdate=new Latest();
    private void ui(Runnable task){
        main.runOnUiThread(()->{if(!closed)task.run();});
    }
    private Camera openCamera(){
        for(int i=0;i<Camera.getNumberOfCameras();i++){
            Camera.getCameraInfo(i,info);
            if(info.facing==Camera.CameraInfo.CAMERA_FACING_BACK)return Camera.open(i);
        }
        Camera.getCameraInfo(0,info);
        return Camera.open(0);
    }
    private int previewRotation(int display){
        int sensor=info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT?-info.orientation:info.orientation;
        return (sensor-display+720)%360;
    }
    private boolean focusAndLight(Camera.Parameters p){
        List<String> focus=p.getSupportedFocusModes();
        if(focus.contains(Camera.Parameters.FOCUS_MODE_CONTINUOUS_PICTURE))
            p.setFocusMode(Camera.Parameters.FOCUS_MODE_CONTINUOUS_PICTURE);
        else if(focus.contains(Camera.Parameters.FOCUS_MODE_CONTINUOUS_VIDEO))
            p.setFocusMode(Camera.Parameters.FOCUS_MODE_CONTINUOUS_VIDEO);
        List<String> modes=p.getSupportedFlashModes();
        boolean light=modes!=null && modes.contains(Camera.Parameters.FLASH_MODE_TORCH);
        if(light)p.setFlashMode(bright?Camera.Parameters.FLASH_MODE_TORCH:Camera.Parameters.FLASH_MODE_OFF);
        return light;
    }
    private static final int DISPLAY_FPS=60;
    private float previousRate;
    private boolean rateApplied,previousBoost;
    @Override public void surfaceCreated(SurfaceHolder holder){
        if(closed)return;
        float rate=Math.min(DISPLAY_FPS,getDisplay().getRefreshRate());
        Window window=main.getWindow();
        WindowManager.LayoutParams attrs=window.getAttributes();
        previousRate=attrs.preferredRefreshRate;
        attrs.preferredRefreshRate=rate;
        if(Build.VERSION.SDK_INT>=36){
            previousBoost=attrs.getFrameRateBoostOnTouchEnabled();
            attrs.setFrameRateBoostOnTouchEnabled(false);
            setRequestedFrameRate(rate);
            overlay.setRequestedFrameRate(rate);
        }
        rateApplied=true;
        window.setAttributes(attrs);
        if(Build.VERSION.SDK_INT>=30)holder.getSurface().setFrameRate(rate,Surface.FRAME_RATE_COMPATIBILITY_DEFAULT);
        displays.registerDisplayListener(this,null);
        int display=getDisplay().getRotation()*90;
        submit(()->{
            displayAngle=display;
            modern=new Modern();
            modern.start();
        });
    }
    private void startLegacy(SurfaceHolder holder)throws IOException{
        lens=openCamera();
        lens.setErrorCallback((error,c)->fail("相机不可用"));
        lens.setPreviewDisplay(holder);
        Camera.Parameters p=lens.getParameters();
        Camera.Size size=Collections.max(p.getSupportedPreviewSizes(),Comparator
            .<Camera.Size>comparingDouble(s->Math.min(Math.min(s.width,s.height),
                Math.max(s.width,s.height)*(single?1.:trayWidth/512.)))
            .thenComparingInt(s->-s.width*s.height));
        previewWidth=width=size.width;previewHeight=height=size.height;fieldRatio=1;
        p.setPreviewSize(width,height);
        p.setPreviewFormat(ImageFormat.NV21);
        boolean light=focusAndLight(p);
        lens.setParameters(p);
        double angle=lens.getParameters().getHorizontalViewAngle();
        focal=angle>0 && angle<180 ? width/(2*Math.tan(Math.toRadians(angle)*.5)) : 0;
        if(light)showLight(1,1);
        orient(displayAngle);
        lens.setPreviewCallbackWithBuffer((data,c)->{
            // Camera1 provides no exposure timestamp. Mark arrival before
            // the work queue, using the same clock as SensorEvent.timestamp.
            long time=SystemClock.elapsedRealtimeNanos();
            submit(()->preview(data,time));
        });
        lens.startPreview();
        startGyro();
        requestFrame();
    }
    private volatile Modern modern;
    private int displayAngle;
    private boolean quitAfterOpen;
    private final class Modern extends CameraDevice.StateCallback {
        final CameraManager manager=main.getSystemService(CameraManager.class);
        final SurfaceHolder holder=surface.getHolder();
        CameraDevice device;
        CameraCaptureSession session;
        CameraCharacteristics caps;
        ImageReader reader;
        Range<Integer> fps;
        boolean boost,priority,fast,opening,retry,awaitingDevice;
        boolean usePreview,tagged,stabilize,realtime;
        int maxLevel=1,level=1,metered;
        long lastSwitch,gyroStart;
        CaptureRequest current;
        String id;

        boolean active(){return modern==this && !closed && !finishing;}
        boolean has(int[] values,int target){
            if(values!=null)for(int v:values)if(v==target)return true;
            return false;
        }
        void start(){
            try{
                for(String name:manager.getCameraIdList()){
                    caps=manager.getCameraCharacteristics(name);
                    if(!Integer.valueOf(CameraCharacteristics.LENS_FACING_BACK).equals(caps.get(CameraCharacteristics.LENS_FACING)))continue;
                    id=name;
                    break;
                }
                if(id==null){fallback();return;}
                Range<Integer>[] ranges=caps.get(CameraCharacteristics.CONTROL_AE_AVAILABLE_TARGET_FPS_RANGES);
                if(ranges!=null)for(Range<Integer> r:ranges)
                    if(r.getUpper()<=30 && (fps==null || r.getUpper()>fps.getUpper() ||
                        (r.getUpper().equals(fps.getUpper()) && r.getLower()<fps.getLower())))fps=r;
                long[] uses=Build.VERSION.SDK_INT>=33?caps.get(CameraCharacteristics.SCALER_AVAILABLE_STREAM_USE_CASES):null;
                if(uses!=null)for(long use:uses)
                    if(use==CameraCharacteristics.SCALER_AVAILABLE_STREAM_USE_CASES_PREVIEW)usePreview=true;
                realtime=Integer.valueOf(CameraCharacteristics.SENSOR_INFO_TIMESTAMP_SOURCE_REALTIME)
                    .equals(caps.get(CameraCharacteristics.SENSOR_INFO_TIMESTAMP_SOURCE));
                stabilize=Build.VERSION.SDK_INT>=33 && fps!=null && has(caps.get(CameraCharacteristics.CONTROL_AVAILABLE_VIDEO_STABILIZATION_MODES),
                    CaptureRequest.CONTROL_VIDEO_STABILIZATION_MODE_PREVIEW_STABILIZATION);
                if(Build.VERSION.SDK_INT>=35 && Boolean.TRUE.equals(caps.get(CameraCharacteristics.FLASH_INFO_AVAILABLE))){
                    Integer torchMax=caps.get(CameraCharacteristics.FLASH_TORCH_STRENGTH_MAX_LEVEL);
                    Integer initial=caps.get(CameraCharacteristics.FLASH_TORCH_STRENGTH_DEFAULT_LEVEL);
                    if(torchMax!=null && torchMax>1 && caps.getAvailableCaptureRequestKeys().contains(CaptureRequest.FLASH_STRENGTH_LEVEL)){
                        maxLevel=torchMax;
                        level=initial==null?1:Math.max(1,Math.min(initial,maxLevel));
                    }
                }
                boost=Build.VERSION.SDK_INT>=35 && fps!=null && has(caps.get(CameraCharacteristics.CONTROL_AE_AVAILABLE_MODES),
                    CaptureRequest.CONTROL_AE_MODE_ON_LOW_LIGHT_BOOST_BRIGHTNESS_PRIORITY);
                if(Build.VERSION.SDK_INT>=36){
                    Range<Long> times=caps.get(CameraCharacteristics.SENSOR_INFO_EXPOSURE_TIME_RANGE);
                    priority=times!=null && times.contains(SHUTTER) && caps.get(CameraCharacteristics.SENSOR_INFO_SENSITIVITY_RANGE)!=null &&
                        has(caps.get(CameraCharacteristics.CONTROL_AE_AVAILABLE_PRIORITY_MODES),
                            CaptureRequest.CONTROL_AE_PRIORITY_MODE_SENSOR_EXPOSURE_TIME_PRIORITY);
                }
                android.hardware.camera2.params.StreamConfigurationMap map=caps.get(CameraCharacteristics.SCALER_STREAM_CONFIGURATION_MAP);
                List<Size> outputs=Arrays.asList(map.getOutputSizes(SurfaceHolder.class));
                outputs.sort(Comparator.comparingDouble(s->Math.hypot(s.getWidth()-1920,s.getHeight()-1080)));
                boolean fits=outputs.stream().anyMatch(s->s.getWidth()<=1920 && s.getHeight()<=1080);
                // Regular YUV streams share the repeating request. Slow still-only modes would stall preview.
                List<Size> scans=Arrays.asList(map.getOutputSizes(ImageFormat.YUV_420_888));
                scans.sort(Comparator.comparingLong((Size s)->(long)s.getWidth()*s.getHeight()).reversed());
                Runtime runtime=Runtime.getRuntime();
                long heap=runtime.maxMemory()-runtime.totalMemory()+runtime.freeMemory();
                for(Size scan:scans){
                    long bytes=(long)scan.getWidth()*scan.getHeight()*3/2;
                    if(bytes*3>heap)continue;
                    for(Size preview:outputs)
                        if(!fits || (preview.getWidth()<=1920 && preview.getHeight()<=1080))
                            sizes.add(new android.util.Pair<>(preview,scan));
                }
                nextSize();
            }catch(CameraAccessException | RuntimeException e){fallback();}
        }
        final ArrayDeque<android.util.Pair<Size,Size>> sizes=new ArrayDeque<>();
        void nextSize(){
            if(!active())return;
            if(reader!=null){reader.close();reader=null;}
            android.util.Pair<Size,Size> best=sizes.poll();
            if(best==null){fallback();return;}
            tagged=usePreview;
            opening=false;
            previewWidth=best.first.getWidth();previewHeight=best.first.getHeight();
            width=best.second.getWidth();height=best.second.getHeight();
            // Both outputs are centered crops of the same sensor field.
            Rect sensor=caps.get(CameraCharacteristics.SENSOR_INFO_ACTIVE_ARRAY_SIZE);
            float scanScale=Math.max((float)width/sensor.width(),(float)height/sensor.height());
            float previewScale=Math.max((float)previewWidth/sensor.width(),(float)previewHeight/sensor.height());
            fieldRatio=previewScale/scanScale;
            info.orientation=caps.get(CameraCharacteristics.SENSOR_ORIENTATION);
            info.facing=Camera.CameraInfo.CAMERA_FACING_BACK;
            android.util.SizeF physical=caps.get(CameraCharacteristics.SENSOR_INFO_PHYSICAL_SIZE);
            float[] lenses=caps.get(CameraCharacteristics.LENS_INFO_AVAILABLE_FOCAL_LENGTHS);
            if(physical!=null && lenses!=null && lenses.length>0)focal=scanScale*sensor.width()*lenses[0]/physical.getWidth();
            orient(displayAngle);
            ui(()->{
                if(modern!=this)return;
                holder.setFixedSize(previewWidth,previewHeight);
                Rect bounds=holder.getSurfaceFrame();
                surfaceChanged(holder,0,bounds.width(),bounds.height());
            });
        }
        void open(){
            if(opening)return;
            opening=true;
            if(device!=null){configure();return;}
            try{manager.openCamera(id,this,camera);awaitingDevice=true;}
            catch(CameraAccessException | RuntimeException e){fallback();}
        }
        @Override public void onOpened(CameraDevice d){
            awaitingDevice=false;
            if(!active()){d.close();if(quitAfterOpen)thread.quitSafely();return;}
            device=d;
            configure();
        }
        void configure(){
            try{
                reader=ImageReader.newInstance(width,height,ImageFormat.YUV_420_888,2);
                reader.setOnImageAvailableListener(r->{
                    if(!active() || r!=reader)return;
                    long time=SystemClock.elapsedRealtimeNanos();
                    try(Image image=r.acquireLatestImage()){
                        if(image==null || !queued)return;
                        byte[] data=buffer();
                        copy(image.getPlanes()[0],data,0,width,height,1);
                        // Only a frame entering analysis can become the saved JPEG.
                        if(input==null && !skipQueued){
                            copy(image.getPlanes()[2],data,width*height,width/2,height/2,2);
                            copy(image.getPlanes()[1],data,width*height+1,width/2,height/2,2);
                        }
                        imageTime=realtime?image.getTimestamp():time;
                        // A registered but silent sensor must not disable HAL stabilization.
                        if(stabilize && gyro!=null && time-gyroStart>Gyro.WINDOW && !gyro.hasSamples(time)){
                            stopGyro();
                            repeat();
                            if(!active())return;
                        }
                        preview(data,time);
                    }catch(IOException | RuntimeException e){fail(output==null?"实时取景失败":"相机照片保存失败");}
                },camera);
                createSession();
            }catch(IllegalArgumentException e){nextSize();}
            catch(RuntimeException e){fallback();}
        }
        void rejected(){
            if(!active())return;
            if(tagged){tagged=false;createSession();}
            else nextSize();
        }
        void createSession(){
            try{
                List<OutputConfiguration> outputs=Arrays.asList(new OutputConfiguration(holder.getSurface()),
                    new OutputConfiguration(reader.getSurface()));
                if(tagged)for(OutputConfiguration out:outputs)
                    out.setStreamUseCase(CameraCharacteristics.SCALER_AVAILABLE_STREAM_USE_CASES_PREVIEW);
                CameraCaptureSession.StateCallback callback=new CameraCaptureSession.StateCallback(){
                    @Override public void onConfigured(CameraCaptureSession s){
                        if(!active()){s.close();return;}
                        session=s;
                        // Use exposure-aligned rotation for search. A stabilized
                        // image already compensates the phone's rotation.
                        if(realtime || !stabilize)startGyro();
                        gyroStart=SystemClock.elapsedRealtimeNanos();
                        repeat();
                        if(!active())return;
                        if(Boolean.TRUE.equals(caps.get(CameraCharacteristics.FLASH_INFO_AVAILABLE)))showLight(maxLevel,level);
                        requestFrame();
                    }
                    @Override public void onConfigureFailed(CameraCaptureSession s){rejected();}
                };
                if(Build.VERSION.SDK_INT>=28)
                    device.createCaptureSession(new SessionConfiguration(SessionConfiguration.SESSION_REGULAR,
                        outputs,camera::post,callback));
                else device.createCaptureSessionByOutputConfigurations(outputs,callback,camera);
            }catch(IllegalArgumentException | UnsupportedOperationException e){rejected();}
            catch(CameraAccessException | RuntimeException e){fallback();}
        }
        void copy(Image.Plane plane,byte[] data,int offset,int w,int h,int step){
            java.nio.ByteBuffer bytes=plane.getBuffer();
            int stride=plane.getPixelStride(),base=bytes.position();
            for(int y=0;y<h;y++){
                int row=base+y*plane.getRowStride();
                if(step==1 && stride==1){
                    bytes.position(row);
                    bytes.get(data,offset,w);
                    offset+=w;
                }else for(int x=0;x<w;x++,offset+=step)data[offset]=bytes.get(row+x*stride);
            }
        }
        static final long SHUTTER=8_333_333L;
        final CameraCaptureSession.CaptureCallback exposure=new CameraCaptureSession.CaptureCallback(){
            @Override public void onCaptureCompleted(CameraCaptureSession s,CaptureRequest request,TotalCaptureResult result){
                if(!active() || current!=request || !priority || bright)return;
                if(boost && !fast && Build.VERSION.SDK_INT>=35 && Integer.valueOf(CaptureResult.CONTROL_LOW_LIGHT_BOOST_STATE_ACTIVE)
                    .equals(result.get(CaptureResult.CONTROL_LOW_LIGHT_BOOST_STATE)))return;
                long now=SystemClock.elapsedRealtime();
                if(now-lastSwitch<800)return;
                Long time=result.get(CaptureResult.SENSOR_EXPOSURE_TIME);
                Integer iso=result.get(CaptureResult.SENSOR_SENSITIVITY);
                if(time==null || iso==null)return;
                Range<Integer> limits=caps.get(CameraCharacteristics.SENSOR_INFO_SENSITIVITY_RANGE);
                double needed=(double)time*iso/SHUTTER;
                // Leave gain margin in both directions before locking the shutter.
                boolean next=fast ? needed>limits.getLower()*1.05 && needed<limits.getUpper()*.92 :
                    time>SHUTTER && needed>limits.getLower()*1.3 && needed<limits.getUpper()*.65;
                if(fast!=next){fast=next;repeat();}
            }
        };
        void repeat(){
            try{
                CaptureRequest.Builder b=device.createCaptureRequest(CameraDevice.TEMPLATE_PREVIEW);
                b.addTarget(holder.getSurface());b.addTarget(reader.getSurface());
                b.set(CaptureRequest.CONTROL_MODE,CaptureRequest.CONTROL_MODE_AUTO);
                boolean low=boost && !fast && !bright;
                b.set(CaptureRequest.CONTROL_AE_MODE,low?CaptureRequest.CONTROL_AE_MODE_ON_LOW_LIGHT_BOOST_BRIGHTNESS_PRIORITY:
                    CaptureRequest.CONTROL_AE_MODE_ON);
                if(low || stabilize)b.set(CaptureRequest.CONTROL_AE_TARGET_FPS_RANGE,fps);
                if(stabilize)b.set(CaptureRequest.CONTROL_VIDEO_STABILIZATION_MODE,
                    gyro==null?CaptureRequest.CONTROL_VIDEO_STABILIZATION_MODE_PREVIEW_STABILIZATION:
                        CaptureRequest.CONTROL_VIDEO_STABILIZATION_MODE_OFF);
                if(fast && !bright && Build.VERSION.SDK_INT>=36){
                    b.set(CaptureRequest.CONTROL_AE_PRIORITY_MODE,CaptureRequest.CONTROL_AE_PRIORITY_MODE_SENSOR_EXPOSURE_TIME_PRIORITY);
                    b.set(CaptureRequest.SENSOR_EXPOSURE_TIME,SHUTTER);
                }
                if(bright)b.set(CaptureRequest.FLASH_MODE,CaptureRequest.FLASH_MODE_TORCH);
                if(bright && maxLevel>1 && Build.VERSION.SDK_INT>=35){
                    b.set(CaptureRequest.FLASH_STRENGTH_LEVEL,level);
                    if(metered!=level){
                        b.set(CaptureRequest.CONTROL_AE_PRECAPTURE_TRIGGER,CaptureRequest.CONTROL_AE_PRECAPTURE_TRIGGER_START);
                        session.capture(b.build(),null,camera);
                        b.set(CaptureRequest.CONTROL_AE_PRECAPTURE_TRIGGER,CaptureRequest.CONTROL_AE_PRECAPTURE_TRIGGER_IDLE);
                        metered=level;
                    }
                }else metered=0;
                current=b.build();
                lastSwitch=SystemClock.elapsedRealtime();
                session.setRepeatingRequest(current,exposure,camera);
            }catch(CameraAccessException | RuntimeException e){
                if(bright && maxLevel>1){
                    maxLevel=1;
                    ui(()->{
                        strength.setMax(1);
                        strength.setVisibility(GONE);
                    });
                    repeat();
                }
                else if(stabilize){stabilize=false;startGyro();repeat();}
                else if(fast){priority=fast=false;repeat();}
                else if(boost && !bright){boost=false;repeat();}
                else fallback();
            }
        }
        @Override public void onDisconnected(CameraDevice d){lost(d);}
        @Override public void onError(CameraDevice d,int error){lost(d);}
        void lost(CameraDevice d){
            awaitingDevice=false;
            if(!active()){d.close();if(quitAfterOpen)thread.quitSafely();return;}
            device=d;
            fallback();
        }
        @Override public void onClosed(CameraDevice d){if(retry)legacy();}
        void fallback(){
            if(!active())return;
            modern=null;
            retry=true;
            stopGyro();
            clearDots();
            input=decoded=null;free.clear();queued=skipQueued=false;
            closeDevice();
            if(device==null)legacy();
        }
        void legacy(){
            ui(()->{
                strength.setVisibility(GONE);torch.setVisibility(INVISIBLE);review.setVisibility(INVISIBLE);
                holder.setSizeFromLayout();
                submit(()->startLegacy(holder));
            });
        }
        void closeDevice(){
            if(session!=null)session.close();
            if(device!=null)device.close();
            if(reader!=null)reader.close();
        }
    }
    private void startGyro(){
        if(gyro!=null || !(focal>0) || !Double.isFinite(focal))return;
        SensorManager manager=main.getSystemService(SensorManager.class);
        Sensor sensor=manager==null?null:manager.getDefaultSensor(Sensor.TYPE_GYROSCOPE);
        if(sensor==null)return;
        motionThread=new HandlerThread("Motion");
        motionThread.start();
        motionHandler=new Handler(motionThread.getLooper());
        if(manager.registerListener(this,sensor,5000,motionHandler)){
            sensors=manager;
            gyro=new Gyro(info.orientation,info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT);
        }else stopGyro();
    }
    private void stopGyro(){
        if(sensors!=null)sensors.unregisterListener(this);
        sensors=null;gyro=null;
        if(motionThread!=null)motionThread.quit();
        motionThread=null;motionHandler=null;
    }
    @Override public void onAccuracyChanged(Sensor sensor,int accuracy){}
    @Override public void onSensorChanged(SensorEvent event){
        Gyro g=gyro;
        if(closed || g==null)return;
        float[] v=event.values;
        g.sample(event.timestamp,v[0],v[1],v[2]);
    }
    private void showLight(int max,int level){
        boolean on=bright;
        ui(()->{
            strength.setMin(1);
            strength.setMax(max);
            strength.setKeyProgressIncrement(1);
            strength.setProgress(level);
            torch.setVisibility(VISIBLE);
            lightState(on);
        });
    }
    private void lightState(boolean on){
        torch.setSelected(on);
        torch.invalidate();
        torch.setContentDescription(on?"关闭补光":"开启补光");
        strength.setVisibility(on && strength.getMax()>1?VISIBLE:GONE);
    }
    private void requestLight(boolean on){
        lightState(on);
        requestedStrength=on?strength.getProgress():0;
        camera.removeCallbacks(adjustStrength);
        camera.post(adjustStrength);
    }
    private void applyStrength(){
        if(lens==null && (modern==null || modern.session==null))return;
        int target=requestedStrength;
        boolean on=target>0;
        boolean change=on && modern!=null && modern.maxLevel>1 && target!=modern.level;
        if(bright==on && !change)return;
        bright=on;
        if(modern!=null){
            if(change)modern.level=target;
            modern.fast=false;
            modern.repeat();
        }else{
            Camera.Parameters p=lens.getParameters();
            focusAndLight(p);
            lens.setParameters(p);
        }
    }
    @Override public void surfaceChanged(SurfaceHolder holder,int format,int w,int h){
        submit(()->{
            if(modern!=null && w==previewWidth && h==previewHeight)modern.open();
        });
    }
    @Override public void surfaceDestroyed(SurfaceHolder holder){
        if(!closed)main.endLive(this,"",0,null);
    }
    @Override public void onDisplayAdded(int id){}
    @Override public void onDisplayRemoved(int id){}
    @Override public void onDisplayChanged(int id){
        Display d=getDisplay();
        if(d==null || d.getDisplayId()!=id)return;
        int display=d.getRotation()*90;
        submit(()->{
            displayAngle=display;
            if((lens!=null || modern!=null) && rotation!=previewRotation(display))orient(displayAngle);
        });
    }
    private void orient(int display){
        if(decoded!=null)decoded.pose=null;
        sendFrame();
        int angle=rotation=previewRotation(display);
        if(lens!=null)lens.setDisplayOrientation(angle);
        ui(()->{
            overlay.angle=angle;
            overlay.front=info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT;
            area.requestLayout();
        });
    }
    private void fit(int availableWidth,int availableHeight){
        if(width==0 || availableWidth==0 || availableHeight==0)return;
        int x=overlay.still==null?previewWidth:width,y=overlay.still==null?previewHeight:height;
        int w=overlay.angle%180==0?x:y,h=overlay.angle%180==0?y:x;
        float scale=Math.min(availableWidth/(float)w,availableHeight/(float)h);
        FrameLayout.LayoutParams bounds=(FrameLayout.LayoutParams)box.getLayoutParams();
        bounds.width=Math.round(w*scale);
        bounds.height=Math.round(h*scale);
    }

    // With no buffer queued the camera keeps displaying the latest preview but
    // drops callbacks. At most one frame is with WASM, one with the overlay and
    // one with the driver. Only the first width*height bytes are visible to JS.
    private void requestFrame(){
        camera.removeCallbacks(track);
        if(queued)return;
        queued=true;
        if(lens!=null)lens.addCallbackBuffer(buffer());
    }
    private byte[] buffer(){
        return free.isEmpty()?new byte[(int)((long)width*height*3/2)]:free.removeFirst();
    }
    // Never commit from the worker response or from the tap itself. A buffer
    // already with the driver can predate either event.
    private void freshFrame(){
        skipQueued=queued;
        requestFrame();
    }
    private void tap(int id){
        submit(()->{
            if(decoded==null || decoded.id!=id || !decoded.ready)return;
            decoded.ready=false;
            if(single)decoded.confirm=true;
            else decoded.requested=true;
            freshFrame();
        });
    }
    private void clearDots(){
        dotRevision++;
        ui(()->overlay.setPoints(new float[0]));
    }
    void dots(int id,String json){
        submit(()->{
            if(input==null || input.id!=id || input.waiting || single)return;
            input.addDots(new JSONArray(json));
            if(input.tentative.isEmpty())clearDots();
            else dotRevision++;
            requestFrame();
        });
    }
    // One read-only image lease. The camera thread alone owns the pool and
    // returns a buffer only once analysis, review and local matching let go.
    private HandlerThread displayThread;
    private Handler displayHandler;
    private byte[] leased;
    private boolean recyclable;
    private volatile int dotRevision;
    private Handler displayHandler(){
        if(displayHandler==null){
            displayThread=new HandlerThread("Preview dots",android.os.Process.THREAD_PRIORITY_BACKGROUND);
            displayThread.start();
            displayHandler=new Handler(displayThread.getLooper());
        }
        return displayHandler;
    }
    private void recycle(byte[] data){
        if(data==leased)recyclable=true;
        else free.addLast(data);
    }
    private void display(byte[] image){
        // A decoder reply can beat the overlay for this same image. Invalidate
        // only on a scheduled match, a withdrawal or a change of camera/tray.
        if(leased!=null)return;
        int version=++dotRevision;
        Frame prior=decoded;
        CodeTrack[] pending=input.tentative.values().toArray(new CodeTrack[0]);
        Modern source=modern;
        leased=image;
        displayHandler().post(()->{
            float[] points=prior==null?new float[0]:prior.dots(image);
            int n=points.length;
            if(pending.length>0){
                points=Arrays.copyOf(points,n+pending.length*2);
                for(CodeTrack dot:pending)if(dot.locate(image,points,n))n+=2;
            }
            float[] shown=n==points.length?points:Arrays.copyOf(points,n);
            camera.post(()->{
                if(recyclable && source==modern)free.addLast(image);
                leased=null;recyclable=false;
                if(closed || finishing || version!=dotRevision)return;
                opticalUpdate.post(()->{if(version==dotRevision)overlay.setPoints(shown);});
            });
        });
    }
    private void analyze(byte[] data,long time){
        input=new Frame(data,time);
        // A held tray keeps its verified slot identities in the worker, but
        // needs fresh camera coordinates before any tracks can aid registration.
        input.anchored=!single && decoded!=null && !decoded.holding && decoded.motion.valid;
        input.anchors=input.anchored?decoded.matches():decoded==null&&!single?"null":"[]";
        input.waiting=true;
        input.exposure=modern==null?time:imageTime;
        // Motion is an optional hint. Use only a pose already bracketed by
        // real samples, never hold the image waiting for a sensor callback.
        sendFrame();
    }
    private void preview(byte[] data,long time)throws IOException{
        queued=false;
        if(data==null){fail("相机预览不可用");return;}
        if(skipQueued){
            skipQueued=false;recycle(data);requestFrame();
            return;
        }
        boolean scanning=input==null;
        if(decoded!=null)decoded.match(data);
        if(!scanning && input.anchored && !decoded.motion.valid)input.lost=true;
        if(decoded!=null){
            if(decoded.confirm && decoded.matched){accept(decoded);return;}
            decoded.confirm=false;
            decoded.requested&=decoded.matched;
            decoded.ready&=decoded.matched;
        }
        if(scanning)analyze(data,time);
        if(firstFrame){
            firstFrame=false;
            ui(()->shutter.animate().alpha(0).setDuration(150)
                .setInterpolator(new android.view.animation.PathInterpolator(.05f,.7f,.1f,1))
                .withEndAction(()->box.removeView(shutter)).start());
        }
        boolean updating=!input.tentative.isEmpty();
        int id=decoded!=null && decoded.ready?decoded.id:0;
        boolean tracking=id!=0;
        if(decoded!=null || updating){
            if(decoded!=null)for(Mark m:decoded.marks)
                if(m.lit && (m.track!=null || m.dot!=null && m.dot.visible()))tracking=true;
            display(data);
            String label=decoded!=null && decoded.swap?"已换盘":"核验";
            reviewUpdate.post(()->{
                reviewId=id;
                if(id!=0 && !TextUtils.equals(review.getText(),label))review.setText(label);
                review.setVisibility(id!=0?VISIBLE:INVISIBLE);
            });
        }
        if(!scanning)recycle(data);
        if(tracking || updating){
            if(Build.VERSION.SDK_INT>=36 && pressure.busy(main,displayHandler()))
                camera.postDelayed(track,32);
            else requestFrame();
        }
    }
    private final Runnable track=()->{
        if(!closed && !finishing && input!=null)requestFrame();
    };
    private final Pressure pressure=new Pressure();
    private static final class Pressure {
        volatile long poll;
        volatile boolean busy;
        boolean cpu=true,gpu=true;
        boolean busy(Main main,Handler handler){
            long now=SystemClock.elapsedRealtime();
            if(now>=poll){
                poll=Long.MAX_VALUE;
                handler.post(()->sample(main,now));
            }
            return busy;
        }
        private void sample(Main main,long now){
            SystemHealthManager health=main.getSystemService(SystemHealthManager.class);
            if(health==null)return;
            long interval=1000;
            float c=Float.NaN,g=Float.NaN;
            if(cpu)try{
                interval=Math.max(interval,health.getCpuHeadroomMinIntervalMillis());
                c=health.getCpuHeadroom(null);
            }catch(UnsupportedOperationException e){cpu=false;}
            if(gpu)try{
                interval=Math.max(interval,health.getGpuHeadroomMinIntervalMillis());
                g=health.getGpuHeadroom(null);
            }catch(UnsupportedOperationException e){gpu=false;}
            poll=cpu || gpu?now+interval:Long.MAX_VALUE;
            busy=c<15 || g<15;
        }
    }
    private void sendFrame(){
        Frame frame=input;
        if(closed || finishing || frame==null || !frame.waiting)return;
        frame.waiting=false;
        String motion="null";
        if(gyro!=null && SystemClock.elapsedRealtimeNanos()-frame.stamp<Gyro.WINDOW){
            frame.pose=frame.exposure==frame.stamp?gyro.pose(frame.stamp):gyro.exposurePose(frame.exposure);
            if(decoded!=null && !frame.lost){
                double[] axes=gyro.axes(decoded.pose,frame.pose);
                if(axes!=null)motion="{\"from\":"+decoded.id+",\"axes\":"+Arrays.toString(axes)+"}";
            }
        }
        main.analyze(this,frame.id,width,height,focal,frame.anchors,motion);
    }
    InputStream read(String id){
        Frame frame=input;
        return frame!=null && id.equals(Integer.toString(frame.id))?
            new ByteArrayInputStream(frame.data,0,width*height):null;
    }
    private void caption(String label,int progress){
        String text=tag.startsWith("second-")?(label.isEmpty()?"第二盘":"第二盘 · "+label):label;
        if(!TextUtils.equals(caption.getText(),text))caption.setText(text);
        if(!single && progress>=0 && progress!=scanned){
            scanned=progress;
            invalidate();
        }
    }
    void result(int id,String points,String action,String label,int progress){
        submit(()->{
            if(input==null || input.waiting || input.id!=id)return;
            if("stop".equals(action)){fail(null);return;}
            // A weak frame can retain old tracks for display, not for a
            // motion hint. Only directly consecutive analysis frames pair.
            if(decoded!=null)decoded.pose=null;
            if(input.pose==null && gyro!=null)input.pose=gyro.exposurePose(input.exposure);
            if(!(single?"next":"ready").equals(action))input.pose=null;
            // A tray tap follows the in-flight analysis. Never archive the previous tray on a track alone.
            if(decoded!=null && decoded.confirm){recycle(input.data);input=null;return;}
            if(!single && "done".equals(action)){
                input.positions(points,decoded);
                ui(()->caption(label,progress));
                accept(input);
                return;
            }
            // A newer preview losing its tracks cannot invalidate the worker's
            // measurements of an earlier exposure. Only a reset drops the tray.
            if(!single && "next".equals(action)){
                recycle(input.data);
                if(decoded!=null)recycle(decoded.data);
                input=decoded=null;
                clearDots();
                ui(()->{
                    caption(label,0);
                    reviewId=0;review.setVisibility(INVISIBLE);
                });
                requestFrame();
                return;
            }
            if("track".equals(action) && decoded!=null && !decoded.holding && !input.lost && decoded.motion.valid){
                if(!input.tentative.isEmpty())clearDots();
                recycle(input.data);input=null;
                decoded.ready=decoded.requested=false;
                ui(()->{caption(label,progress);review.setVisibility(INVISIBLE);});
                requestFrame();
                return;
            }
            input.holding="hold".equals(action);
            if(input.holding)input.anchored=false;
            boolean requested=input.anchored && !input.lost && decoded.requested;
            input.positions(points,decoded);
            if(input.withdraws(decoded) || decoded!=null && decoded.swap!="swap".equals(action))clearDots();
            input.tentative.clear();
            if(decoded!=null)recycle(decoded.data);
            decoded=input;input=null;
            ui(()->caption(label,progress));
            decoded.swap="swap".equals(action);
            decoded.ready=decoded.swap || "ready".equals(action);
            decoded.confirm="done".equals(action) || requested && decoded.ready;
            if(decoded.ready || decoded.confirm)freshFrame();
            else requestFrame();
        });
    }
    private void accept(Frame frame)throws IOException{
        finishing=true;
        dotRevision++;
        stopGyro();
        input=null;
        free.clear();
        if(lens!=null)lens.setPreviewCallbackWithBuffer(null);
        ui(()->{
            strength.setVisibility(GONE);review.setVisibility(INVISIBLE);torch.setVisibility(INVISIBLE);
        });
        output=main.getFileStreamPath(Main.photoName());
        YuvImage image=new YuvImage(frame.data,ImageFormat.NV21,width,height,null);
        try(OutputStream out=new FileOutputStream(output)){
            if(!image.compressToJpeg(new Rect(0,0,width,height),98,out))throw new IOException();
        }
        int angle=info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT?(360-rotation)%360:rotation;
        if(angle!=0){
            ExifInterface exif=new ExifInterface(output.getAbsolutePath());
            int orientation=angle==90?ExifInterface.ORIENTATION_ROTATE_90:
                angle==180?ExifInterface.ORIENTATION_ROTATE_180:ExifInterface.ORIENTATION_ROTATE_270;
            exif.setAttribute(ExifInterface.TAG_ORIENTATION,Integer.toString(orientation));
            exif.saveAttributes();
        }
        // Publish the durable photo and decision before decoding the review
        // preview. A closed or superseded review must ignore a late bitmap.
        ui(()->main.endLive(this,output.getName(),frame.id,null));
        release();
        BitmapFactory.Options options=new BitmapFactory.Options();
        android.util.DisplayMetrics metrics=main.getResources().getDisplayMetrics();
        options.inSampleSize=Math.max(1,Math.max(width,height)/Math.max(metrics.widthPixels,metrics.heightPixels));
        Bitmap still=BitmapFactory.decodeFile(output.getPath(),options);
        float[] points=frame.dots(null);
        main.runOnUiThread(()->{
            if(still==null || !isAttachedToWindow() || !main.reviewing())return;
            overlay.still=still;
            area.requestLayout();
            overlay.setPoints(points);
            surface.setVisibility(INVISIBLE);
        });
    }
    private void release(){
        stopGyro();
        if(modern!=null){modern.closeDevice();modern=null;}
        if(lens!=null){lens.release();lens=null;}
    }
    void close(boolean saved){
        closed=true;
        overlay.clock.removeFrameCallback(overlay);
        if(rateApplied){
            Window window=main.getWindow();
            WindowManager.LayoutParams attrs=window.getAttributes();
            attrs.preferredRefreshRate=previousRate;
            if(Build.VERSION.SDK_INT>=36){
                attrs.setFrameRateBoostOnTouchEnabled(previousBoost);
                setRequestedFrameRate(0);
                overlay.setRequestedFrameRate(0);
            }
            window.setAttributes(attrs);
            Surface preview=surface.getHolder().getSurface();
            if(Build.VERSION.SDK_INT>=30 && preview.isValid())preview.setFrameRate(0,Surface.FRAME_RATE_COMPATIBILITY_DEFAULT);
            rateApplied=false;
        }
        camera.removeCallbacks(adjustStrength);
        if(opening!=null)opening.cancel();
        shutter.animate().cancel();
        if(saved){
            shutter.setVisibility(INVISIBLE);
            setClipBounds(null);
        }else overlay.setPoints(new float[0]);
        displays.unregisterDisplayListener(this);
        camera.post(()->{
            quitAfterOpen=modern!=null && modern.awaitingDevice;
            release();
            input=decoded=null;free.clear();
            if(!saved && output!=null)output.delete();
            if(displayThread!=null)displayThread.quit();
            if(!quitAfterOpen)thread.quitSafely();
        });
    }

    @Override protected void dispatchDraw(Canvas canvas){
        super.dispatchDraw(canvas);
        if(!single)drawTray(canvas);
    }
    // The tray can expand into unused letterbox space above the shared preview and overlay.
    private void drawTray(Canvas canvas){
        int right=header.getRight()-dp(12),top=header.getTop()+lights.getTop()+dp(3);
        int available=area.getTop()+box.getTop()-dp(3)-top;
        float scale=Math.min(Math.min(available,dp(128))/512f,(header.getWidth()*.5f-dp(12))/(float)trayWidth);
        float beside=(right-header.getLeft()-lights.getRight())/(float)trayWidth;
        float below=(available-lights.getHeight())/512f;
        if(below>beside)top+=lights.getHeight();
        scale=Math.min(scale,Math.max(beside,below));
        if(scale<=0)return;
        canvas.save();
        canvas.translate(right-trayWidth*scale,top);
        canvas.scale(scale,scale);
        trayPaint.setStyle(Paint.Style.STROKE);
        trayPaint.setColor(0xff505653);
        trayPaint.setStrokeWidth(Math.max(1/scale,3));
        canvas.drawRoundRect(1,1,trayWidth-1,511,20,20,trayPaint);
        trayPaint.setStrokeWidth(Math.max(dp(1)/scale,4));

        if(face==2){
            for(int i=0;i<24;i++)cell(canvas,i+1,30.5f+57*(i%8),106+150*(i/8),32,124);
        }else if(face==1){
            for(int i=0;i<16;i++)cell(canvas,i+1,59+114*(i%4),85+114*(i/4),94,94);
        }else{
            for(int i=0;i<12;i++)cell(canvas,i+1,73+142*(i%3),85+114*(i/3),122,94);
        }
        cell(canvas,25,21,21,22,22);
        cell(canvas,26,trayWidth-21,21,22,22);
        cell(canvas,27,trayWidth-21,491,22,22);
        cell(canvas,28,21,491,22,22);
        canvas.restore();
    }
    private void cell(Canvas canvas,int i,float x,float y,float w,float h){
        boolean used=(slots&(1<<i))!=0,read=(scanned&(1<<i))!=0;
        trayPaint.setStyle(used && !read?Paint.Style.STROKE:Paint.Style.FILL);
        trayPaint.setColor(!used?0xff363b39:read?GREEN:0xffd5dbd8);
        canvas.drawRoundRect(x-w/2,y-h/2,x+w/2,y+h/2,5,5,trayPaint);
    }

    private final class Overlay extends View implements Choreographer.FrameCallback {
        private final Choreographer clock=Choreographer.getInstance();
        private final AtomicBoolean pending=new AtomicBoolean();
        private long nextDraw;
        void requestDraw(){
            if(!closed && pending.compareAndSet(false,true))clock.postFrameCallback(this);
        }
        @Override public void doFrame(long time){
            if(closed)return;
            if(time<nextDraw){clock.postFrameCallback(this);return;}
            // Carry the fractional phase on displays such as 90 or 144 Hz.
            long step=1_000_000_000L/DISPLAY_FPS;
            nextDraw=(time-nextDraw>=step?time:nextDraw)+step;
            pending.set(false);
            invalidate();
        }
        private final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG|Paint.FILTER_BITMAP_FLAG);
        private final Paint marker=Build.VERSION.SDK_INT>=33?markerPaint():null;

        private Paint markerPaint(){
            RuntimeShader shader=new RuntimeShader(
                "uniform float radius;"+
                "layout(color) uniform float4 green;"+
                "half4 main(float2 pos){"+
                "  float d=length(pos)/radius;"+
                "  float4 core=mix(green,float4(1.0),0.30*(1.0-smoothstep(0.0,0.55,d)));"+
                "  float4 ring=mix(core,float4(1.0),smoothstep(0.67,0.75,d));"+
                "  return half4(mix(ring,float4(0.02,0.12,0.06,1.0),smoothstep(0.86,0.94,d)));"+
                "}");
            shader.setFloatUniform("radius",(float)dp(7));
            shader.setColorUniform("green",GREEN);
            Paint fill=new Paint(Paint.ANTI_ALIAS_FLAG);
            fill.setShader(shader);
            return fill;
        }
        private final Matrix transform=new Matrix();
        private final RectF bounds=new RectF();
        private float[] points=new float[0],mapped=points;
        private int angle;
        private boolean front;
        private Bitmap still;
        Overlay(){super(main);}
        void setPoints(float[] xy){
            points=xy;
            if(mapped.length!=xy.length)mapped=new float[xy.length];
            if(closed || still!=null)invalidate();else requestDraw();
        }
        @Override protected void onDraw(Canvas canvas){
            if(width==0)return;
            float w=getWidth(),h=getHeight();
            // Camera mirrors the front sensor in raw coordinates before rotating.
            // Surface and overlay share the fitted box, including its letterbox offsets.
            transform.setTranslate(-width*.5f,-height*.5f);
            if(front)transform.postScale(-1,1);
            transform.postRotate(angle);
            float fieldW=still==null?previewWidth/fieldRatio:width,fieldH=still==null?previewHeight/fieldRatio:height;
            transform.postScale(w/(angle%180==0?fieldW:fieldH),h/(angle%180==0?fieldH:fieldW));
            transform.postTranslate(w*.5f,h*.5f);
            if(still!=null){
                canvas.save();canvas.concat(transform);
                bounds.set(0,0,width,height);
                canvas.drawBitmap(still,null,bounds,paint);
                canvas.restore();
            }else{
                float k=single?1:trayWidth/512f,rw=Math.min(.88f*w,.88f*h*k),rh=rw/k;
                paint.setColor(0xbfffffff);paint.setStrokeWidth(dp(2));
                for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){
                    float x=(w+i*rw)/2,y=(h+j*rh)/2;
                    canvas.drawLine(x,y,x-i*dp(22),y,paint);
                    canvas.drawLine(x,y,x,y-j*dp(22),paint);
                }
            }
            transform.mapPoints(mapped,points);
            boolean shaded=marker!=null && still==null && canvas.isHardwareAccelerated();
            for(int i=0;i<mapped.length;i+=2){
                if(shaded){
                    canvas.save();
                    canvas.translate(mapped[i],mapped[i+1]);
                    canvas.drawCircle(0,0,dp(7),marker);
                    canvas.restore();
                    continue;
                }
                paint.setColor(Color.WHITE);
                canvas.drawCircle(mapped[i],mapped[i+1],dp(7),paint);
                paint.setColor(GREEN);
                canvas.drawCircle(mapped[i],mapped[i+1],dp(5),paint);
            }
        }
    }
}
