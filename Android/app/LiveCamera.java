package net.chint.testsensorpairing;

import android.graphics.*;
import android.hardware.Camera;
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
import org.json.*;

@SuppressWarnings("deprecation")
final class LiveCamera extends LinearLayout implements SurfaceHolder.Callback,DisplayManager.DisplayListener,SensorEventListener {
    private static final AtomicInteger sequence=new AtomicInteger();
    private static final int GREEN=0xff27e679;
    private final Main main;
    final String tag;
    private final boolean single;
    private final FrameLayout area,box;
    private final SurfaceView surface;
    private final Overlay overlay;
    private final Button torch,review;
    private final TextView caption;
    private final DisplayManager displays;
    private final Paint trayPaint=new Paint(Paint.ANTI_ALIAS_FLAG);
    private final int slots;
    private int reviewId,scanned;
    private final HandlerThread thread=new HandlerThread("Preview");
    private final Handler camera;
    private final Runnable analysisTimeout=this::sendFrame;
    private volatile boolean closed;
    private volatile Frame input;

    // The camera thread owns the lens, NV21 buffer pool and last analysed frame.
    private final Camera.CameraInfo info=new Camera.CameraInfo();
    private final ArrayDeque<byte[]> free=new ArrayDeque<>();
    private Camera lens;
    private SensorManager sensors;
    private Gyro gyro;
    private int width,height,rotation;
    private double focal;
    private boolean bright,queued,skipQueued,finishing;
    private Frame decoded;
    private File output;

