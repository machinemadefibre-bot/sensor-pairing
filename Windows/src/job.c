#include "job.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *const anchors[]={"MOLD|12P_V1|TL","MOLD|12P_V1|TR","MOLD|12P_V1|BR","MOLD|12P_V1|BL"};
const char *const types[]={"S1","S2","S3","S4","GW",NULL};
const int slots[LAYOUTS]={3,3,6,9,12,12,3,6,12};

void release_job(Job *job){
    for (size_t i=0;i<job->count;i++) free(job->codes[i].text);
    free(job->codes);
    for(int local_job_callerThread_x_int_value_index_sensor_x=0;local_job_callerThread_x_int_value_index_sensor_x<ROWS*PHASES;local_job_callerThread_x_int_value_index_sensor_x++)free(job->member_job_callerThread_owned_wcharT_arrayPtr_caption_positions_x[local_job_callerThread_x_int_value_index_sensor_x]);
    free(job->member_job_callerThread_owned_char_ptr_caption_cabinet_x);
    *job=(Job){0};
}

static const wchar_t *put(Code *dest, const char *line, const char *type, bool quality, bool parameter_qr_callerThread_x_bool_value_flag_marker_x){
    if (!*line || !strcmp(line,"-")) return NULL;
    if (strpbrk(line,"|{:/")) type=NULL;
    size_t n=strlen(line);
    if (n>CODE_LIMIT) return L"超过二维码容量";
    size_t bytes=n+1+(type?6:0);
    dest->text=malloc(bytes);
    if (!dest->text) return L"内存不足";
    if (type) snprintf(dest->text,bytes,"YT|%s|%s",type,line);
    else memcpy(dest->text,line,bytes);
    return qr_make(dest->bits,dest->text,quality,parameter_qr_callerThread_x_bool_value_flag_marker_x) ? NULL : L"无法编码，请检查数据长度";
}

/* V2 prefixes the UTF-8 cabinet byte count. The remaining bytes are opaque. */
static const wchar_t *internal_job_callerThread_borrowed_wcharT_functionPtrConst_build_markers_x(Job *job,Config cfg){
    const char *local_job_callerThread_borrowed_char_ptrConst_input_id_x=cfg.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x;
    const char *local_job_callerThread_borrowed_char_ptrConst_input_data_x=cfg.member_job_callerThread_borrowed_char_ptrConst_input_payload_x;
    bool local_job_callerThread_x_bool_value_flag_extended_x=local_job_callerThread_borrowed_char_ptrConst_input_data_x && *local_job_callerThread_borrowed_char_ptrConst_input_data_x;
    if(local_job_callerThread_borrowed_char_ptrConst_input_id_x && *local_job_callerThread_borrowed_char_ptrConst_input_id_x){
        job->member_job_callerThread_owned_char_ptr_caption_cabinet_x=_strdup(local_job_callerThread_borrowed_char_ptrConst_input_id_x);
        if(!job->member_job_callerThread_owned_char_ptr_caption_cabinet_x)return L"内存不足";
    }else if(local_job_callerThread_x_bool_value_flag_extended_x)return L"请填写柜号";
    for(int a=0;a<CORNERS;a++){
        char local_job_callerThread_owned_char_array_payload_corner_x[CODE_LIMIT+1];
        const char *local_job_callerThread_borrowed_char_ptrConst_input_position_x=anchors[a];
        if(job->member_job_callerThread_owned_char_ptr_caption_cabinet_x){
            local_job_callerThread_borrowed_char_ptrConst_input_position_x+=sizeof("MOLD|12P_V1|")-1;
            int local_job_callerThread_owned_int_value_length_used_byte=local_job_callerThread_x_bool_value_flag_extended_x ?
                snprintf(local_job_callerThread_owned_char_array_payload_corner_x,sizeof local_job_callerThread_owned_char_array_payload_corner_x,
                    "V2:%s:%zu:%s%s",local_job_callerThread_borrowed_char_ptrConst_input_position_x,strlen(local_job_callerThread_borrowed_char_ptrConst_input_id_x),
                    local_job_callerThread_borrowed_char_ptrConst_input_id_x,local_job_callerThread_borrowed_char_ptrConst_input_data_x) :
                snprintf(local_job_callerThread_owned_char_array_payload_corner_x,sizeof local_job_callerThread_owned_char_array_payload_corner_x,
                    "V1:%s:%s",local_job_callerThread_borrowed_char_ptrConst_input_position_x,local_job_callerThread_borrowed_char_ptrConst_input_id_x);
            if((unsigned)local_job_callerThread_owned_int_value_length_used_byte>CODE_LIMIT)return L"定位码超过二维码容量";
            local_job_callerThread_borrowed_char_ptrConst_input_position_x=local_job_callerThread_owned_char_array_payload_corner_x;
        }
        const wchar_t *error=put(job->codes+job->count++,local_job_callerThread_borrowed_char_ptrConst_input_position_x,NULL,
            cfg.quality,job->member_job_callerThread_owned_char_ptr_caption_cabinet_x!=NULL);
        if(error)return error;
    }
    return NULL;
}

