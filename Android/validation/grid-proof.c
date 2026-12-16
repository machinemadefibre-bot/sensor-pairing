/* Compile separately with CBMC. Exercise the actual packed scan and the
   local contrast decision. No image fixtures or decoded data are needed. */
#include "../vendor/quirc/identify.c"
#include "../engine/grid.h"

void verify_word(_Bool ink)
{
    quirc_pixel_t p[sizeof(uint64_t)/sizeof(quirc_pixel_t)];
    __CPROVER_havoc_object(&p);
    int match=1;
    for (unsigned i=0;i<sizeof p/sizeof *p;i++)
        match &= ((p[i]!=0)==ink);
    assert(same_color(p,ink)==match);
}

/* One initial pixel, two packed groups and a possible trailing pixel. */
void verify_run(unsigned x,unsigned w)
{
    quirc_pixel_t row[10];
    __CPROVER_havoc_object(&row);
    __CPROVER_assume(x<w && w<=10);
    int ink=row[x]!=0;
    unsigned end=run_end(row,x,w,ink);
    assert(x<end && end<=w);
    unsigned scalar=x;
    while (scalar<w && (row[scalar]!=0)==ink) scalar++;
    assert(end==scalar);
}

void verify_grid(int x,int y,int fallback)
{
    uint8_t a[9];
    __CPROVER_havoc_object(&a);
    __CPROVER_assume(x>=0 && x<3 && y>=0 && y<3 && fallback>=0 && fallback<=510);
    int low=255,high=0;
    for (int k=0;k<9;k++) {
        int dx=k%3-x,dy=k/3-y;
        if (dx>=-1 && dx<=1 && dy>=-1 && dy<=1) {
            low=low<a[k]?low:a[k];
            high=high>a[k]?high:a[k];
        }
    }
    int mid=high-low<=24?fallback:low+high;
    assert(black_module(a,3,x,y,fallback)==(a[3*y+x]<(mid+1)/2));
}
