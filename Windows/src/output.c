#include "label.h"
#include "draw.h"
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
extern unsigned char *pixels_to_zlib(const Page *,bool,unsigned long *);
extern bool write_png(FILE *,const Job *,size_t);

static void object(FILE *out,int64_t *map,size_t i){
    map[i]=_ftelli64(out);
    fprintf(out,"%zu 0 obj\n",i);
}
static bool pdf_page(FILE *f,int64_t *map,const Job *job,size_t page){
    Page p;
    /* The backdrop and annotations are rasterized. All QR modules remain vectors. */
    if(!draw_page(&p,job,page,8,true))return false;
    unsigned long n;
    unsigned char *data=pixels_to_zlib(&p,false,&n);
    if(!data){release_page(&p);return false;}
    double w=p.width/p.scale, h=p.height/p.scale, unit=72/25.4;
    size_t base=4+4*page;
    object(f,map,base);
    fprintf(f,"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 %.6f %.6f] "
        "/Resources << /XObject << /Bg %zu 0 R >> >> /Contents %zu 0 R >>\nendobj\n",
        w*unit,h*unit,base+1,base+2);
    object(f,map,base+1);
    fprintf(f,"<< /Type /XObject /Subtype /Image /Width %d /Height %d /ColorSpace /DeviceRGB "
        "/BitsPerComponent 8 /Filter /FlateDecode /Length %lu >>\nstream\n",p.width,p.height,n);
    fwrite(data,1,n,f);free(data);
    fputs("\nendstream\nendobj\n",f);
    object(f,map,base+2);
    fprintf(f,"<< /Length %zu 0 R >>\nstream\n",base+3);
    int64_t start=_ftelli64(f);
    fprintf(f,"q %.6f 0 0 %.6f 0 0 cm /Bg Do Q\n"
        "q %.9f 0 0 %.9f 0 %.6f cm 0 g\n",w*unit,h*unit,unit,-unit,h*unit);
    overlays(&p,job,page,f);
    release_page(&p);
    fputs("Q\n",f);
    int64_t length=_ftelli64(f)-start;
    fputs("\nendstream\nendobj\n",f);
    object(f,map,base+3);
    fprintf(f,"%lld\nendobj\n",(long long)length);
    return !ferror(f);
}

static bool pdf_all(FILE *f,const Job *job){
    size_t count=pages(job), objects=4+4*count;
    int64_t *map=calloc(objects,sizeof(*map));
    if(!map)return false;
    fputs("%PDF-1.5\n%\xe2\xe3\xcf\xd3\n",f);
    object(f,map,1);
    fputs("<< /Type /Catalog /Pages 2 0 R /ViewerPreferences << /PrintScaling /None >> >>\nendobj\n",f);
    object(f,map,2);
    fprintf(f,"<< /Type /Pages /Count %zu /Kids [",count);
    for(size_t i=0;i<count;i++)fprintf(f,"%zu 0 R ",4+4*i);
    fputs("] >>\nendobj\n",f);
    object(f,map,3);fputs("<< /Author (KevinHo) >>\nendobj\n",f);
    for(size_t i=0;i<count;i++)if(!pdf_page(f,map,job,i)){free(map);return false;}
    int64_t xref=_ftelli64(f);
    fprintf(f,"xref\n0 %zu\n0000000000 65535 f \n",objects);
    for(size_t i=1;i<objects;i++)fprintf(f,"%010lld 00000 n \n",(long long)map[i]);
    free(map);
    fprintf(f,"trailer\n<< /Root 1 0 R /Info 3 0 R /Size %zu >>\nstartxref\n%lld\n%%%%EOF\n",objects,(long long)xref);
    return !ferror(f);
}

extern bool write_svg(FILE *,const Job *,size_t);
int format_of(const wchar_t *ext){
    if(ext){
        if(!_wcsicmp(ext,L".pdf"))return PDF;
        if(!_wcsicmp(ext,L".png"))return PNG;
        if(!_wcsicmp(ext,L".svg"))return SVG;
    }
    return -1;
}
static bool internal_output_callerThread_x_bool_function_write_atomic_x(const Job *job,const wchar_t *path,int format,size_t page,const char *parameter_output_callerThread_borrowed_char_ptrConst_input_list_x){
    size_t length=wcslen(path)+50;
    wchar_t *tmp=calloc(length,sizeof(*tmp));
    if(!tmp)return false;
    swprintf(tmp,length,L"%ls.%lu.%llu.part",path,GetCurrentProcessId(),GetTickCount64());
    HANDLE h=CreateFileW(tmp,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE){free(tmp);return false;}
    int fd=_open_osfhandle((intptr_t)h,_O_WRONLY|_O_BINARY);
    FILE *f=fd>=0?_fdopen(fd,"wb"):NULL;
    bool ok=false;
    if(f){
        ok=parameter_output_callerThread_borrowed_char_ptrConst_input_list_x?fputs(parameter_output_callerThread_borrowed_char_ptrConst_input_list_x,f)>=0:
            format==PDF?pdf_all(f,job):format==SVG?write_svg(f,job,page):write_png(f,job,page);
        if(fclose(f))ok=false;
        if(ok)ok=MoveFileExW(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
    }else if(fd>=0)_close(fd);
    else CloseHandle(h);
    if(!ok)DeleteFileW(tmp);
    free(tmp);
    return ok;
}

bool save_image(const Job *job,const wchar_t *path,int format,size_t page){
    return internal_output_callerThread_x_bool_function_write_atomic_x(job,path,format,page,NULL);
}
int label_save_list(const wchar_t *parameter_output_callerThread_borrowed_wcharT_ptrConst_input_path_x,const char *parameter_output_callerThread_borrowed_char_ptrConst_input_list_x){
    return parameter_output_callerThread_borrowed_wcharT_ptrConst_input_path_x && parameter_output_callerThread_borrowed_char_ptrConst_input_list_x &&
        internal_output_callerThread_x_bool_function_write_atomic_x(NULL,parameter_output_callerThread_borrowed_wcharT_ptrConst_input_path_x,0,0,parameter_output_callerThread_borrowed_char_ptrConst_input_list_x);
}