    private static final class Mark {
        int slot;
        float x,y,radius,u,v,sentX,sentY;
        boolean lit,observed;
        CodeTrack track;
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
        Gyro.Pose pose;
        String anchors;
        final Motion motion=new Motion();
        Mark[] marks;
        boolean ready,confirm,matched,swap,anchored,lost,waiting;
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
                    if(advance.valid)m.track.predict(advance.mapX(m.x,m.y),advance.mapY(m.x,m.y));
                }else if(advance.valid && m.lit){
                    // A remembered slot can keep a continuous track. Never
                    // build a new template from an estimated position.
                    for(Mark old:prior.marks)if(old.slot==m.slot && old.lit && old.track!=null &&
                            Math.hypot(old.sentX-m.x,old.sentY-m.y)<=m.radius){
                        m.track=old.track;m.x=old.sentX;m.y=old.sentY;
                        break;
                    }
                }
            }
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
        float[] dots(byte[] preview){
            float[] points=new float[marks.length*2];
            if(preview!=null){
                boolean live=false,intact=true;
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
            int n=0;
            for(Mark m:marks)if(m.lit){
                if(preview==null){points[n++]=m.x;points[n++]=m.y;}
                else if(m.track!=null){points[n++]=m.u;points[n++]=m.v;}
                else if(!single && motion.valid){
                    points[n++]=motion.mapX(m.x,m.y);points[n++]=motion.mapY(m.x,m.y);
                }
            }
            return n==points.length?points:Arrays.copyOf(points,n);
        }
    }
    private int dp(int n){return Math.round(n*getResources().getDisplayMetrics().density);}
    private Button control(String label,OnClickListener click){
        Button button=new Button(main,null,android.R.attr.borderlessButtonStyle);
        button.setText(label);button.setTextSize(17);button.setTextColor(Color.WHITE);
        button.setOnClickListener(click);
        return button;
    }
    LiveCamera(Main main,String tag,boolean single,int slots){
        super(main);
        this.main=main;this.tag=tag;this.single=single;
        this.slots=slots | (15<<13);
        thread.start();camera=new Handler(thread.getLooper());
        displays=main.getSystemService(DisplayManager.class);
        setOrientation(VERTICAL);setKeepScreenOn(true);setClickable(true);
        setBackgroundColor(Color.BLACK);
        FrameLayout top=new FrameLayout(main);
        top.addView(control("取消",v->main.endLive(this,"",0,null)),new FrameLayout.LayoutParams(-2,-1,Gravity.START));
        torch=control("补光",v->submit(this::toggleLight));
        torch.setVisibility(INVISIBLE);
        top.addView(torch,new FrameLayout.LayoutParams(-2,-1,Gravity.END));
        caption=new TextView(main);
        caption.setTextSize(17);caption.setTextColor(Color.WHITE);
        caption.setGravity(Gravity.CENTER);caption.setSingleLine();
        caption.setEllipsize(TextUtils.TruncateAt.END);
        FrameLayout.LayoutParams title=new FrameLayout.LayoutParams(-1,-2,Gravity.CENTER);
        title.leftMargin=title.rightMargin=dp(84);
        top.addView(caption,title);
        caption("",0);
        addView(top,-1,dp(56));
        area=new FrameLayout(main);
        area.addOnLayoutChangeListener((v,l,t,r,b,ol,ot,or,ob)->fit());
        box=new FrameLayout(main);
        surface=new SurfaceView(main);
        surface.getHolder().addCallback(this);
        box.addView(surface);
        overlay=new Overlay();
        box.addView(overlay);
        area.addView(box);
        addView(area,new LayoutParams(-1,0,1));
        review=control("核验",v->tap(reviewId));
        review.setTextColor(GREEN);review.setVisibility(INVISIBLE);
        LayoutParams button=new LayoutParams(single?LayoutParams.MATCH_PARENT:LayoutParams.WRAP_CONTENT,dp(56));
        button.gravity=Gravity.CENTER_HORIZONTAL;
        addView(review,button);
    }

    private interface Work {void run()throws IOException,JSONException;}
    private void submit(Work task){
        camera.post(()->{
            if(closed || finishing)return;
            try{task.run();}
            catch(IOException | JSONException | RuntimeException e){
                fail(output==null?"实时取景失败":"相机照片保存失败");
            }
        });
    }
    private void fail(String message){
        main.runOnUiThread(()->main.endLive(this,"",0,message));
    }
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
    @Override public void surfaceCreated(SurfaceHolder holder){
        displays.registerDisplayListener(this,null);
        int display=getDisplay().getRotation()*90;
        submit(()->{
            lens=openCamera();
            lens.setErrorCallback((error,c)->fail("相机不可用"));
            lens.setPreviewDisplay(holder);
            Camera.Parameters p=lens.getParameters();
            Camera.Size size=Collections.max(p.getSupportedPreviewSizes(),Comparator
                .<Camera.Size>comparingDouble(s->Math.min(Math.min(s.width,s.height),
                    Math.max(s.width,s.height)*(single?1.:260./340.)))
                .thenComparingInt(s->-s.width*s.height));
            width=size.width;height=size.height;
            p.setPreviewSize(width,height);
            p.setPreviewFormat(ImageFormat.NV21);
            boolean light=focusAndLight(p);
            lens.setParameters(p);
            double angle=lens.getParameters().getHorizontalViewAngle();
            focal=angle>0 && angle<180 ? width/(2*Math.tan(Math.toRadians(angle)*.5)) : 0;
            if(light)ui(()->torch.setVisibility(VISIBLE));
            orient(display);
            lens.setPreviewCallbackWithBuffer((data,c)->{
                // Camera1 provides no exposure timestamp. Mark arrival before
                // the work queue, using the same clock as SensorEvent.timestamp.
                long time=SystemClock.elapsedRealtimeNanos();
                submit(()->preview(data,time));
            });
            lens.startPreview();
            startGyro();
            requestFrame();
        });
    }
    private void startGyro(){
        if(!(focal>0) || !Double.isFinite(focal))return;
        SensorManager manager=main.getSystemService(SensorManager.class);
        Sensor sensor=manager==null?null:manager.getDefaultSensor(Sensor.TYPE_GYROSCOPE);
        if(sensor!=null && manager.registerListener(this,sensor,SensorManager.SENSOR_DELAY_GAME,camera)){
            sensors=manager;
            gyro=new Gyro(width,height,focal,info.orientation,info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT);
        }
    }
    private void stopGyro(){
        if(sensors!=null)sensors.unregisterListener(this);
        sensors=null;gyro=null;
    }
    @Override public void onAccuracyChanged(Sensor sensor,int accuracy){}
    @Override public void onSensorChanged(SensorEvent event){
        if(closed || finishing || gyro==null)return;
        long age=SystemClock.elapsedRealtimeNanos()-event.timestamp;
        if(age<0 || age>Gyro.WINDOW)return;
        float[] rate=event.values;
        float[] shifted=gyro.sample(event.timestamp,rate[0],rate[1],rate[2]);
        if(input!=null && input.waiting && !gyro.pending(input.stamp))sendFrame();
        if(shifted!=null){
            float[] visual=gyro.visual;
            long time=gyro.time;
            ui(()->overlay.predict(visual,shifted,time));
        }
    }
    private void toggleLight(){
        Camera.Parameters p=lens.getParameters();
        bright=!bright;
        focusAndLight(p);
        lens.setParameters(p);
        boolean on=bright;
        ui(()->torch.setTextColor(on?GREEN:Color.WHITE));
    }
    @Override public void surfaceChanged(SurfaceHolder holder,int format,int width,int height){}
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
            if(lens!=null && rotation!=previewRotation(display))orient(display);
        });
    }
    private void orient(int display){
        if(gyro!=null)gyro.clear();
        sendFrame();
        int angle=rotation=previewRotation(display);
        lens.setDisplayOrientation(angle);
        ui(()->{
            overlay.angle=angle;
            overlay.front=info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT;
            overlay.setPoints(new float[0]);
            fit();
        });
    }
    private void fit(){
        if(width==0 || area.getWidth()==0 || area.getHeight()==0)return;
        int w=overlay.angle%180==0?width:height,h=overlay.angle%180==0?height:width;
        float scale=Math.min(area.getWidth()/(float)w,area.getHeight()/(float)h);
        box.setLayoutParams(new FrameLayout.LayoutParams(Math.round(w*scale),Math.round(h*scale),Gravity.CENTER));
    }

    // With no buffer queued the camera keeps displaying the latest preview but
    // drops callbacks. At most one frame is with WASM, one with the overlay and
    // one with the driver. Only the first width*height bytes are visible to JS.
    private void requestFrame(){
        if(queued)return;
        queued=true;
        lens.addCallbackBuffer(free.isEmpty()?new byte[width*height*3/2]:free.removeFirst());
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
            decoded.confirm=true;
            freshFrame();
        });
    }
    private void preview(byte[] data,long time)throws IOException{
        queued=false;
        if(data==null){fail("相机预览不可用");return;}
        if(skipQueued){
            skipQueued=false;free.addLast(data);requestFrame();
            return;
        }
        boolean tracking=false;
        if(decoded!=null){
            float[] points=decoded.dots(data);
            if(input!=null && input.anchored && !decoded.motion.valid)input.lost=true;
            if(decoded.confirm && decoded.matched){accept(decoded);return;}
            decoded.confirm=false;
            decoded.ready&=decoded.matched;
            int id=decoded.ready?decoded.id:0;
            String label=decoded.swap?"已换盘":"核验";
            tracking=points.length>0 || decoded.ready;
            float[] shifted=gyro==null?null:gyro.anchor(time,points);
            ui(()->{
                overlay.setPoints(points);
                if(shifted!=null)overlay.predict(points,shifted,time);
                reviewId=id;
                if(id!=0 && !TextUtils.equals(review.getText(),label))review.setText(label);
                review.setVisibility(id!=0?VISIBLE:INVISIBLE);
            });
        }
        if(input==null){
            input=new Frame(data,time);
            input.anchored=!single && decoded!=null && decoded.motion.valid;
            input.anchors=input.anchored?decoded.matches():"[]";
            input.waiting=true;
            // A new gyro sample closes the interval containing this frame.
            // Keep preview tracking live; never extrapolate a missing interval.
            long left=time+Gyro.WINDOW-SystemClock.elapsedRealtimeNanos();
            if(gyro!=null && gyro.pending(time) && left>0)
                camera.postDelayed(analysisTimeout,(left+999_999)/1_000_000);
            else sendFrame();
        }else free.addLast(data);
        if(tracking)requestFrame();
    }
    private void sendFrame(){
        Frame frame=input;
        if(closed || finishing || frame==null || !frame.waiting)return;
        frame.waiting=false;
        camera.removeCallbacks(analysisTimeout);
        String motion="null";
        if(gyro!=null && SystemClock.elapsedRealtimeNanos()-frame.stamp<Gyro.WINDOW){
            frame.pose=gyro.pose(frame.stamp);
            if(decoded!=null && !frame.lost){
                double[] h=gyro.matrix(decoded.pose,frame.pose);
                if(h!=null)motion="{\"from\":"+decoded.id+",\"matrix\":"+Arrays.toString(h)+"}";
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
            if(!(single?"next":"ready").equals(action))input.pose=null;
            // A manual selection owns its frame until the fresh preview arrives.
            if(decoded!=null && decoded.confirm){free.addLast(input.data);input=null;return;}
            boolean complete=!single && "done".equals(action);
            if(!complete && input.lost){
                free.addLast(input.data);free.addLast(decoded.data);input=decoded=null;
                if(gyro!=null)gyro.clear();
                ui(()->{
                    caption("",progress);overlay.setPoints(new float[0]);
                    reviewId=0;review.setVisibility(INVISIBLE);
                });
                requestFrame();
                return;
            }
            if("track".equals(action) && decoded!=null && decoded.motion.valid){
                free.addLast(input.data);input=null;
                decoded.ready=false;
                ui(()->{caption(label,progress);review.setVisibility(INVISIBLE);});
                requestFrame();
                return;
            }
            input.positions(points,decoded);
            if(decoded!=null)free.addLast(decoded.data);
            decoded=input;input=null;
            ui(()->caption(label,progress));
            // The tray was complete at capture time. Later occlusion cannot
            // invalidate successful reads made in earlier registered frames.
            if(complete){accept(decoded);return;}
            decoded.swap="swap".equals(action);
            decoded.ready=decoded.swap || "ready".equals(action);
            decoded.confirm="done".equals(action);
            if(decoded.ready || decoded.confirm)freshFrame();
            else requestFrame();
        });
    }
    private void accept(Frame frame)throws IOException{
        finishing=true;
        stopGyro();
        input=null;
        free.clear();
        lens.setPreviewCallbackWithBuffer(null);
        ui(()->{
            review.setVisibility(INVISIBLE);torch.setVisibility(INVISIBLE);
            overlay.setPoints(new float[0]);
        });
        output=main.getFileStreamPath(Main.photoName());
        YuvImage image=new YuvImage(frame.data,ImageFormat.NV21,width,height,null);
        try(OutputStream out=new FileOutputStream(output)){
            if(!image.compressToJpeg(new Rect(0,0,width,height),98,out))throw new IOException();
        }
        BitmapFactory.Options options=new BitmapFactory.Options();
        android.util.DisplayMetrics metrics=main.getResources().getDisplayMetrics();
        options.inSampleSize=Math.max(1,Math.max(width,height)/Math.max(metrics.widthPixels,metrics.heightPixels));
        Bitmap still=BitmapFactory.decodeFile(output.getPath(),options);
        int angle=info.facing==Camera.CameraInfo.CAMERA_FACING_FRONT?(360-rotation)%360:rotation;
        if(angle!=0){
            ExifInterface exif=new ExifInterface(output);
            int orientation=angle==90?ExifInterface.ORIENTATION_ROTATE_90:
                angle==180?ExifInterface.ORIENTATION_ROTATE_180:ExifInterface.ORIENTATION_ROTATE_270;
            exif.setAttribute(ExifInterface.TAG_ORIENTATION,Integer.toString(orientation));
            exif.saveAttributes();
        }
        float[] points=frame.dots(null);
        ui(()->{
            overlay.still=still;
            overlay.setPoints(still==null?new float[0]:points);
            postDelayed(()->main.endLive(this,output.getName(),frame.id,null),400);
        });
        release();
    }
    private void release(){
        stopGyro();
        if(lens!=null){lens.release();lens=null;}
    }
    void close(boolean saved){
        closed=true;
        overlay.setPoints(new float[0]);
        displays.unregisterDisplayListener(this);
        camera.post(()->{
            release();
            input=decoded=null;free.clear();
            if(!saved && output!=null)output.delete();
        });
        thread.quitSafely();
    }

    @Override protected void dispatchDraw(Canvas canvas){
        super.dispatchDraw(canvas);
        if(!single)drawTray(canvas);
    }
    // Stay in the black area below the fitted preview and right of the button.
    private void drawTray(Canvas canvas){
        int right=getWidth()-dp(16),bottom=getHeight()-dp(8);
        int available=bottom-area.getTop()-box.getBottom()-dp(4);
        float scale=Math.min(Math.min(available,dp(128))/340f,(right-review.getRight()-dp(8))/260f);
        if(scale<=0)return;
        canvas.save();
        canvas.translate(right-260*scale,bottom-340*scale);
        canvas.scale(scale,scale);
        trayPaint.setStyle(Paint.Style.STROKE);
        trayPaint.setColor(0xff505653);
        trayPaint.setStrokeWidth(Math.max(1/scale,3));
        canvas.drawRoundRect(1,1,259,339,12,12,trayPaint);
        trayPaint.setStrokeWidth(Math.max(dp(1)/scale,4));
        cell(canvas,0,130,29,70,26);
        for(int i=0;i<12;i++)cell(canvas,i+1,44+86*(i%3),83+65*(i/3),62,40);
        cell(canvas,13,21,21,22,22);
        cell(canvas,14,239,21,22,22);
        cell(canvas,15,239,319,22,22);
        cell(canvas,16,21,319,22,22);
        canvas.restore();
    }
    private void cell(Canvas canvas,int i,float x,float y,float w,float h){
        boolean used=(slots&(1<<i))!=0,read=(scanned&(1<<i))!=0;
        trayPaint.setStyle(used && !read?Paint.Style.STROKE:Paint.Style.FILL);
        trayPaint.setColor(!used?0xff363b39:read?GREEN:0xffd5dbd8);
        canvas.drawRoundRect(x-w/2,y-h/2,x+w/2,y+h/2,5,5,trayPaint);
    }

    private final class Overlay extends View {
        private final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG|Paint.FILTER_BITMAP_FLAG);
        private final Matrix transform=new Matrix();
        private final RectF bounds=new RectF();
        private float[] points=new float[0],mapped=points,prediction;
        private int angle;
        private boolean front;
        private Bitmap still;
        Overlay(){super(main);}
        void setPoints(float[] xy){
            prediction=null;
            points=xy;
            if(mapped.length!=xy.length)mapped=new float[xy.length];
            invalidate();
        }
        void predict(float[] visual,float[] shifted,long time){
            // Never adjust a later visual observation or a frozen photo.
            if(points!=visual || still!=null)return;
            // Expiry stops motion. Only a new visual update can move or clear the dots.
            if(SystemClock.elapsedRealtimeNanos()-time>=Gyro.WINDOW)return;
            prediction=shifted;
            invalidate();
        }
        @Override protected void onDraw(Canvas canvas){
            if(width==0)return;
            float w=getWidth(),h=getHeight();
            // Camera mirrors the front sensor in raw coordinates before rotating.
            // Surface and overlay share the fitted box, including its letterbox offsets.
            transform.setTranslate(-width*.5f,-height*.5f);
            if(front)transform.postScale(-1,1);
            transform.postRotate(angle);
            transform.postScale(w/(angle%180==0?width:height),h/(angle%180==0?height:width));
            transform.postTranslate(w*.5f,h*.5f);
            if(still!=null){
                canvas.save();canvas.concat(transform);
                bounds.set(0,0,width,height);
                canvas.drawBitmap(still,null,bounds,paint);
                canvas.restore();
            }else{
                float k=single?1:260f/340,rw=Math.min(.88f*w,.88f*h*k),rh=rw/k;
                paint.setColor(0xbfffffff);paint.setStrokeWidth(dp(2));
                for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){
                    float x=(w+i*rw)/2,y=(h+j*rh)/2;
                    canvas.drawLine(x,y,x-i*dp(22),y,paint);
                    canvas.drawLine(x,y,x,y-j*dp(22),paint);
                }
            }
            transform.mapPoints(mapped,prediction==null?points:prediction);
            for(int i=0;i<mapped.length;i+=2){
                paint.setColor(Color.WHITE);
                canvas.drawCircle(mapped[i],mapped[i+1],dp(7),paint);
                paint.setColor(GREEN);
                canvas.drawCircle(mapped[i],mapped[i+1],dp(5),paint);
            }
        }
    }
}
