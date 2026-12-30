package net.chint.testsensorpairing;

import android.animation.ValueAnimator;
import android.graphics.*;
import android.os.Build;
import android.view.*;

final class WindowUi {
    static void edge(Main activity,View content,boolean night){
        Window window=activity.getWindow();
        window.setStatusBarColor(Color.TRANSPARENT);
        window.setNavigationBarColor(Color.TRANSPARENT);
        if(Build.VERSION.SDK_INT>=29){
            window.setNavigationBarContrastEnforced(false);
            window.setStatusBarContrastEnforced(false);
        }
        if(Build.VERSION.SDK_INT>=28){
            WindowManager.LayoutParams p=window.getAttributes();
            p.layoutInDisplayCutoutMode=Build.VERSION.SDK_INT>=30?
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS:
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            window.setAttributes(p);
        }
        if(Build.VERSION.SDK_INT>=30){
            window.setDecorFitsSystemWindows(false);
            content.setOnApplyWindowInsetsListener((v,insets)->{
                android.graphics.Insets safe=insets.getInsets(WindowInsets.Type.systemBars()|WindowInsets.Type.displayCutout());
                activity.insets(safe.left,safe.top,safe.right,safe.bottom,insets.getInsets(WindowInsets.Type.ime()).bottom,
                    insets.getInsets(WindowInsets.Type.mandatorySystemGestures()).bottom);
                return WindowInsets.CONSUMED;
            });
        }else{
            window.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_STABLE|
                View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN|View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
            content.setOnApplyWindowInsetsListener((v,insets)->{
                DisplayCutout cutout=Build.VERSION.SDK_INT>=28?insets.getDisplayCutout():null;
                int bottom=insets.getSystemWindowInsetBottom(),bar=Math.min(bottom,insets.getStableInsetBottom());
                activity.insets(Math.max(insets.getSystemWindowInsetLeft(),cutout==null?0:cutout.getSafeInsetLeft()),
                    Math.max(insets.getSystemWindowInsetTop(),cutout==null?0:cutout.getSafeInsetTop()),
                    Math.max(insets.getSystemWindowInsetRight(),cutout==null?0:cutout.getSafeInsetRight()),
                    Math.max(bar,cutout==null?0:cutout.getSafeInsetBottom()),bottom>bar?bottom:0,
                    Build.VERSION.SDK_INT>=29?insets.getMandatorySystemGestureInsets().bottom:0);
                return insets.consumeSystemWindowInsets();
            });
        }
        content.setBackgroundColor(night?0xff0a1530:0xfff5faff);
        bars(window,!night,!night);
    }

    static void bars(Window window,boolean lightStatus,boolean lightNavigation){
        if(Build.VERSION.SDK_INT>=30){
            int status=WindowInsetsController.APPEARANCE_LIGHT_STATUS_BARS;
            int navigation=WindowInsetsController.APPEARANCE_LIGHT_NAVIGATION_BARS;
            window.getInsetsController().setSystemBarsAppearance((lightStatus?status:0)|(lightNavigation?navigation:0),status|navigation);
        }else{
            int status=View.SYSTEM_UI_FLAG_LIGHT_STATUS_BAR,navigation=View.SYSTEM_UI_FLAG_LIGHT_NAVIGATION_BAR;
            View decor=window.getDecorView();
            decor.setSystemUiVisibility((decor.getSystemUiVisibility()&~(status|navigation))|
                (lightStatus?status:0)|(lightNavigation?navigation:0));
        }
    }

    static void motion(View view,boolean active){
        if(view instanceof LiveCamera)return;
        if(Build.VERSION.SDK_INT>=36 && view.getDisplay()!=null && view.getDisplay().hasArrSupport())
            view.setRequestedFrameRate(active?View.REQUESTED_FRAME_RATE_CATEGORY_HIGH:
                View.REQUESTED_FRAME_RATE_CATEGORY_NO_PREFERENCE);
    }

    // Covers the last camera frame until the validated destination is ready.
    static final class ScanSuccess extends View {
        private final Paint ink=new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Path tick=new Path();
        private final ValueAnimator timeline=ValueAnimator.ofFloat(0,720);
        private final android.view.animation.PathInterpolator ease=new android.view.animation.PathInterpolator(.2f,0,0,1);
        private float time;

