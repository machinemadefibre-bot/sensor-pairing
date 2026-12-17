#include <assert.h>
#include <limits.h>
#include "../engine/binding.h"
void verify(int pass,int physical,int plan,int slot,int expected,int present,int valid,int type,int parameter_check_callerThread_owned_int_value_position_same_x) {
    unsigned bit=corner_flag(physical);
    assert(bit==(physical==0?1u:physical==1?2u:physical==2?4u:physical==3?8u:0u));
    assert((bit&~15u)==0 && (!bit || (bit&(bit-1u))==0));
    assert((bit!=0)==(physical>=0 && physical<4));
    int i=logical_slot(pass,physical);
    if(pass==0 && physical>=0 && physical<=12) assert(i==physical);
    else if(pass==1 && physical>=1 && physical<=6) {
        assert(i>12 && i<=18);
        assert((i-1)%3==(physical-1)%3);
        assert((i-1)/3==(physical-1)/3+4);
    } else assert(i==-1);
    int e=target_type(slot,plan);
    if(!slot) assert(e==5);
    else if(slot<1 || slot>18 || plan<1 || plan>4) assert(e==OFF);
    else assert(e==plan);
    if(valid_region(plan,slot)){
        assert(plan>=2 && slot>=2 && plan<=4096 && slot<=4096);
        assert(plan-1<MAX_SAMPLING_SIDE && slot-1<MAX_SAMPLING_SIDE);
    }
    if(valid_stripe((unsigned)type,(unsigned)present,(unsigned)valid)){
        assert((unsigned)present+(unsigned)valid<=(unsigned)type);
        assert((unsigned)valid<=LINE_BATCH);
    }
    if(valid_photo((unsigned)plan,(unsigned)slot)) {
        assert((unsigned)plan>0 && (unsigned)slot>0);
        assert((unsigned)plan*4*LINE_BATCH<=UINT_MAX);
        assert((unsigned)plan<=UINT_MAX/(4*LINE_BATCH));
    }
    int ambiguous=distinct_observation(present,valid,type,parameter_check_callerThread_owned_int_value_position_same_x);
    assert(!ambiguous==(!present || (!valid && type && parameter_check_callerThread_owned_int_value_position_same_x)));
    if(present && valid)assert(ambiguous);
    int s=decision(slot,expected,present,valid,type);
    assert((s==ACCEPT)==(expected>=0 && present && valid && type && type==expected));
    assert((s==OPTIONAL)==(slot==0 && expected>=0 && !present));
    assert((s==OFF)==(expected<0));
    assert((s==MISMATCH)==(expected>=0 && present && valid && type && type!=expected));
    assert((s==UNVERIFIED)==(expected>=0 && present && valid && !type));
}
