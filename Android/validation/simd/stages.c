/* Separate test translation unit. The measured kernels are the production
   functions, with their inputs and outputs resident in linear memory. */
#include "vision.c"
uint8_t *stage_gray(void) { return gray; }
void rewind_rows(void) { loaded=0; }
uint8_t *stage_prepare(int w,int h) { return prepare(w,h,1); }
uint8_t *stage_work(void) { return work; }
void stage_smooth(void) { denoise(qr->image); }
void stage_filter(int r,int kind) { local_filter(qr->image,r,kind); }
void stage_extract(unsigned x,unsigned y,double k) { extract(qr->image,x,y,k); }
double *stage_matrix(void) { return project[0]; }
void stage_rectify(double x,double y,double k) { rectify(qr->image,x,y,k); }