        ScanSuccess(android.content.Context context){
            super(context);
            setClickable(true);
            ink.setStrokeCap(Paint.Cap.ROUND);
            ink.setStrokeJoin(Paint.Join.ROUND);
            timeline.setDuration(720);
            timeline.setInterpolator(null);
        }
        private float progress(float start,float duration){
            return Math.max(0,Math.min(1,(time-start)/duration));
        }
        void start(View frozen,Runnable finished){
            if(!ValueAnimator.areAnimatorsEnabled()){finished.run();return;}
            timeline.addUpdateListener(animation->{
                time=(float)animation.getAnimatedValue();
                float exit=ease.getInterpolation(progress(490,230));
                frozen.setAlpha(1-exit);
                frozen.setTranslationY(-exit*getHeight()*.045f);
                setAlpha(1-exit);
                invalidate();
            });
            timeline.addListener(new android.animation.AnimatorListenerAdapter(){
                @Override public void onAnimationEnd(android.animation.Animator animation){finished.run();}
            });
            timeline.start();
        }
        @Override protected void onDetachedFromWindow(){
            timeline.removeAllListeners();
            timeline.cancel();
            super.onDetachedFromWindow();
        }
        @Override protected void onDraw(Canvas canvas){
            canvas.drawColor(Color.argb(Math.round(166*progress(0,130)),0,0,0));
            float reveal=ease.getInterpolation(progress(120,170));
            if(reveal==0)return;
            float radius=Math.min(52*getResources().getDisplayMetrics().density,Math.min(getWidth(),getHeight())*.19f);
            radius*=reveal*(1+.08f*progress(490,230));
            canvas.save();
            canvas.translate(getWidth()*.5f,getHeight()*.5f);
            canvas.scale(radius,radius);
            ink.setStyle(Paint.Style.FILL);
            ink.setColor(0xff27e679);
            canvas.drawCircle(0,0,1,ink);
            float t=progress(175,185);
            if(t>0){
                tick.rewind();
                tick.moveTo(-.49f,-.01f);
                float shortArm=Math.min(1,t*3);
                tick.rLineTo(.32f*shortArm,.32f*shortArm);
                float longArm=Math.max(0,(t*3-1)/2);
                if(longArm>0)tick.rLineTo(.66f*longArm,-.66f*longArm);
                ink.setStyle(Paint.Style.STROKE);
                ink.setStrokeWidth(.16f);
                ink.setColor(0xff052a20);
                canvas.drawPath(tick,ink);
            }
            canvas.restore();
        }
    }

    static final class Back implements android.window.OnBackAnimationCallback {
        private final Main owner;
        private final android.view.animation.PathInterpolator easing=new android.view.animation.PathInterpolator(0,0,0,1);
        private View target;
        private boolean panel,route;
        private float startY,progress,direction,vertical;
        private final View.OnLayoutChangeListener resize=(view,l,t,r,b,ol,ot,or,ob)->{
            if(view==target){
                startY=Float.NaN;
                vertical=0;
                transform();
            }
        };
        Back(Main owner){this.owner=owner;}
        @Override public void onBackStarted(android.window.BackEvent event){
            if(owner.reviewing() || !ValueAnimator.areAnimatorsEnabled())return;
            panel=owner.panel();
            if(panel){owner.panelBack(0);return;}
            startY=event.getTouchY();
            route=owner.route();
            if(route){owner.routeBack(0,1,0);return;}
            target=owner.foreground();
            target.animate().cancel();
            target.addOnLayoutChangeListener(resize);
            motion(target,true);
            onBackProgressed(event);
        }
        @Override public void onBackProgressed(android.window.BackEvent event){
            float p=easing.getInterpolation(event.getProgress());
            if(panel){owner.panelBack(p);return;}
            if(route){
                owner.routeBack(p,event.getSwipeEdge()==android.window.BackEvent.EDGE_LEFT?1:-1,event.getTouchY()-startY);
                return;
            }
            if(target==null)return;
            if(Float.isNaN(startY))startY=event.getTouchY();
            vertical=event.getTouchY()-startY;
            direction=event.getSwipeEdge()==android.window.BackEvent.EDGE_LEFT?1:-1;
            progress=p;
            transform();
        }
        private void transform(){
            float p=progress;
            float gap=8*target.getResources().getDisplayMetrics().density;
            float dx=Math.max(0,target.getWidth()*.05f-gap);
            float dy=Math.max(0,target.getHeight()*.05f-gap);
            target.setTranslationX(direction*p*dx);
            target.setTranslationY(p*Math.max(-dy,Math.min(dy,vertical)));
            target.setScaleX(1-.1f*p);
            target.setScaleY(1-.1f*p);
        }
        @Override public void onBackCancelled(){
            if(route){owner.routeBack(-1,0,0);route=false;}
            if(panel){owner.panelBack(-1);panel=false;}
            if(target==null)return;
            View view=target;
            view.removeOnLayoutChangeListener(resize);
            target=null;
            view.animate().scaleX(1).scaleY(1).translationX(0).translationY(0).setDuration(200)
                .setInterpolator(new android.view.animation.PathInterpolator(.05f,.7f,.1f,1))
                .withEndAction(()->motion(view,false)).start();
        }
        @Override public void onBackInvoked(){
            if(route){
                route=false;
                if(!owner.route())return;
                owner.routeBack(-2,0,0);
            }
            if(panel){owner.panelBack(-2);panel=false;}
            if(target!=null){
                View view=target;
                view.removeOnLayoutChangeListener(resize);
                target=null;
                motion(view,false);
                if(view!=owner.foreground())return;
                if(view instanceof android.webkit.WebView){
                    owner.commitPage(()->{
                        if(target==view)return;
                        view.setScaleX(1);view.setScaleY(1);
                        view.setTranslationX(0);view.setTranslationY(0);
                    });
                    return;
                }
            }
            owner.onBackPressed();
        }
    }
}
