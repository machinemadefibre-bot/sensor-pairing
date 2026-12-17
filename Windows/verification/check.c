#include "job.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>
unsigned char *encode(unsigned,unsigned);
void *__real_malloc(size_t);
void *__real_calloc(size_t,size_t);
static int fail_alloc;
extern char *(*__real___imp__strdup)(const char *);
static char *internal_check_callerThread_transferred_char_functionPtr_copy_duplicate_x(const char *parameter_check_callerThread_borrowed_char_ptrConst_input_source_x){
    if(fail_alloc==3){fail_alloc=0;return NULL;}
    return __real___imp__strdup(parameter_check_callerThread_borrowed_char_ptrConst_input_source_x);
}
char *(*__wrap___imp__strdup)(const char *)=internal_check_callerThread_transferred_char_functionPtr_copy_duplicate_x;
void *__wrap_malloc(size_t n){
    if(fail_alloc==1){fail_alloc=0;return NULL;}
    return __real_malloc(n);
}
void *__wrap_calloc(size_t count,size_t n){
    if(fail_alloc==2){fail_alloc=0;return NULL;}
    return __real_calloc(count,n);
}
int main(void){
    Job j;
    char shortrows[]="\xef\xbb\xbf" "123\r\n\n999\n-\n  \t001\t\r\n";
    assert(!make_job(&j,(Config){PLATE,T6,0,false,true},shortrows));
    assert(!strcmp(j.codes[5].text,"YT|S1|123") && !j.codes[6].text);
    assert(!strcmp(j.codes[7].text,"YT|S1|999") && !j.codes[8].text);
    assert(!strcmp(j.codes[9].text,"YT|S1|001") && !j.codes[10].text);
    release_job(&j);
    char thirteen[]="20260088\n01\n02\n03\n04\n05\n06\n07\n08\n09\n10\n11\n12\r\n";
    assert(!make_job(&j,(Config){PLATE,T12B,0,true,false},thirteen));
    assert(!strcmp(j.codes[4].text,"YT|GW|20260088"));
    assert(!strcmp(j.codes[11].text,"YT|S2|07"));
    assert(!strcmp(j.codes[16].text,"YT|S3|12"));
    release_job(&j);
    char one[]="01";
    assert(!make_job(&j,(Config){.mode=PLATE,.pattern=T3},one));
    assert(!strcmp(j.codes[5].text,"YT|S2|01"));release_job(&j);
    assert(!make_job(&j,(Config){.mode=PLATE,.pattern=T12A},one));
    assert(!strcmp(j.codes[5].text,"YT|S1|01"));release_job(&j);
    char all[]="YT|GW|20260088|3A\n-\n \t\nYT|S1|260A1B2C0001|7F\n13";
    assert(!make_job(&j,(Config){DEVICE,T3,2,false,false},all));
    assert(j.count==3 && !strcmp(j.codes[1].text,"YT|S1|260A1B2C0001|7F"));
    assert(!strcmp(j.codes[2].text,"YT|S3|13"));release_job(&j);
    char marks[]="";
    assert(!make_job(&j,(Config){.mode=MARKS},marks));assert(j.count==4);release_job(&j);
    for(int i=1;i<=2;i++){
        fail_alloc=i;
        assert(make_job(&j,(Config){.mode=MARKS},marks));
        assert(!fail_alloc);release_job(&j);
    }
    char too_many[]="A\nB\nC\nD";
    assert(make_job(&j,(Config){.mode=PLATE,.pattern=T3},too_many));release_job(&j);
    assert(make_job(&j,(Config){.mode=DEVICE},marks));release_job(&j);
    assert(!make_job(&j,(Config){.mode=PLATE},marks));release_job(&j);
    char skip[]="-";assert(make_job(&j,(Config){.mode=DEVICE},skip));release_job(&j);
    char capacity[CODE_LIMIT+2];memset(capacity,'A',sizeof capacity-1);capacity[sizeof capacity-1]=0;
    assert(make_job(&j,(Config){.mode=DEVICE},capacity));release_job(&j);
    assert(make_job(&j,(Config){.mode=MARKS,.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x=capacity},marks));
    release_job(&j);
    assert(!make_job(&j,(Config){.mode=MARKS,.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x="A:01"},marks));
    assert(!strcmp(j.codes[2].text,"V1:BR:A:01"));
    release_job(&j);
    assert(!make_job(&j,(Config){.mode=MARKS,.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x=""},marks));
    assert(!strcmp(j.codes[2].text,anchors[2]));
    release_job(&j);
    assert(!make_job(&j,(Config){.mode=MARKS,.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x="柜:1",.member_job_callerThread_borrowed_char_ptrConst_input_payload_x=":A:B"},marks));
    assert(!strcmp(j.codes[1].text,"V2:TR:5:柜:1:A:B") && j.codes[1].bits[0]==29);
    release_job(&j);
    assert(make_job(&j,(Config){.mode=MARKS,.member_job_callerThread_borrowed_char_ptrConst_input_payload_x="X"},marks));
    release_job(&j);
    fail_alloc=3;
    assert(make_job(&j,(Config){.mode=MARKS,.member_job_callerThread_borrowed_char_ptrConst_input_cabinet_x="A",.member_job_callerThread_borrowed_char_ptrConst_input_payload_x=""},marks));
    assert(!fail_alloc);
    release_job(&j);
    capacity[2400]=0;assert(make_job(&j,(Config){.mode=DEVICE},capacity));release_job(&j);
    assert(!encode(0,0) && !encode(CODE_LIMIT+1,1) && !encode(CODE_LIMIT,1));
    return 0;
}
