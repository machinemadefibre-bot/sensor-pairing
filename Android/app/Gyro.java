package net.chint.testsensorpairing;

import java.util.ArrayDeque;

// Camera-thread only. The overlay is short-lived. Analysis frames can be
// farther apart and use relative rotations from one continuous sensor stream.
final class Gyro {
    static final long WINDOW=100_000_000L;
    private static final double[] IDENTITY={1,0,0,0,1,0,0,0,1};
    private final double cx,cy,focal,cos,sin,side;
    private final ArrayDeque<Rate> rates=new ArrayDeque<>();
    private long latest=-1;
    private Pose current;
    long time;
    float[] visual;

    static final class Pose {
        final long time;
        final Object stream;
        final double[] axes;
        Pose(long time,Object stream,double[] axes){
            this.time=time;this.stream=stream;this.axes=axes;
        }
    }
    private static final class Rate {
        final Pose start;
        final long time;
        final double x,y,z;
        Rate(Pose start,long time,double x,double y,double z){
            this.start=start;this.time=time;this.x=x;this.y=y;this.z=z;
        }
        Pose at(long stamp){
            if(stamp<start.time || stamp>time)return null;
            if(stamp==start.time)return start;
            return new Pose(stamp,start.stream,rotate(start.axes,stamp-start.time));
        }
        // Apply this sample's inverse camera rotation to the three basis rays.
        double[] rotate(double[] from,long duration){
            double dt=duration*1e-9,a=x*dt,b=y*dt,c=z*dt;
            double angle=Math.sqrt(a*a+b*b+c*c);
            if(angle==0)return from;
            double s=Math.sin(angle)/angle,k=(1-Math.cos(angle))/(angle*angle);
            double[] out=new double[9];
            for(int i=0;i<3;i++){
                double x=from[i],y=from[i+3],z=from[i+6];
                double u=b*z-c*y,v=c*x-a*z,w=a*y-b*x;
                out[i]=x+s*u+k*(b*w-c*v);
                out[i+3]=y+s*v+k*(c*u-a*w);
                out[i+6]=z+s*w+k*(a*v-b*u);
            }
            return out;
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
        current=null;
    }
    float[] anchor(long stamp,float[] points){
        if(stamp<time)return null;
        time=stamp;
        visual=points.length==0?null:points;
        // Samples may have arrived while the callback was queued. Retain
        // only the part of their integration after this visual observation.
        return project();
    }
    float[] sample(long stamp,float x,float y,float z){
        if(stamp<=latest)return null;
        if(!Float.isFinite(x) || !Float.isFinite(y) || !Float.isFinite(z)){
            latest=stamp;
            clear();
            return null;
        }
        if(current==null || stamp-latest>WINDOW){
            rates.clear();
            current=new Pose(stamp,new Object(),IDENTITY);
        }
        latest=stamp;
        // Device axes are fixed to the natural display. Transform the inverse
        // rotation into raw camera axes (right, down, forward). Display rotation
        // and the front mirror are still applied once by the normal overlay.
        Rate rate=new Rate(current,stamp,sin*y-side*cos*x,cos*y+side*sin*x,side*z);
        current=rate.at(stamp);
        rates.addLast(rate);
        while(rates.peekFirst().time<=stamp-WINDOW)rates.removeFirst();
        return stamp<=time?null:project();
    }
    boolean pending(long stamp){
        return current!=null && stamp>latest && stamp-latest<WINDOW;
    }
    Pose pose(long stamp){
        if(current==null || stamp>latest || latest-stamp>WINDOW)return null;
        if(stamp==latest)return current;
        for(Rate rate:rates)if(rate.time>=stamp)return rate.at(stamp);
        return null;
    }
    double[] matrix(Pose from,Pose to){
        if(from==null || to==null || current==null || from.stream!=to.stream ||
                to.stream!=current.stream || from.time>=to.time || !(focal>0))return null;
        // Raw NV21 pixels: K * R(to) * R(from)^T * K^-1.
        double[] h=new double[9];
        for(int i=0;i<3;i++)for(int j=0;j<3;j++)
            for(int k=0;k<3;k++)h[3*i+j]+=to.axes[3*i+k]*from.axes[3*j+k];
        for(int i=0;i<9;i+=3){
            h[i]/=focal;h[i+1]/=focal;
            h[i+2]-=h[i]*cx+h[i+1]*cy;
        }
        for(int i=0;i<3;i++){
            h[i]=focal*h[i]+cx*h[6+i];
            h[3+i]=focal*h[3+i]+cy*h[6+i];
        }
        for(double value:h)if(!Double.isFinite(value))return null;
        return h;
    }
    private float[] project(){
        if(visual==null || rates.isEmpty() || latest<=time || latest-time>WINDOW || !(focal>0))return null;
        double[] a=IDENTITY;
        long start=time;
        for(Rate r:rates)if(r.time>start){
            a=r.rotate(a,r.time-start);
            start=r.time;
        }
        float[] out=new float[visual.length];
        for(int i=0;i<out.length;i+=2){
            double x=visual[i]-cx,y=visual[i+1]-cy;
            double depth=a[6]*x+a[7]*y+a[8]*focal;
            if(!(depth>0))return null;
            out[i]=(float)(cx+focal*(a[0]*x+a[1]*y+a[2]*focal)/depth);
            out[i+1]=(float)(cy+focal*(a[3]*x+a[4]*y+a[5]*focal)/depth);
        }
        return out;
    }
}
