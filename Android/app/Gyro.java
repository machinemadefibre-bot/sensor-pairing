package cn.kevinho.thermopair;

import java.util.ArrayDeque;

// Camera-thread only. The visual coordinates stay immutable and are the
// reference for every prediction. Never integrate beyond a few preview frames.
final class Gyro {
    static final long WINDOW=100_000_000L;
    private final double cx,cy,focal,cos,sin,side;
    private final ArrayDeque<Rate> rates=new ArrayDeque<>();
    private long latest;
    long time;
    float[] visual;

    private static final class Rate {
        final long time;
        final double x,y,z;
        Rate(long time,double x,double y,double z){
            this.time=time;this.x=x;this.y=y;this.z=z;
        }
    }
    Gyro(int width,int height,double focal,int orientation,boolean front){
        cx=width*.5;cy=height*.5;this.focal=focal;
        cos=Math.cos(Math.toRadians(orientation));
        sin=Math.sin(Math.toRadians(orientation));
        side=front?-1:1;
    }
    void clear(){
        visual=null;
        rates.clear();
    }
    float[] anchor(long stamp,float[] points){
        if(stamp<time)return null;
        time=stamp;
        visual=points.length==0?null:points;
        // Samples may have arrived while the callback was queued. Retain
        // only the part of their integration after this visual observation.
        trim(stamp);
        return project();
    }
    float[] sample(long stamp,float x,float y,float z){
        if(stamp<=time || stamp<=latest)return null;
        latest=stamp;
        if(!Float.isFinite(x) || !Float.isFinite(y) || !Float.isFinite(z)){
            clear();
            return null;
        }
        // Device axes are fixed to the natural display. Transform the inverse
        // rotation into raw camera axes (right, down, forward). Display rotation
        // and the front mirror are still applied once by the normal overlay.
        rates.addLast(new Rate(stamp,sin*y-side*cos*x,cos*y+side*sin*x,side*z));
        trim(stamp-WINDOW);
        return project();
    }
    private void trim(long through){
        while(!rates.isEmpty() && rates.peekFirst().time<=through)rates.removeFirst();
    }
    private float[] project(){
        if(visual==null || rates.isEmpty() || latest-time>WINDOW || !(focal>0))return null;
        float[] out=visual.clone();
        long start=time;
        for(Rate r:rates){
            double dt=(r.time-start)*1e-9;
            start=r.time;
            double a=r.x*dt,b=r.y*dt,c=r.z*dt;
            double angle=Math.sqrt(a*a+b*b+c*c);
            if(angle==0)continue;
            // Rodrigues rotation of each optical ray, followed by perspective division.
            double s=Math.sin(angle)/angle,k=(1-Math.cos(angle))/(angle*angle);
            for(int i=0;i<out.length;i+=2){
                double x=out[i]-cx,y=out[i+1]-cy;
                double u=b*focal-c*y,v=c*x-a*focal,w=a*y-b*x;
                double depth=focal+s*w+k*(a*v-b*u);
                if(!(depth>0))return null;
                out[i]=(float)(cx+focal*(x+s*u+k*(b*w-c*v))/depth);
                out[i+1]=(float)(cy+focal*(y+s*v+k*(c*u-a*w))/depth);
            }
        }
        return out;
    }
}