/* Only the structured list escapes literal percent and tab, once. */
static void internal_job_callerThread_x_void_function_decode_unescape_x(char *parameter_job_callerThread_borrowed_char_ptr_input_field_x){
    char *local_job_callerThread_borrowed_char_ptr_output_cursor_x=parameter_job_callerThread_borrowed_char_ptr_input_field_x;
    while(*parameter_job_callerThread_borrowed_char_ptr_input_field_x){
        if(!strncmp(parameter_job_callerThread_borrowed_char_ptr_input_field_x,"%09",3)){
            *local_job_callerThread_borrowed_char_ptr_output_cursor_x++='\t';
            parameter_job_callerThread_borrowed_char_ptr_input_field_x+=3;
        }else if(!strncmp(parameter_job_callerThread_borrowed_char_ptr_input_field_x,"%25",3)){
            *local_job_callerThread_borrowed_char_ptr_output_cursor_x++='%';
            parameter_job_callerThread_borrowed_char_ptr_input_field_x+=3;
        }else *local_job_callerThread_borrowed_char_ptr_output_cursor_x++=*parameter_job_callerThread_borrowed_char_ptr_input_field_x++;
    }
    *local_job_callerThread_borrowed_char_ptr_output_cursor_x=0;
}

/* Negative slot denotes the separate gateway row. */
static const wchar_t *internal_job_callerThread_borrowed_wcharT_functionPtrConst_parse_row_x(
        char **parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x,int parameter_job_callerThread_x_int_value_index_slot_x,bool parameter_job_callerThread_x_bool_value_flag_gateway_x,wchar_t **parameter_job_callerThread_borrowed_wcharT_ptrPtr_output_caption_x){
    char local_job_callerThread_owned_char_array_caption_name_x[]={'A'+parameter_job_callerThread_x_int_value_index_slot_x%PHASES,'1'+parameter_job_callerThread_x_int_value_index_slot_x/PHASES,0};
    const char *local_job_callerThread_borrowed_char_ptrConst_input_key_x=
        parameter_job_callerThread_x_int_value_index_slot_x<0?(parameter_job_callerThread_x_bool_value_flag_gateway_x?"GW":"-"):local_job_callerThread_owned_char_array_caption_name_x;
    char *local_job_callerThread_borrowed_char_ptr_input_position_x=strchr(*parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x,'\t');
    if(!local_job_callerThread_borrowed_char_ptr_input_position_x)return L"请核对自定义清单列";
    *local_job_callerThread_borrowed_char_ptr_input_position_x++=0;
    if(strcmp(*parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x,local_job_callerThread_borrowed_char_ptrConst_input_key_x))return L"请核对槽位顺序和采集器选项";
    *parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x=local_job_callerThread_borrowed_char_ptr_input_position_x;
    local_job_callerThread_borrowed_char_ptr_input_position_x=strchr(*parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x,'\t');
    if(!local_job_callerThread_borrowed_char_ptr_input_position_x)return L"请核对自定义清单列";
    *local_job_callerThread_borrowed_char_ptr_input_position_x++=0;
    local_job_callerThread_borrowed_char_ptr_input_position_x[strcspn(local_job_callerThread_borrowed_char_ptr_input_position_x,"\r")]=0;
    if(strchr(local_job_callerThread_borrowed_char_ptr_input_position_x,'\t'))return L"请核对自定义清单列";
    internal_job_callerThread_x_void_function_decode_unescape_x(*parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x);
    if(parameter_job_callerThread_x_int_value_index_slot_x<0)return (*local_job_callerThread_borrowed_char_ptr_input_position_x || (!parameter_job_callerThread_x_bool_value_flag_gateway_x && **parameter_job_callerThread_borrowed_char_ptrPtr_input_id_x))?L"请核对采集器行":NULL;
    if(!*local_job_callerThread_borrowed_char_ptr_input_position_x)return NULL;
    internal_job_callerThread_x_void_function_decode_unescape_x(local_job_callerThread_borrowed_char_ptr_input_position_x);
    int local_job_callerThread_x_int_value_length_count_units=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,local_job_callerThread_borrowed_char_ptr_input_position_x,-1,NULL,0);
    if(!local_job_callerThread_x_int_value_length_count_units)return L"请使用 UTF-8 清单";
    *parameter_job_callerThread_borrowed_wcharT_ptrPtr_output_caption_x=malloc((size_t)local_job_callerThread_x_int_value_length_count_units*sizeof(wchar_t));
    if(!*parameter_job_callerThread_borrowed_wcharT_ptrPtr_output_caption_x)return L"内存不足";
    MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,local_job_callerThread_borrowed_char_ptr_input_position_x,-1,*parameter_job_callerThread_borrowed_wcharT_ptrPtr_output_caption_x,local_job_callerThread_x_int_value_length_count_units);
    return NULL;
}

