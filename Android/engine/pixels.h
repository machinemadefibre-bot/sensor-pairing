#ifndef PAIR_PIXELS_H
#define PAIR_PIXELS_H

#include "binding.h"
#include <stdint.h>
#include <string.h>

#ifdef __wasm_simd128__
#include <wasm_simd128.h>

/* Separate the even and odd RGBA bytes into RB and GA pairs. Each
   weighted sum fits in one unsigned lane, including the rounding bias. */
static inline v128_t luma8(const uint8_t *src) {
    v128_t a=wasm_v128_load(src), b=wasm_v128_load(src+16);
    v128_t rb=wasm_i8x16_shuffle(a,b,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30);
    v128_t ga=wasm_i8x16_shuffle(a,b,1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31);
    v128_t mask=wasm_i16x8_splat(255);
    v128_t r=wasm_i16x8_mul(wasm_v128_and(rb,mask),wasm_i16x8_splat(77));
    v128_t g=wasm_i16x8_mul(wasm_v128_and(ga,mask),wasm_i16x8_splat(150));
    v128_t blue=wasm_i16x8_mul(wasm_u16x8_shr(rb,8),wasm_i16x8_splat(29));
    return wasm_i16x8_add(wasm_i16x8_add(r,g),wasm_i16x8_add(blue,wasm_i16x8_splat(128)));
}

static inline v128_t binomial8(const uint8_t *p) {
    v128_t mid=wasm_u16x8_load8x8(p);
    v128_t sides=wasm_i16x8_add(wasm_u16x8_load8x8(p-1),wasm_u16x8_load8x8(p+1));
    return wasm_i16x8_add(sides,wasm_i16x8_add(mid,mid));
}
#endif

static inline void gray_rgba(uint8_t *dest,const uint8_t *src,unsigned n) {
    unsigned i=0;
#ifdef __wasm_simd128__
    for (;i+16<=n;i+=16) {
        v128_t a=luma8(src+4*i), b=luma8(src+4*i+32);
        wasm_v128_store(dest+i,wasm_i8x16_shuffle(a,b,1,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31));
    }
#endif
    for (;i<n;i++) {
        const uint8_t *s=src+4*i;
        dest[i]=(77*s[0]+150*s[1]+29*s[2]+128)>>8;
    }
}

/* Preserve the border. Compute both [1 2 1] passes before rounding. */
static inline void smooth3(uint8_t *dest,const uint8_t *src,int w,int h) {
    memcpy(dest,src,w);
    memcpy(dest+(h-1)*w,src+(h-1)*w,w);
    for (int y=1;y<h-1;y++) {
        const uint8_t *row=src+y*w;
        uint8_t *out=dest+y*w;
        out[0]=row[0]; out[w-1]=row[w-1];
        int x=1;
#ifdef __wasm_simd128__
        for (;x+8<=w-1;x+=8) {
            const uint8_t *p=row+x;
            v128_t mid=binomial8(p);
            v128_t sides=wasm_i16x8_add(binomial8(p-w),binomial8(p+w));
            v128_t sum=wasm_i16x8_add(sides,wasm_i16x8_add(mid,mid));
            v128_t v=wasm_u16x8_shr(wasm_i16x8_add(sum,wasm_i16x8_splat(8)),4);
            wasm_v128_store64_lane(out+x,wasm_u8x16_narrow_i16x8(v,v),0);
        }
#endif
        for (;x<w-1;x++) {
            const uint8_t *p=row+x;
            int above=p[-w-1]+2*p[-w]+p[-w+1];
            int here=p[-1]+2*p[0]+p[1];
            int below=p[w-1]+2*p[w]+p[w+1];
            out[x]=(above+2*here+below+8)>>4;
        }
    }
}

enum filter { ORIGINAL, LOCAL, FILTERED, LOW_CONTRAST, SHARPEN, UNBIASED, file_hybrid_workerThread_x_enumFilter_value_input_hybrid_x };

static inline uint8_t sharpen(int value,int mean) {
    int level=3*value-2*mean;
    return level<0?0:level>255?255:(uint8_t)level;
}

/* Even before the outgoing row is removed, a column has at most
   (2 * 20 + 2) * 255 = 10710 units. Widen before summing a window. */
