#include "draw.h"
#include <zlib.h>
#include <stdlib.h>

static void pack(unsigned char *b, uint32_t x){
    b[0]=(unsigned char)(x>>24);b[1]=(unsigned char)(x>>16);
    b[2]=(unsigned char)(x>>8);b[3]=(unsigned char)x;
}
static void chunk(FILE *f,const char *type,unsigned char *data,uint32_t n){
    unsigned char v[4];
    pack(v,n);fwrite(v,1,4,f);
    fwrite(type,1,4,f);
    uint32_t crc=crc32(0,(const unsigned char*)type,4);
    if(n){crc=crc32(crc,data,n);fwrite(data,1,n,f);}
    pack(v,crc);fwrite(v,1,4,f);
}

unsigned char *pixels_to_zlib(const Page *p,bool png,unsigned long *n){
    bool local_png_callerThread_x_bool_value_flag_alpha_x=png && p->member_draw_callerThread_x_bool_value_flag_alpha_x;
    size_t size=((size_t)(3+local_png_callerThread_x_bool_value_flag_alpha_x)*p->width+png)*p->height;
    unsigned char *raw=malloc(size);
    if(!raw)return NULL;
    unsigned char *d=raw;
    const unsigned char *src=p->pixels;
    for (int y=0;y<p->height;y++){
        if(png)*d++=0;
        for(int x=0;x<p->width;x++,src+=4){
            *d++=src[2];*d++=src[1];*d++=src[0];
            if(local_png_callerThread_x_bool_value_flag_alpha_x)*d++=src[3];
        }
    }
    *n=compressBound((unsigned long)size);
    unsigned char *out=malloc(*n);
    if(out && compress2(out,n,raw,(unsigned long)size,Z_BEST_SPEED)!=Z_OK){free(out);out=NULL;}
    free(raw);
    return out;
}

bool write_png(FILE *f, const Job *job,size_t page){
    Page p;
    if(!draw_page(&p,job,page,job->cfg.mode==PLATE?10:16,false))return false;
    unsigned long n;
    unsigned char *bytes=pixels_to_zlib(&p,true,&n);
    if(bytes){
        unsigned char head[13]={0,0,0,0,0,0,0,0,8,p.member_draw_callerThread_x_bool_value_flag_alpha_x?6:2}, dpi[9];
        pack(head,p.width);pack(head+4,p.height);
        pack(dpi,(uint32_t)(p.scale*1000));pack(dpi+4,(uint32_t)(p.scale*1000));dpi[8]=1;
        fwrite("\211PNG\r\n\032\n",1,8,f);
        chunk(f,"IHDR",head,13);chunk(f,"pHYs",dpi,9);
        chunk(f,"IDAT",bytes,n);chunk(f,"IEND",NULL,0);
    }
    release_page(&p);
    bool ok=bytes && !ferror(f);
    free(bytes);
    return ok;
}
