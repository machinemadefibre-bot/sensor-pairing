#ifndef PAIR_GRID_H
#define PAIR_GRID_H

#include "pixels.h"
#include "quirc_internal.h"

/* Work in modules, not image blocks. A flat patch may be all ink or all
   paper. Fall back to the range of the symbol in that case. */
static inline int black_module(const uint8_t *levels,int size,int x,int y,int fallback) {
    int lo=255,hi=0;
    for (int j=y?y-1:0;j<=y+1 && j<size;j++)
        for (int i=x?x-1:0;i<=x+1 && i<size;i++) {
            int v=levels[j*size+i];
            if (v<lo) lo=v;
            if (v>hi) hi=v;
        }
    int threshold=hi-lo>24?hi+lo:fallback;
    return 2*levels[y*size+x]<threshold;
}

/* The affine finder fit still describes this same candidate. Sample its
   module centres in gray before binarizing, leaving the corners intact. */
static void gray_grid(struct quirc_code *q,const quirc_float_t *c,
                      const uint8_t *src,int w,int h) {
    uint8_t levels[QUIRC_MAX_GRID_SIZE*QUIRC_MAX_GRID_SIZE];
    int size=q->size, dark=255, light=0;
    for (int y=0;y<size;y++) for (int x=0;x<size;x++) {
        double u=x+0.5, v=y+0.5;
        int t=sample_gray(src,w,h,c[0]*u+c[1]*v+c[2],c[3]*u+c[4]*v+c[5]);
        levels[y*size+x]=t;
        if (t<dark) dark=t;
        if (t>light) light=t;
    }
    memset(q->cell_bitmap,0,(size*size+7)/8);
    for (int y=0;y<size;y++) for (int x=0;x<size;x++) {
        int k=y*size+x;
        q->cell_bitmap[k>>3] |= black_module(levels,size,x,y,dark+light) << (k&7);
    }
}

#endif
