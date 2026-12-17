#include "label.h"
#include "draw.h"
#include <stdlib.h>

static Job job;
static Page image;

void label_end(void){
    release_page(&image);
    release_job(&job);
    end_engine();
}

int label_start(void){
    label_end();
    int status=start_engine();
    if(!status)return 0;
    end_engine();
    return status+10;
}

void label_free(char *text){free(text);}
int label_slots(int pattern){
    if((unsigned)pattern>=LAYOUTS)return 0;
    return second_pass(pattern)?-slots[pattern]:slots[pattern];
}

const wchar_t *label_build(int mode,int pattern,int type,int gw,int quality,char *utf8){
    return label_build_cabinet(mode,pattern,type,gw,quality,utf8,NULL);
}

const wchar_t *label_build_cabinet(int mode,int pattern,int type,int gw,int quality,char *utf8,const char *parameter_label_callerThread_borrowed_char_ptrConst_input_cabinet_x){
    return label_build_payload(mode,pattern,type,gw,quality,utf8,parameter_label_callerThread_borrowed_char_ptrConst_input_cabinet_x,NULL);
}

const wchar_t *label_build_payload(int mode,int pattern,int type,int gw,int quality,char *utf8,const char *parameter_label_callerThread_borrowed_char_ptrConst_input_cabinet_x,const char *parameter_label_callerThread_borrowed_char_ptrConst_input_payload_x){
    release_page(&image);
    release_job(&job);
    if(!utf8 || (unsigned)mode>MARKS || (mode==PLATE && (unsigned)pattern>=LAYOUTS) ||
       (mode==DEVICE && (unsigned)type>=6))return L"请检查制码参数";
    Config cfg={mode,pattern,type,gw && !second_pass(pattern),quality,parameter_label_callerThread_borrowed_char_ptrConst_input_cabinet_x,parameter_label_callerThread_borrowed_char_ptrConst_input_payload_x};
    const wchar_t *error=make_job(&job,cfg,utf8);
    if(error)release_job(&job);
    return error;
}

int label_count(void){return (int)job.count;}
int label_dimensions(int anchor,int *margin,int *cut){
    LabelSize size=anchor==2?(LabelSize){20,3}:label_size(anchor!=0);
    *margin=size.margin;
    *cut=cut_size(size);
    return size.ink;
}
int label_sticker_count(void){return (int)sticker_count(&job);}
int label_pages(void){return (int)pages(&job);}
int label_page_size(void){return PER_PAGE;}

const char *label_text(int index){
    return (size_t)index<job.count?job.codes[index].text:NULL;
}

static const unsigned char *preview(int page,int *width,int *height,bool stickers){
    release_page(&image);
    *width=*height=0;
    if((size_t)page>=pages(&job) || !draw_preview(&image,&job,page,stickers))return NULL;
    *width=image.width;
    *height=image.height;
    return image.pixels;
}

const unsigned char *label_preview(int page,int *width,int *height){
    return preview(page,width,height,false);
}
const unsigned char *label_stickers(int page,int *width,int *height){
    return preview(page,width,height,true);
}

int label_save(const wchar_t *path,int format,int index){
    if((unsigned)format>SVG || format_of(wcsrchr(path,L'.'))!=format)return -1;
    if(format==PDF && !sticker_count(&job))return 0;
    if(format==SVG){
        if(job.cfg.mode==PLATE || !label_text(index))return 0;
    }else if((size_t)index>=pages(&job))return 0;
    return save_image(&job,path,format,index);
}
