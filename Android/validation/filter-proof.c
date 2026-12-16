/* Exercise the production filtering code on the smallest complete interior
   stencil. The nine bytes and the two arguments to sharpen are unrestricted. */
#include <assert.h>
#include "../engine/vision.c"
void verify_filter(uint8_t value,uint8_t mean) {
    uint8_t src[9],dst[9];
    __CPROVER_havoc_object(&src);
    work=dst;
    qw=qh=3;
    denoise(src);
    int sum=(src[0]+2*src[1]+src[2])+
        2*(src[3]+2*src[4]+src[5])+(src[6]+2*src[7]+src[8]);
    assert(sum>=0 && sum<=4080);
    assert(dst[4]==(sum+8)/16);
    assert(dst[0]==src[0]&&dst[1]==src[1]&&dst[2]==src[2]&&dst[3]==src[3]);
    assert(dst[5]==src[5]&&dst[6]==src[6]&&dst[7]==src[7]&&dst[8]==src[8]);
    int wanted=3*value-2*mean;
    assert(sharpen(value,mean)==(wanted<0?0:wanted>255?255:wanted));
}
