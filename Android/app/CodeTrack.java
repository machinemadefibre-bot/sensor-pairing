package net.chint.testsensorpairing;

// Match only the centre of an already decoded symbol. The template is always
// sampled from that frame, so a lost symbol cannot drift onto its neighbour.
final class CodeTrack {
    private static final int HALF=5, N=(HALF*2+1)*(HALF*2+1);
    private final int w,h,step,cx,cy;
    private final byte[] pattern;
    private final int[] sample;
    private final boolean display;
    private final double energy;
    private final float x,y;
    private int dx,dy;
    private volatile boolean visible;
    private boolean first=true;
    boolean visible(){return visible;}

    CodeTrack(byte[] source,int w,int h,float x,float y,float radius){
        this.x=x;this.y=y;this.w=w;this.h=h;
        display=false;sample=new int[N];
        cx=Math.round(x);cy=Math.round(y);
        step=Math.max(1,Math.round(radius/HALF));
        visible=inside(cx,cy);
        int k=0,sum=0,sq=0;
        if(visible)for(int j=-HALF;j<=HALF;j++)for(int i=-HALF;i<=HALF;i++){
            int a=value(source,(cy+j*step)*w+cx+i*step);
            sample[k++]=a;sum+=a;sq+=a*a;
        }
        // Remove the mean so a change in exposure does not shift the dot.
        for(int i=0;i<N;i++)sample[i]=N*sample[i]-sum;
        energy=(double)N*sq-(double)sum*sum;
        // Tracks can outlive their original callback buffer. Keep just the
        // dense samples used for identity checks, never the full NV21 frame.
        int margin=HALF*step-1,stride=Math.max(1,margin/16);
        int side=2*margin/stride+1;
        pattern=new byte[side*side];
        k=0;
        if(visible)for(int j=-margin;j<=margin;j+=stride)for(int i=-margin;i<=margin;i+=stride)
            pattern[k++]=(byte)value(source,(cy+j)*w+cx+i);
    }
    // The overlay and decoder share immutable samples, never a search position.
    private CodeTrack(CodeTrack source){
        w=source.w;h=source.h;step=source.step;cx=source.cx;cy=source.cy;
        x=source.x;y=source.y;
        sample=source.sample;pattern=source.pattern;energy=source.energy;
        display=true;visible=inside(cx,cy);
    }
    CodeTrack dot(){return new CodeTrack(this);}
    void predict(float u,float v){dx=Math.round(u-x);dy=Math.round(v-y);}
    private boolean inside(int u,int v){
        int margin=HALF*step;
        return u>=margin && u+margin<w-1 && v>=margin && v+margin<h-1;
    }
    private int value(byte[] a,int i){
        return ((a[i]&255)+(a[i+1]&255)+(a[i+w]&255)+(a[i+w+1]&255))/4;
    }
    private double score(byte[] frame,int cx,int cy){
        if(!inside(cx,cy))return 0;
        int margin=HALF*step;
        int k=0,sum=0,sq=0,dot=0;
        for(int j=cy-margin;j<=cy+margin;j+=step){
            int start=j*w+cx-margin;
            for(int i=start;i<=start+2*margin;i+=step){
                int b=value(frame,i);
                dot+=b*sample[k++];sum+=b;sq+=b*b;
            }
        }
        return dot>0?(double)dot*dot/(energy*((double)N*sq-(double)sum*sum)):0;
    }
    private static double peak(double before,double center,double after){
        double curvature=2*center-before-after;
        return curvature>0?Math.max(-.5,Math.min(.5,.5*(after-before)/curvature)):0;
    }
    // The sparse correlation peak estimates motion. Compare the dense pattern
    // separately: related payloads can share most of the sparse samples.
    private boolean agrees(byte[] frame,double best,int u,int v){
        double a=peak(score(frame,u-1,v),best,score(frame,u+1,v));
        double b=peak(score(frame,u,v-1),best,score(frame,u,v+1));
        int ox=a<0?-1:1,oy=b<0?-w:w;
        a=Math.abs(a);b=Math.abs(b);
        int margin=HALF*step-1,stride=Math.max(1,margin/16);
        int to=v*w+u;
        double meanA=0,meanB=0,balance=0,horizontal=0,vertical=0,sum=0,total=0;
        int n=0;
        for(int pass=0;pass<2;pass++){
            int index=0;
            for(int j=-margin;j<=margin;j+=stride)for(int i=-margin;i<=margin;i+=stride){
                int k=j*w+i,p=to+k;
                double old=pattern[index++]&255;
                double now=(1-b)*((1-a)*value(frame,p)+a*value(frame,p+ox))+
                    b*((1-a)*value(frame,p+oy)+a*value(frame,p+ox+oy));
                if(pass==0){meanA+=old;meanB+=now;n++;}
                else{
                    double product=(old-meanA)*(now-meanB);
                    if(display){
                        sum+=product;total+=Math.abs(product);
                        continue;
                    }
                    double vote=product-.90*Math.abs(product);
                    balance+=vote;
                    horizontal+=Integer.signum(i)*vote;
                    vertical+=Integer.signum(j)*vote;
                }
            }
            if(pass==0){meanA/=n;meanB/=n;}
        }
        if(display)return sum>.90*total;
        // Apply the same polarity test to both halves of each axis. The two
        // half scores are (balance +/- difference)/2, sharing the centre line.
        return balance>Math.max(Math.abs(horizontal),Math.abs(vertical));
    }
    private boolean match(byte[] frame,int stride,int range){
        double best=0;
        int u=cx+dx,v=cy+dy;
        for(;stride>0;stride/=2){
            int originX=u,originY=v;
            for(int j=-range;j<=range;j++)for(int i=-range;i<=range;i++){
                int a=originX+i*stride,b=originY+j*stride;
                double s=score(frame,a,b);
                if(s>best){best=s;u=a;v=b;}
            }
            range=2;
        }
        if(best<=0 || !agrees(frame,best,u,v))return false;
        dx=u-cx;dy=v-cy;
        return true;
    }
    boolean locate(byte[] frame,float[] out,int offset){
        if(frame!=null){
            if(!visible)return false;
            int stride=Math.max(1,step/2);
            // A queued callback can be skipped while awaiting a fresh frame.
            // Retry from the last verified position within the original search radius.
            visible=match(frame,stride,first?HALF*step/stride:3) ||
                (!display && !first && match(frame,stride,HALF*step/stride));
            first=false;
            if(!visible)return false;
        }
        out[offset]=x+(frame==null?0:dx);
        out[offset+1]=y+(frame==null?0:dy);
        return true;
    }
}
