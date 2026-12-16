/* Exercise the production C interface with resource faults isolated to this driver. */
#include "label.h"
#include "draw.h"
#include "wasm3.h"
#include <assert.h>
#include <stdlib.h>
#include <zlib.h>
static int failm,failc,failz;
static int fail_setup;
IM3Environment __real_m3_NewEnvironment(void);
IM3Runtime __real_m3_NewRuntime(IM3Environment,uint32_t,void *);
M3Result __real_m3_LoadModule(IM3Runtime,IM3Module);
IM3Environment __wrap_m3_NewEnvironment(void){
    return fail_setup==1?NULL:__real_m3_NewEnvironment();
}
IM3Runtime __wrap_m3_NewRuntime(IM3Environment e,uint32_t b,void *p){
    return fail_setup==2?NULL:__real_m3_NewRuntime(e,b,p);
}
M3Result __wrap_m3_LoadModule(IM3Runtime r,IM3Module m){
    return fail_setup==3?"test load failure":__real_m3_LoadModule(r,m);
}
void *__real_malloc(size_t);
void *__real_calloc(size_t,size_t);
int __real_compress2(Bytef*,uLongf*,const Bytef*,uLong,int);
void *__wrap_malloc(size_t n){if(failm && !--failm)return NULL;return __real_malloc(n);}
void *__wrap_calloc(size_t n,size_t k){if(failc && !--failc)return NULL;return __real_calloc(n,k);}
int __wrap_compress2(Bytef *a,uLongf *b,const Bytef *c,uLong d,int e){
    return failz?Z_MEM_ERROR:__real_compress2(a,b,c,d,e);
}
int main(void){
    for(fail_setup=3;fail_setup;fail_setup--)assert(label_start()!=0);
    assert(!label_start());
    assert(label_slots(T15_SECOND)==-3 && label_slots(T18_SECOND)==-6 && label_slots(T12B)==12);
    assert(!label_slots(-1) && label_page_size()==35);
    int w,h; char empty[]="",slot[]="A";
    assert(label_dimensions(2,&w,&h)==20 && w==3 && h==26);
    assert(!label_build_cabinet(MARKS,0,0,0,0,empty,"柜:A"));
    assert(!strcmp(label_text(0),"V1:TL:柜:A") && !strcmp(label_text(3),"V1:BL:柜:A"));
    assert(!label_build(PLATE,T15_SECOND,0,1,0,slot));
    assert(!label_text(4) && !strcmp(label_text(5),"YT|S2|A"));
    assert(label_preview(0,&w,&h) && w==1560 && h==2040);
    assert(label_sticker_count()==13 && label_stickers(0,&w,&h) && w==1260 && h==1782);
    char tray[]="GW\nA\n-\nB";
    assert(!label_build(PLATE,T12B,0,1,0,tray));
    assert(label_sticker_count()==17 && label_stickers(0,&w,&h) && w==1260 && h==1782);
    assert(label_save(L"build/bridge-plate.pdf",PDF,0));
    assert(!label_build(PLATE,T3,0,0,0,empty));
    assert(label_sticker_count()==11 && label_save(L"build/bridge-empty.pdf",PDF,0));
    assert(!label_save(L"bad.svg",SVG,0));
    assert(label_build(DEVICE,0,0,0,0,empty) && !label_count());
    assert(!label_sticker_count() && !label_save(L"empty.pdf",PDF,0));
    assert(!label_preview(0,&w,&h) && !w && !h && !label_pages());
    assert(label_build(DEVICE,0,-1,0,0,slot) && label_build(PLATE,-1,0,0,0,slot));
    assert(label_build(-1,0,0,0,0,slot) && label_build(MARKS,0,0,0,0,NULL));
    char raw[]="YT|raw\noriginal";
    assert(!label_build(DEVICE,0,5,0,0,raw) && label_sticker_count()==2);
    assert(label_stickers(0,&w,&h) && w>h);
    char list[2*(PER_PAGE+1)+1];
    for(int i=0;i<PER_PAGE+1;i++)memcpy(list+2*i,"A\n",2);
    list[sizeof list-1]=0;
    assert(!label_build(DEVICE,0,0,0,1,list));
    assert(label_pages()==2 && label_count()==36 && !label_text(-1));
    assert(label_preview(0,&w,&h) && w<h);
    const unsigned char *pixels=label_preview(1,&w,&h);
    assert(pixels && w==1560 && h==w && pixels[3]==255);
    assert(!label_save(L"bad.svg",SVG,36) && !label_save(L"bad.png",PNG,2));
    assert(label_save(L"bad.svg",PDF,0)==-1 && label_save(L"bad.svg",-1,0)==-1);
    assert(label_save(L"build/bridge-last.svg",SVG,35)==1);
    failc=1;assert(label_build(MARKS,0,0,0,0,empty));
    failm=1;assert(label_build(MARKS,0,0,0,0,empty));
    assert(!label_build(MARKS,0,0,0,0,empty));
    assert(label_preview(0,&w,&h) && w==1260 && h==1782);
    assert(label_sticker_count()==24);
    int edge,cut;
    assert(label_dimensions(0,&edge,&cut)==10 && edge==2 && cut==14);
    assert(label_dimensions(1,&edge,&cut)==18 && edge==4 && cut==26);
    Job marks;
    assert(!make_job(&marks,(Config){.mode=MARKS},empty));
    HDC dc=CreateCompatibleDC(NULL);
    HBITMAP image=CreateBitmap(1500,2100,1,1,NULL);
    HGDIOBJ original=SelectObject(dc,image);
    assert(!draw_stickers(NULL,&marks,0) && draw_stickers(dc,&marks,0));
    SelectObject(dc,original);
    DeleteObject(image);
    DeleteDC(dc);
    release_job(&marks);
    FILE *f=fopen("build/bridge-keep.pdf","wb");assert(f);fputs("keep",f);assert(!fclose(f));
    for(int i=1;i<=5;i++){
        failc=i<=2?i:0;failm=i>=3 && i<=4?i-2:0;failz=i==5;
        assert(!label_save(L"build/bridge-keep.pdf",PDF,0));
        assert(!failc&&!failm);
    }
    assert(!label_save(L"build/bridge-keep.png",PNG,0));
    failz=0;
    char *out=label_read(L"build/bridge-keep.pdf");
    assert(out && !strcmp(out,"keep"));label_free(out);
    label_end();label_end();
    puts("Bridge OK");return 0;
}