static inline void update_columns(uint16_t *col,const uint8_t *row,int w,int add) {
    int x=0;
#ifdef __wasm_simd128__
    for (;x+8<=w;x+=8) {
        v128_t px=wasm_u16x8_load8x8(row+x);
        v128_t a=wasm_v128_load(col+x);
        wasm_v128_store(col+x,add?wasm_i16x8_add(a,px):wasm_i16x8_sub(a,px));
    }
#endif
    for (;x<w;x++) col[x]+=add?row[x]:-row[x];
}

#ifdef __wasm_simd128__
/* Four successive window sums from the inclusive prefix of the deltas. */
static inline v128_t window4(const uint16_t *enter,const uint16_t *leave,int sum) {
    v128_t d=wasm_i32x4_sub(wasm_u32x4_load16x4(enter),wasm_u32x4_load16x4(leave));
    v128_t zero=wasm_i32x4_splat(0);
    d=wasm_i32x4_add(d,wasm_i32x4_shuffle(zero,d,3,4,5,6));
    d=wasm_i32x4_add(d,wasm_i32x4_shuffle(zero,d,2,3,4,5));
    return wasm_i32x4_add(d,wasm_i32x4_splat(sum));
}

static inline void enhance4(uint8_t *out,const uint8_t *src,v128_t sums,int area,int bias,int sharp) {
    v128_t v=wasm_u32x4_extend_low_u16x8(wasm_u16x8_extend_low_u8x16(wasm_v128_load32_zero(src)));
    v128_t result;
    if (sharp) {
        /* At most 41x41 taps. The numerator is an exact binary32 integer,
           and a noninteger quotient is at least 1/1681 from an integer. */
        v128_t n=wasm_i32x4_add(sums,wasm_i32x4_splat(area/2));
        v128_t q=wasm_f32x4_div(wasm_f32x4_convert_i32x4(n),wasm_f32x4_splat((float)area));
        v128_t mean=wasm_i32x4_trunc_sat_f32x4(q);
        result=wasm_i32x4_add(v,wasm_i32x4_shl(wasm_i32x4_sub(v,mean),1));
    } else {
        v128_t n=wasm_i32x4_add(v,wasm_i32x4_splat(bias));
        result=wasm_i32x4_ge(wasm_i32x4_mul(n,wasm_i32x4_splat(area)),sums);
        /* Comparison lanes are all ones or all zeros. */
        v128_t bits=wasm_i8x16_shuffle(result,result,0,4,8,12,0,4,8,12,0,4,8,12,0,4,8,12);
        wasm_v128_store32_lane(out,bits,0);
        return;
    }
    v128_t half=wasm_i16x8_narrow_i32x4(result,result);
    wasm_v128_store32_lane(out,wasm_u8x16_narrow_i16x8(half,half),0);
}
#endif

static inline void window_filter(uint8_t *out,const uint8_t *src,int w,int h,int r,enum filter kind) {
    const int bias=kind==UNBIASED?0:kind==LOW_CONTRAST?2:8;
    uint16_t col[MAX_SAMPLING_SIDE]={0};
    for (int y=-r;y<h;y++) {
        if (y+r<h) update_columns(col,src+(y+r)*w,w,1);
        if (y>r) update_columns(col,src+(y-r-1)*w,w,0);
        if (y<0) continue;
        int ny=(y+r<h?y+r:h-1)-(y>r?y-r:0)+1, sum=0;
        for (int x=-r;x<w;x++) {
#ifdef __wasm_simd128__
            if (x>r && x+4<=w-r) {
                v128_t sums=window4(col+x+r,col+x-r-1,sum);
                enhance4(out+y*w+x,src+y*w+x,sums,(2*r+1)*ny,bias,kind==SHARPEN);
                sum=wasm_i32x4_extract_lane(sums,3);
                x+=3;
                continue;
            }
#endif
            if (x+r<w) sum+=col[x+r];
            if (x>r) sum-=col[x-r-1];
            if (x<0) continue;
            int nx=(x+r<w?x+r:w-1)-(x>r?x-r:0)+1;
            int v=src[y*w+x], area=nx*ny;
            out[y*w+x]=kind==SHARPEN ? sharpen(v,(sum+area/2)/area) :
                (v+bias)*area < sum ? 0 : 255;
        }
    }
}

