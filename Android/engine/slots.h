#ifndef PAIR_SLOTS_H
#define PAIR_SLOTS_H

uint8_t *slot_source(void) { return gray; }
double *slot_matrix(void) { return project[0]; }
unsigned slot_width(void) { return width; }

/* Enclose every scale using the exact raster radii from read_slot.
   Bound each numerator and the denominator separately using the same
   binary64 operations as rectify(). Keep singular projections local. */
const unsigned *slot_band(double cx,double cy,double ww,double hh) {
    static unsigned band[4];
    double dx=0,dy=0;
    internal_volume_workerThread_x_void_function_result_extent_x(cx,cy,&ww,&hh);
    for (size_t a=0;a<sizeof pitches/sizeof *pitches;a++) {
        double d=fmin(pitches[a],MAX_SAMPLING_SIDE/fmax(ww,hh));
        if (!(d>0)) return NULL;
        dx=fmax(dx,lround(ww*d)*0.5/d);
        dy=fmax(dy,lround(hh*d)*0.5/d);
    }
    double low[3]={INFINITY,INFINITY,INFINITY};
    double high[3]={-INFINITY,-INFINITY,-INFINITY};
    for (int i=0;i<4;i++) {
        double u=(i&1)?cx+dx:cx-dx, v=(i&2)?cy+dy:cy-dy;
        for (int j=0;j<3;j++) {
            double value=affine(project[j],u,v);
            if (!isfinite(value)) return NULL;
            low[j]=fmin(low[j],value);
            high[j]=fmax(high[j],value);
        }
    }
    double zmin=low[2],zmax=high[2];
    if (zmin<=0 && zmax>=0) return NULL;
    unsigned size[2]={width,height};
    for (int j=0;j<2;j++) {
        double lo=fmin(fmin(low[j]/zmin,low[j]/zmax),fmin(high[j]/zmin,high[j]/zmax));
        double hi=fmax(fmax(low[j]/zmin,low[j]/zmax),fmax(high[j]/zmin,high[j]/zmax));
        /* One extra sensor pixel on each side for the Laplacian. */
        band[j]=(unsigned)fmax(0,fmin(size[j]-1,lo-1));
        band[j+2]=(unsigned)fmax(1,fmin(size[j],hi+3));
    }
    if ((band[2]-band[0])*(band[3]-band[1])==width*height) return NULL;
    return band;
}

uint8_t *slot_begin(unsigned w,unsigned rows,unsigned left,unsigned first) {
    if (!frame(w,rows)) return NULL;
    source_x=left;
    source_y=first;
    calibrated=1;
    return gray;
}

#endif
