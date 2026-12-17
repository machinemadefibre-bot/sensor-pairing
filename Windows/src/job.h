#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "qrcodegen.h"

enum { PLATE, DEVICE, MARKS };
enum { T3, T3BUS, T6, T9, T12A, T12B, T15_SECOND, T18_SECOND, TCUSTOM, LAYOUTS };
enum { CODE_LIMIT = qrcodegen_BUFFER_LEN_MAX };
enum { SHEET_COLS=5, SHEET_ROWS=7, PER_PAGE=SHEET_COLS*SHEET_ROWS };
enum { CORNERS=4, GATEWAY=CORNERS, SENSOR=GATEWAY+1, PHASES=3, ROWS=4, TRAY_CODES=SENSOR+PHASES*ROWS };
typedef struct {int x,y;} Center;
typedef struct {int ink,margin;} LabelSize;
static inline LabelSize label_size(bool anchor){
    return anchor?(LabelSize){18,4}:(LabelSize){10,2};
}
static inline double internal_label_callerThread_x_double_function_size_caption_mm(const char *parameter_label_callerThread_borrowed_char_ptrConst_input_caption_x){
    double local_label_callerThread_x_double_value_length_width_em=0;
    for(;*parameter_label_callerThread_borrowed_char_ptrConst_input_caption_x;parameter_label_callerThread_borrowed_char_ptrConst_input_caption_x++){
        unsigned char c=(unsigned char)*parameter_label_callerThread_borrowed_char_ptrConst_input_caption_x;
        if(c<128)local_label_callerThread_x_double_value_length_width_em+=.72;
        else if(c>=192)local_label_callerThread_x_double_value_length_width_em+=1;
    }
    return local_label_callerThread_x_double_value_length_width_em<=10?2.05:local_label_callerThread_x_double_value_length_width_em>17?1.25:21/local_label_callerThread_x_double_value_length_width_em;
}
static inline int cut_size(LabelSize size){
    return size.ink+2*size.margin;
}
static inline Center plate_center(int index,bool gw){
    if(index==GATEWAY)return (Center){91,21};
    int i=index-SENSOR;
    return (Center){28+63*(i%PHASES),21+26*(gw+i/PHASES)};
}
static inline Center corner_center(int index,bool plate){
    int x=index==1 || index==2?180:30;
    return (Center){x,plate?(index<2?169:251):(index<2?29:239)};
}
typedef struct {int width,height,scale;} Preview;
static inline Preview preview_area(int mode,int count){
    int w=260,h=340;
    if(mode==MARKS){w=210;h=297;}
    if(mode==DEVICE){
        w=40+38*((count>SHEET_COLS?SHEET_COLS:count)-1);
        h=40+39*((count-1)/SHEET_COLS);
    }
    int sx=260*6/w,sy=340*6/h;
    return (Preview){w,h,sx<sy?sx:sy};
}
typedef struct {
    char *text;
    unsigned char bits[CODE_LIMIT];
    size_t source;
} Code;

typedef struct {
    int mode, pattern, type;
    bool gw, quality;
    const char *member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x;
    const char *member_job_callerThread_borrowed_char_ptrConst_input_payload_x;
} Config;

typedef struct {
    Config cfg;
    Code *codes;
    char *member_job_callerThread_owned_char_ptr_caption_cabinet_x;
    size_t count;
    size_t errorLine;
    wchar_t *member_job_callerThread_owned_wcharT_arrayPtr_caption_positions_x[ROWS*PHASES];
} Job;
static inline size_t qr_count(const Job *job){
    if(job->cfg.mode!=PLATE)return job->count;
    size_t count=0;
    for(size_t i=0;i<job->count;i++)count+=job->codes[i].text!=NULL;
    return count;
}
static inline size_t sticker_count(const Job *job){
    size_t q=qr_count(job);
    if(!q || job->cfg.mode==DEVICE)return q;
    size_t tags=job->cfg.mode==MARKS?TRAY_CODES-CORNERS:q-CORNERS;
    return q+tags+PHASES+ROWS;
}
extern const char *const anchors[4];
extern const char *const types[];
extern const int slots[LAYOUTS];
static inline bool second_pass(int pattern){
    return pattern==T15_SECOND || pattern==T18_SECOND;
}
int start_engine(void);
void end_engine(void);
bool qr_make(unsigned char *dst, const char *text, bool quality,bool parameter_qr_callerThread_x_bool_value_flag_marker_x);
void release_job(Job *job);
const wchar_t *make_job(Job *job, Config cfg, char *input);
static inline int cell(const unsigned char *qr, int x,int y){
    unsigned bit = (unsigned)(qr[0]*y+x);
    return (qr[1+(bit>>3)]>>(bit&7))&1;
}
static inline const char *type_at(int pattern,int index) {
    static const char *const row[LAYOUTS][4]={
        {"S2"}, {"S3"}, {"S1","S1"}, {"S1","S1","S2"},
        {"S1","S1","S1","S1"}, {"S1","S1","S2","S3"},
        {"S2"}, {"S2","S2"}, {NULL}
    };
    return row[pattern][index/3];
}
