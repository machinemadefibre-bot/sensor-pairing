#include "draw.h"
#include "label.h"
#include "factory.h"
#include <shellapi.h>
#include <stdlib.h>
#include <limits.h>

char *label_read(const wchar_t *path){
    FILE *file=_wfopen(path,L"rb");
    if(!file)return NULL;
    char *data=NULL;
    int64_t n=_fseeki64(file,0,SEEK_END)?-1:_ftelli64(file);
    if(n>=0 && n<INT_MAX && !_fseeki64(file,0,SEEK_SET)){
        data=malloc((size_t)n+1);
        if(data){
            size_t bytes=fread(data,1,(size_t)n,file);
            data[bytes]=0;
            if(bytes!=(size_t)n || memchr(data,0,bytes) ||
               !MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,data,-1,NULL,0)){
                free(data);data=NULL;
            }
        }
    }
    fclose(file);
    return data;
}

static int command(int n,wchar_t **v,bool print,Job *job){
    Config c={0};
    char local_cli_callerThread_owned_char_array_input_cabinet_x[CODE_LIMIT+1];
    char local_cli_callerThread_owned_char_array_input_payload_x[CODE_LIMIT+1];
    if(n>=4 && !_wcsicmp(v[2],L"--cabinet")){
        if(_wcsicmp(v[1],L"marks") && _wcsicmp(v[1],L"plate"))return 2;
        if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,v[3],-1,
            local_cli_callerThread_owned_char_array_input_cabinet_x,sizeof local_cli_callerThread_owned_char_array_input_cabinet_x,NULL,NULL))return 4;
        c.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x=local_cli_callerThread_owned_char_array_input_cabinet_x;
        v[3]=v[1];
        v+=2;
        n-=2;
        if(n>=4 && !_wcsicmp(v[2],L"--payload")){
            if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,v[3],-1,
                local_cli_callerThread_owned_char_array_input_payload_x,sizeof local_cli_callerThread_owned_char_array_input_payload_x,NULL,NULL))return 4;
            c.member_job_callerThread_borrowed_char_ptrConst_input_payload_x=local_cli_callerThread_owned_char_array_input_payload_x;
            v[3]=v[1];
            v+=2;
            n-=2;
        }
    }
    int expected=n>=2 && !_wcsicmp(v[1],L"marks")?2:4;
    if(n>expected+!print && (!_wcsicmp(v[n-1],L"Q") || !_wcsicmp(v[n-1],L"M"))){
        c.quality=!_wcsicmp(v[n-1],L"Q");
        n--;
    }
    if(n<2+!print)return 2;
    size_t index=0;
    const wchar_t *dest=print?NULL:v[--n];
    if(n==2 && !_wcsicmp(v[1],L"marks")){
        c.mode=MARKS;
    }else if(!print && n==3 && !_wcsicmp(v[1],L"marks")){
        c.mode=MARKS;
        while(index<4 && _wcsicmp(v[2],(const wchar_t *[]){L"TL",L"TR",L"BR",L"BL"}[index]))index++;
        if(index==4)return 2;
    }else if(n==4){
        if(!_wcsicmp(v[1],L"plate")){
            c.mode=PLATE;
            const wchar_t *patterns[LAYOUTS]={L"3",L"3B",L"6",L"9",L"12A",L"12B",L"15-2",L"18-2",L"CUSTOM"};
            const wchar_t *plus=wcschr(v[2],L'+');
            c.gw=plus && !_wcsicmp(plus,L"+GW");
            if(plus && !c.gw)return 2;
            size_t len=c.gw?(size_t)(plus-v[2]):wcslen(v[2]);
            while(c.pattern<LAYOUTS && (len!=wcslen(patterns[c.pattern]) ||
                _wcsnicmp(v[2],patterns[c.pattern],len)))c.pattern++;
            if(c.pattern==LAYOUTS || (c.gw && second_pass(c.pattern)))return 2;
        }else if(!_wcsicmp(v[1],L"device")){
            c.mode=DEVICE;
            const wchar_t *keys[]={L"S1",L"S2",L"S3",L"S4",L"GW",L"RAW"};
            while(c.type<6 && _wcsicmp(v[2],keys[c.type])) c.type++;
            if(c.type==6)return 2;
        }else return 2;
    }else return 2;
    int fmt=print?PDF:format_of(wcsrchr(dest,L'.'));
    if(fmt<0 || (c.mode==PLATE && fmt==SVG))return 2;
    char *in=c.mode==MARKS?_strdup(""):label_read(v[3]);
    if(!in)return 3;
    const wchar_t *err=make_job(job,c,in);
    free(in);
    bool range=fmt==SVG ? (c.mode==MARKS?n==3:job->count==1)
               : (c.mode!=MARKS || n==2) && (fmt!=PNG || pages(job)==1);
    if(err || !range || (fmt==PDF && !sticker_count(job)))return 4;
    return print || save_image(job,dest,fmt,index)?0:5;
}

int label_command(void){
    int n=0;
    wchar_t **v=CommandLineToArgvW(GetCommandLineW(),&n);
    if(!v)return 2;
    bool print=n>1 && !_wcsicmp(v[1],L"print");
    int prefix=print?4:0;
    Job job={0};
    int status=label_start();
    if(!status)status=n>prefix?command(n-prefix,v+prefix,print,&job):2;
    if(print && n>prefix)status=factory_print(v[2],v[3],v[4],status?NULL:&job,status);
    release_job(&job);
    LocalFree(v);
    label_end();
    return status;
}
