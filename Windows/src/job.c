#include "job.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *const anchors[]={"MOLD|12P_V1|TL","MOLD|12P_V1|TR","MOLD|12P_V1|BR","MOLD|12P_V1|BL"};
const char *const types[]={"S1","S2","S3","S4","GW",NULL};
const int slots[LAYOUTS]={3,3,6,9,12,12,3,6,12};

void release_job(Job *job){
    for (size_t i=0;i<job->count;i++) free(job->codes[i].text);
    free(job->codes);
    free(job->member_job_caller_caption_own_ptr_char_cabinet_x);
    *job=(Job){0};
}

static const wchar_t *put(Code *dest, const char *line, const char *type, bool quality, bool arg_qr_caller_flag_x_val_bool_marker_x){
    if (!*line || !strcmp(line,"-")) return NULL;
    if (strpbrk(line,"|{:/")) type=NULL;
    size_t n=strlen(line);
    if (n>CODE_LIMIT) return L"超过二维码容量";
    size_t bytes=n+1+(type?6:0);
    dest->text=malloc(bytes);
    if (!dest->text) return L"内存不足";
    if (type) snprintf(dest->text,bytes,"YT|%s|%s",type,line);
    else memcpy(dest->text,line,bytes);
    return qr_make(dest->bits,dest->text,quality,arg_qr_caller_flag_x_val_bool_marker_x) ? NULL : L"无法编码，请检查数据长度";
}

/* V2 prefixes the UTF-8 cabinet byte count. The remaining bytes are opaque. */
static const wchar_t *file_job_caller_build_borrow_fnPtrConst_wchar_markers_x(Job *job,Config cfg){
    const char *local_job_caller_input_borrow_ptrConst_char_id_x=cfg.member_job_caller_input_borrow_ptrConst_char_cabinet_x;
    const char *local_job_caller_input_borrow_ptrConst_char_data_x=cfg.member_job_caller_input_borrow_ptrConst_char_payload_x;
    bool local_job_caller_flag_x_val_bool_extended_x=local_job_caller_input_borrow_ptrConst_char_data_x && *local_job_caller_input_borrow_ptrConst_char_data_x;
    if(local_job_caller_input_borrow_ptrConst_char_id_x && *local_job_caller_input_borrow_ptrConst_char_id_x){
        job->member_job_caller_caption_own_ptr_char_cabinet_x=_strdup(local_job_caller_input_borrow_ptrConst_char_id_x);
        if(!job->member_job_caller_caption_own_ptr_char_cabinet_x)return L"内存不足";
    }else if(local_job_caller_flag_x_val_bool_extended_x)return L"请填写柜号";
    for(int a=0;a<CORNERS;a++){
        char local_job_caller_payload_own_arr_char_corner_x[CODE_LIMIT+1];
        const char *local_job_caller_input_borrow_ptrConst_char_position_x=anchors[a];
        if(job->member_job_caller_caption_own_ptr_char_cabinet_x){
            local_job_caller_input_borrow_ptrConst_char_position_x+=sizeof("MOLD|12P_V1|")-1;
            int local_job_caller_length_own_val_int_used_bytes=local_job_caller_flag_x_val_bool_extended_x ?
                snprintf(local_job_caller_payload_own_arr_char_corner_x,sizeof local_job_caller_payload_own_arr_char_corner_x,
                    "V2:%s:%zu:%s%s",local_job_caller_input_borrow_ptrConst_char_position_x,strlen(local_job_caller_input_borrow_ptrConst_char_id_x),
                    local_job_caller_input_borrow_ptrConst_char_id_x,local_job_caller_input_borrow_ptrConst_char_data_x) :
                snprintf(local_job_caller_payload_own_arr_char_corner_x,sizeof local_job_caller_payload_own_arr_char_corner_x,
                    "V1:%s:%s",local_job_caller_input_borrow_ptrConst_char_position_x,local_job_caller_input_borrow_ptrConst_char_id_x);
            if((unsigned)local_job_caller_length_own_val_int_used_bytes>CODE_LIMIT)return L"定位码超过二维码容量";
            local_job_caller_input_borrow_ptrConst_char_position_x=local_job_caller_payload_own_arr_char_corner_x;
        }
        const wchar_t *error=put(job->codes+job->count++,local_job_caller_input_borrow_ptrConst_char_position_x,NULL,
            cfg.quality,job->member_job_caller_caption_own_ptr_char_cabinet_x!=NULL);
        if(error)return error;
    }
    return NULL;
}

/* Consume mutable UTF-8. Empty lines in a tray retain physical positions. */
const wchar_t *make_job(Job *job, Config cfg, char *input){
    *job=(Job){.cfg=cfg};
    job->cfg.member_job_caller_input_borrow_ptrConst_char_cabinet_x=NULL;
    job->cfg.member_job_caller_input_borrow_ptrConst_char_payload_x=NULL;
    if (!strncmp(input,"\xef\xbb\xbf",3)) input+=3;
    size_t len=strlen(input);
    while (len && strchr(" \t\r\n",input[len-1])) input[--len]=0;
    size_t lines=(len>0);
    for(const char *p=input;*p;p++) lines+=*p=='\n';
    if (cfg.mode==MARKS) lines=4;
    if (cfg.mode==PLATE && lines>(size_t)(slots[cfg.pattern]+cfg.gw))
        return L"数据行数超过所选槽位，请核对模板和主机";
    if (!lines && cfg.mode!=PLATE) return L"请输入设备 ID";
    size_t n=cfg.mode==PLATE?TRAY_CODES:lines;
    job->codes=calloc(n,sizeof(Code));
    if (!job->codes) return L"内存不足";
    const wchar_t *error=NULL;
    if (cfg.mode!=DEVICE){
        error=file_job_caller_build_borrow_fnPtrConst_wchar_markers_x(job,cfg);
        if(error)return error;
        if(cfg.mode==MARKS)return NULL;
        job->count=TRAY_CODES;
    }
    for (size_t i=0;i<lines;i++){
        char *line=input;
        input=strchr(line,'\n');
        if(input)*input++=0;
        line+=strspn(line," \t\r");
        len=strlen(line);
        while(len && strchr(" \t\r",line[len-1])) line[--len]=0;
        const char *type;
        size_t k;
        if(cfg.mode==PLATE){
            k=SENSOR+i-cfg.gw;
            type=k==GATEWAY?"GW":type_at(cfg.pattern,(int)k-SENSOR);
        }else{
            if (!*line || !strcmp(line,"-")) continue;
            k=job->count++;
            type=types[cfg.type];
        }
        job->codes[k].source=i+1;
        error=put(job->codes+k,line,type,cfg.quality,false);
        if(error){
            job->errorLine=i+1;
            return error;
        }
    }
    if(!job->count)return L"请输入设备 ID";
    return NULL;
}
