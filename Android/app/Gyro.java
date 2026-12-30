package net.chint.testsensorpairing;

import java.util.ArrayDeque;
import java.util.Arrays;

// Exposure-time rotations supply search hints to the decoder.
final class Gyro {
    static final long WINDOW=100_000_000L;
    // Retain exposure history independently of the maximum valid sensor gap.
    private static final long HISTORY=500_000_000L;
    private static final double[] IDENTITY={1,0,0,0,1,0,0,0,1};
    private final double cos,sin,side;
    private final ArrayDeque<Rate> rates=new ArrayDeque<>();
    private long latest=-1;
    private Pose current;
    private double[] orientation=IDENTITY;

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
    Gyro(int orientation,boolean front){
        cos=Math.cos(Math.toRadians(orientation));
        sin=Math.sin(Math.toRadians(orientation));
        side=front?-1:1;
    }
    synchronized void clear(){
        if(current!=null)orientation=current.axes;
        rates.clear();
        current=null;
    }
    synchronized void sample(long stamp,float x,float y,float z){
        if(stamp<=latest)return;
        if(!Float.isFinite(x) || !Float.isFinite(y) || !Float.isFinite(z)){
            latest=stamp;
            clear();
            return;
        }
        if(current==null || stamp-latest>WINDOW){
            rates.clear();
            current=new Pose(stamp,new Object(),current==null?orientation:current.axes);
        }
        latest=stamp;
        // Device axes are fixed to the natural display. Transform the inverse
        // rotation into raw camera axes (right, down, forward). Display rotation
        // and the front mirror are still applied once by the normal overlay.
        Rate rate=new Rate(current,stamp,sin*y-side*cos*x,cos*y+side*sin*x,side*z);
        current=rate.at(stamp);
        rates.addLast(rate);
        while(rates.peekFirst().time<=stamp-HISTORY)rates.removeFirst();
    }
    synchronized boolean hasSamples(long now){
        return current!=null && now-latest<=WINDOW;
    }
    synchronized Pose pose(long stamp){
        return latest-stamp>WINDOW?null:exposurePose(stamp);
    }
    synchronized Pose exposurePose(long stamp){
        if(current==null || stamp>latest)return null;
        if(stamp==latest)return current;
        for(Rate rate:rates)if(rate.time>=stamp)return rate.at(stamp);
        return null;
    }
    synchronized double[] axes(Pose from,Pose to){
        if(from==null || to==null || current==null || from.stream!=to.stream ||
                to.stream!=current.stream || from.time>=to.time)return null;
        double[] pair=Arrays.copyOf(from.axes,18);
        System.arraycopy(to.axes,0,pair,9,9);
        return pair;
    }
}
