#include "draw.h"
#include <stdlib.h>
#include <string.h>
extern unsigned char *encode(unsigned,unsigned);
extern unsigned char *input(void);
bool qr_make(unsigned char *dst, const char *text, bool quality,bool parameter_qr_callerThread_x_bool_value_flag_marker_x){
    size_t n=strlen(text); if(n>CODE_LIMIT)return false;
    memcpy(input(),text,n);const unsigned char *result=encode((unsigned)n,quality+2u*parameter_qr_callerThread_x_bool_value_flag_marker_x);
    if(result) memcpy(dst,result,CODE_LIMIT);
    return result!=NULL;
}