/* Consume mutable UTF-8. Empty lines in a tray retain physical positions. */
const wchar_t *make_job(Job *job, Config cfg, char *input){
    *job=(Job){.cfg=cfg};
    job->cfg.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x=NULL;
    job->cfg.member_job_callerThread_borrowed_char_ptrConst_input_payload_x=NULL;
    if (!strncmp(input,"\xef\xbb\xbf",3)) input+=3;
    size_t len=strlen(input);
    static const char local_job_callerThread_x_char_arrayConst_caption_header_x[]="槽位\t设备ID\t安装位置";
    bool local_job_callerThread_x_bool_value_flag_tsv_x=cfg.mode==PLATE && cfg.pattern==TCUSTOM &&
        !strncmp(input,local_job_callerThread_x_char_arrayConst_caption_header_x,sizeof local_job_callerThread_x_char_arrayConst_caption_header_x-1) &&
        (input[sizeof local_job_callerThread_x_char_arrayConst_caption_header_x-1]=='\n' || !strncmp(input+sizeof local_job_callerThread_x_char_arrayConst_caption_header_x-1,"\r\n",2));
    while(len && strchr(local_job_callerThread_x_bool_value_flag_tsv_x?"\r\n":" \t\r\n",input[len-1]))input[--len]=0;
    size_t lines=(len>0);
    for(const char *p=input;*p;p++) lines+=*p=='\n';
    if(local_job_callerThread_x_bool_value_flag_tsv_x){
        if(lines!=2+ROWS*PHASES)return L"请核对自定义清单行数";
        input=strchr(input,'\n')+1;
        lines--;
    }
    if (cfg.mode==MARKS) lines=4;
    if (cfg.mode==PLATE && !local_job_callerThread_x_bool_value_flag_tsv_x && lines>(size_t)(slots[cfg.pattern]+cfg.gw))
        return L"数据行数超过所选槽位，请核对模板和主机";
    if (!lines && cfg.mode!=PLATE) return L"请输入设备 ID";
    size_t n=cfg.mode==PLATE?TRAY_CODES:lines;
    job->codes=calloc(n,sizeof(Code));
    if (!job->codes) return L"内存不足";
    const wchar_t *error=NULL;
    if (cfg.mode!=DEVICE){
        error=internal_job_callerThread_borrowed_wcharT_functionPtrConst_build_markers_x(job,cfg);
        if(error)return error;
        if(cfg.mode==MARKS)return NULL;
        job->count=TRAY_CODES;
    }
    for (size_t i=0;i<lines;i++){
        char *line=input;
        input=strchr(line,'\n');
        if(input)*input++=0;
        if(local_job_callerThread_x_bool_value_flag_tsv_x){
            error=internal_job_callerThread_borrowed_wcharT_functionPtrConst_parse_row_x(&line,(int)i-1,
                cfg.gw,i?&job->member_job_callerThread_owned_wcharT_arrayPtr_caption_positions_x[i-1]:NULL);
            if(error)return error;
            if(!i && !cfg.gw)continue;
        }
        line+=strspn(line," \t\r");
        len=strlen(line);
        while(len && strchr(" \t\r",line[len-1])) line[--len]=0;
        const char *type;
        size_t k;
        if(cfg.mode==PLATE){
            k=local_job_callerThread_x_bool_value_flag_tsv_x?GATEWAY+i:SENSOR+i-cfg.gw;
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