static inline uint8_t sample_gray(const uint8_t *src,unsigned w,unsigned h,double x,double y) {
    if (!(x>=0 && x<w-1 && y>=0 && y<h-1)) return 255;
    unsigned i=(unsigned)x, j=(unsigned)y;
    const uint8_t *p=src+j*w+i;
    x-=i; y-=j;
    double a=p[0]+x*(p[1]-p[0]), b=p[w]+x*(p[w+1]-p[w]);
    return (uint8_t)(a+y*(b-a)+0.5);
}

#ifdef __wasm_simd128__
/* Each gather reads just the two horizontal neighbours, even at the
   last possible source column. Interpolate both points in binary64. */
static inline v128_t interpolate2(const uint8_t *p,const uint8_t *q,v128_t x) {
    v128_t pairs=wasm_v128_load16_lane(p,wasm_i32x4_splat(0),0);
    pairs=wasm_v128_load16_lane(q,pairs,2);
    v128_t left=wasm_f64x2_convert_low_i32x4(wasm_v128_and(pairs,wasm_i32x4_splat(255)));
    v128_t right=wasm_f64x2_convert_low_i32x4(wasm_u32x4_shr(pairs,8));
    return wasm_f64x2_add(left,wasm_f64x2_mul(x,wasm_f64x2_sub(right,left)));
}

/* For a nonnegative integer < 2^32, adding 2^52 leaves that integer
   exactly in the low word of the binary64 significand. */
static inline v128_t integer_bits(v128_t integral) {
    return wasm_f64x2_add(integral,wasm_f64x2_splat(0x1p52));
}

static inline v128_t blend2(const uint8_t *p,const uint8_t *q,unsigned w,v128_t x,v128_t y) {
    v128_t a=interpolate2(p,q,x), b=interpolate2(p+w,q+w,x);
    v128_t v=wasm_f64x2_add(a,wasm_f64x2_mul(y,wasm_f64x2_sub(b,a)));
    return integer_bits(wasm_f64x2_floor(wasm_f64x2_add(v,wasm_f64x2_splat(0.5))));
}

static inline void sample2(uint8_t *out,const uint8_t *src,unsigned w,unsigned h,v128_t x,v128_t y) {
    v128_t zero=wasm_f64x2_splat(0);
    v128_t okx=wasm_v128_and(wasm_f64x2_ge(x,zero),wasm_f64x2_lt(x,wasm_f64x2_splat(w-1)));
    v128_t oky=wasm_v128_and(wasm_f64x2_ge(y,zero),wasm_f64x2_lt(y,wasm_f64x2_splat(h-1)));
    v128_t keep=wasm_v128_and(okx,oky);
    if (!wasm_v128_any_true(keep)) {
        out[0]=out[1]=255;
        return;
    }
    /* A valid lane guarantees at least 2x2 source pixels. Mask the
       other lane to (0,0) before loading and then whiten its result. */
    x=wasm_v128_and(x,keep); y=wasm_v128_and(y,keep);
    v128_t i=wasm_f64x2_floor(x), j=wasm_f64x2_floor(y);
    v128_t offsets=wasm_i32x4_add(integer_bits(i),wasm_i32x4_mul(integer_bits(j),wasm_i32x4_splat(w)));
    const uint8_t *p=src+wasm_i32x4_extract_lane(offsets,0);
    const uint8_t *q=src+wasm_i32x4_extract_lane(offsets,2);
    x=wasm_f64x2_sub(x,i); y=wasm_f64x2_sub(y,j);
    v128_t result=wasm_v128_or(blend2(p,q,w,x,y),wasm_v128_not(keep));
    out[0]=wasm_u8x16_extract_lane(result,0);
    out[1]=wasm_u8x16_extract_lane(result,8);
}

static inline v128_t affine2(const double *a,v128_t x,double y) {
    v128_t u=wasm_f64x2_mul(x,wasm_f64x2_splat(a[0]));
    return wasm_f64x2_add(wasm_f64x2_add(u,wasm_f64x2_splat(y*a[1])),wasm_f64x2_splat(a[2]));
}
#endif

#endif
