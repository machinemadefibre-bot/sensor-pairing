/* A single lane under the production integer bounds, independent of
   alignment. CBMC models lane arithmetic, not the intrinsic lowering. */
#include <assert.h>
#include <limits.h>
#include "pixels.h"

void verify_bits(uint8_t r,uint8_t g,uint8_t b,uint8_t a,uint32_t k,
                 uint16_t prev,uint8_t in,uint8_t away,int sum,
                 int d0,int d1,int d2,int d3,unsigned n,unsigned i,int w,int x,int radius) {
    uint8_t px[4]={r,g,b,a},ref;
    gray_rgba(&ref,px,1);
    uint16_t rb=r+256*b, ga=g+256*a;
    int v=77*(rb&255)+150*(ga&255)+29*(rb>>8)+128;
    assert(v<=UINT16_MAX && (v>>8)==ref);

    /* Low bits of the IEEE-754 binary64 significand. */
    double packed=(double)k+4503599627370496.0;
    uint64_t word;
    memcpy(&word,&packed,sizeof word);
    assert((uint32_t)word==k);

    /* One complete vertical transition, including the transient extra row. */
    __CPROVER_assume(prev<=41*255 && prev>=away);
    uint16_t col=prev;
    update_columns(&col,&in,1,1);
    assert(col==prev+in && col<=42*255);
    update_columns(&col,&away,1,0);
    assert(col==prev+in-away);
    __CPROVER_assume(sum>=0 && sum<=41*41*255);
    __CPROVER_assume(d0>=-10455 && d0<=10455 && d1>=-10455 && d1<=10455);
    __CPROVER_assume(d2>=-10455 && d2<=10455 && d3>=-10455 && d3<=10455);
    int s0=d0, s1=d1+d0, s2=d2+d1, s3=d3+d2;
    assert(sum+s0==sum+d0);
    assert(sum+s1==sum+d0+d1);
    assert(sum+(s2+s0)==sum+d0+d1+d2);
    assert(sum+(s3+s1)==sum+d0+d1+d2+d3);

    __CPROVER_assume(n<=UINT_MAX/4 && i<=n);
    if (i+16<=n) assert(4*i+63<4*n);
    __CPROVER_assume(w>=2 && w<=MAX_SAMPLING_SIDE && x>=0 && x<w);
    __CPROVER_assume(radius>=0 && radius<=20);
    if (x>=1 && x+8<=w-1) assert(x-1>=0 && x+8<w);
    if (x>radius && x+4<=w-radius) {
        assert(x-radius-1>=0 && x+radius+3<w);
        assert(x+3<w);
    }
}
