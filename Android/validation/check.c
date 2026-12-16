#include "../engine/binding.h"
#include <stdint.h>
#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
uint8_t *photo(unsigned,unsigned);
void release_photo(void);
int push_rows(unsigned), focus(void),locate(void),multiple(void);
int locate_step(unsigned),single_step(unsigned);
const char *read_slot(int,double,double,double,double),*single(void);
void mark_multiple(int),begin_pair(void),assign(int,int,int),prior(int),swap_slots(int,int),clear_conflicts(void);
int complete(void),input_size(void),set_target(int,int),expected(int),actual(int),conflict(int),status(int),warn_value(int),alarm_value(int);
char *input(void);
int set_marker(int,double,double),corner_issue(void);
unsigned corner_mask(void);
const char *identity(int),*original(int);

static void code(int i,const char *raw,int t) {
    assert(strlen(raw)<(unsigned)input_size());
    strcpy(input(),raw);assign(i,t,-1);
}
static void plans(void) {
    assert(!corner_flag(-1)&&!corner_flag(4)&&corner_flag(3)==8);
    for(int mask=0;mask<16;mask++)
        assert(!distinct_observation(mask&1,mask&2,mask&4,mask&8)==(!(mask&1)||mask==13));
    assert(logical_slot(-1,1)<0 && logical_slot(0,13)<0);
    for(int p=0;p<2;p++)for(int i=0;i<=12;i++)
        assert(logical_slot(p,i)==(p?(i&&i<=6?i+12:-1):i));
    for(int i=-1;i<=19;i++)for(int t=-1;t<=5;t++)
        assert(target_type(i,t)==(!i?5:i>0&&i<=18&&t>0&&t<5?t:-1));
    assert(valid_region(2,4096)&&valid_region(4096,2));
    assert(!valid_region(1,4096)&&!valid_region(4096,1)&&!valid_region(4097,2)&&!valid_region(2,4097));
    assert(!valid_stripe(1,2,0));
    assert(!*identity(-1)&&!*original(19));
    assert(!actual(19)&&!conflict(-1)&&status(19)==OFF&&expected(19)==OFF);
    begin_pair();
    assert(!complete());
    for(int i=1;i<=6;i++)assert(set_target(i,1));
    for(int i=1;i<=6;i++)assert(warn_value(i)+15==alarm_value(i));
    assert(set_target(7,2)&&warn_value(7)==65&&set_target(7,0));
    assert(!set_marker(4,0,0)&&!set_marker(0,0,0));
    strcpy(input(),"GW");
    assert(!set_marker(0,NAN,0)&&!set_marker(0,0,NAN));
    strcpy(input(),"Vendor_007");assign(1,0,1);assert(status(1)==ACCEPT);
    assign(1,0,6);assert(status(1)==FORMAT);
    assign(1,0,0);assert(status(1)==UNVERIFIED);
    assign(-1,1,-1);swap_slots(0,19);swap_slots(-1,2);
    assert(!set_target(0,1)&&!set_target(19,2)&&!set_target(1,-1)&&!set_target(1,5));
    assert(set_target(1,4)&&status(0)==OPTIONAL);
    assert(decision(3,-1,1,1,1,1)==OFF);
    code(1,"0123456789aBCDeF",0);assert(status(1)==UNVERIFIED);
    code(1,"0123456789abcdef",4);assert(status(1)==ACCEPT);
    code(2,"{\"id\":\"A5678900\",\"type\":\"S1\",\"v\":1}",0);assert(status(2)==ACCEPT);
    code(3,"https://a/?foo&sn=b2345678&device_type=S1#part",0);assert(status(3)==ACCEPT);
    code(4,"YT|S2|a5678900|ab",0);assert(status(4)==DUPLICATE);
    code(4,"YT|S2|a5678901|ab",0);assert(status(4)==MISMATCH);
    swap_slots(2,4);assert(!strcmp(identity(4),"A5678900"));
    strcpy(input(),"a5678900");prior(42);assert(conflict(4)==-42);
    input()[0]=0;prior(4);clear_conflicts();assert(status(4)==ACCEPT);
    code(0,"YT|GW|20260088|3A",0);assert(status(0)==ACCEPT);
    code(0,"",0);assert(status(0)==OPTIONAL);
    mark_multiple(0);assert(status(0)==MULTIPLE && !complete());mark_multiple(22);
    code(0,"",0);assert(status(0)==OPTIONAL);
    code(1,"https://a?id=ABCDEFG%48&type=S4",0); assert(!strcmp(identity(1),"ABCDEFGH"));
    code(1,"{ \"id\": 12345 , \"type\": \"S4\" }",0);assert(!strcmp(identity(1),"12345"));
    code(2,"YT|S1|AB720",0);assert(!strcmp(original(2),"YT|S1|AB720"));
    code(5,"{\"device_id\":\"2\",\"device_type\":\"S1\"}",0);
    code(6,"https://e?type=s1&id=555",0);
    assert(complete()==6);
    const char *bad[]={"{\"id\":false}","{\"id\":null}","{\"id\":01}","{\"id\":\"x\" \"type\":\"S1\"}",
        "{\"id\":\"A\\u00aF\"}","{\"id\":\"A\\u0g\"}","{\"id\":\"A\\q\"}",
        "http://e?id=hello%00","http://e?id=X%AZ","http://e?id=X%0Z","http://e?id=0+1","http://e?sn=X%7CY","1","|S1|X","YT|S1","YT||X","YT|S1||7F","YT|S1|X|","YT|S1|X|1|2",
        "MOLD|12P_V1|TL","YT|SA|A","1234X6789","YT|S1|X B","YT|S1|A\nB","YT|S1|A\\B",
        "{","{\"id\":\"X\"","{\"id\":\"X\",\"id\":\"Y\"}","{\"id\":[]}", 
        "https://abc","https://a?sn=&type=GW","https://a?type=","https://a?type=S1&type=GW","http://a?type=T&id=1"};
    for(unsigned j=0;j<sizeof bad/sizeof *bad;j++) {
        code(1,bad[j],0);assert(status(1)==FORMAT);
    }
}
static const char *region(int i){
    return read_slot(i,i?44+86*((i-1)%3):130,i?83+65*((i-1)/3):29,i?66:70,i?45:23);
}
static void markers(void){
    const char *names[]={"TL","TR","BR","BL"};
    for(int i=0;i<4;i++){
        sprintf(input(),"MOLD|12P_V1|%s",names[i]);
        assert(set_marker(i,i==0||i==3?21:239,i<2?21:319));
    }
}
int main(int argc,char **argv) {
    plans();markers();
    assert(!photo(0,100)&&!photo(100,0)&&!photo(0xffffffff,3)&&!photo(99999999,1));
    assert(!single()&&!region(1)&&locate()<0&&!focus()&&!push_rows(0));
    assert(photo(1,1)&&!push_rows(129)&&!push_rows(2)&&!focus()&&!single()&&locate()<0);
    assert(push_rows(1)&&!focus()&&!single()&&locate()<0);
    assert(single_step(3)<0 && locate_step(14)<0);
    release_photo();
    for(int f=1;f<argc;f++) {
        FILE *fp=fopen(argv[f],"rb");assert(fp);
        unsigned w,h;assert(fread(&w,4,1,fp)&&fread(&h,4,1,fp));
        uint8_t *p=photo(w,h);assert(p);
        for(unsigned y=0;y<h;y+=128){
            unsigned n=h-y>128?128:h-y;
            assert(fread(p,1,n*w,fp)==w*n);
            for(unsigned i=n*w;i--;){p[4*i+2]=p[4*i+1]=p[4*i]=p[i];}
            assert(push_rows(n));
        }
        fclose(fp);
        int sharp=focus();
        if(strstr(argv[f],"tagonly.gray")) assert(!*single());
        else if(strstr(argv[f],"two.gray")||strstr(argv[f],"low-one.gray")||strstr(argv[f],"normal-one.gray")) assert(!*single()&&multiple());
        else if(strstr(argv[f],"one.gray")) assert(*single()&&!multiple());
        else if(strstr(argv[f],"url.gray")){
            begin_pair();assert(set_target(1,1));code(1,single(),0);
            assert(!multiple()&&status(1)==ACCEPT&&!strcmp(identity(1),"ABCDEF2600123456789"));
        }
        else if(strstr(argv[f],"extra_corner.gray")||strstr(argv[f],"bad.gray")||strstr(argv[f],"blank.gray")||strstr(argv[f],"mirror.gray")||strstr(argv[f],"clipped.gray"))assert(locate()<0);
        else {
            assert(sharp>0&&locate()==1&&corner_mask()==15&&corner_issue()==-1);
            begin_pair();
            for(int i=1;i<=12;i++)assert(set_target(i,i<=6?1:i<=9?2:3));
            assert(!region(-1)&&!region(13));
            assert(!read_slot(1,44,83,0,45)&&!read_slot(1,44,83,66,0));
            assert(!read_slot(1,44,83,INFINITY,45)&&!read_slot(1,44,83,66,INFINITY));
            assert(!read_slot(1,44,83,1.79e308,45));
            for(int i=0;i<=12;i++) {
                code(i,region(i),0);
                if(multiple())mark_multiple(i);
            }
            /* Imported geometry can extend beyond a cropped photo or use a different
               mold version. Never borrow an edge pixel or silently accept the tag. */
            if(strstr(argv[f],"base.gray")) {
                assert(!read_slot(1,44,83,0.01,45));
                assert(!*read_slot(1,-20,-30,10,10));
                assert(!*read_slot(1,290,370,10,10));
                assert(!*read_slot(1,130,-30,10,10));
                assert(!*read_slot(1,130,370,10,10));
                strcpy(input(),"MOLD|12P_V2|TL");
                assert(set_marker(0,21,21)&&locate()==-2&&corner_issue()==-2);
                strcpy(input(),"MOLD|12P_V1|TL");
                assert(set_marker(0,239,21)&&locate()==-2&&corner_issue()==-3);
                markers();
            }
            if(strstr(argv[f],"double.gray")) assert(status(0)==MULTIPLE);
            if(strstr(argv[f],"outside.gray"))assert(status(1)==MISSING);
            if(strstr(argv[f],"two_scale.gray")||strstr(argv[f],"mixed.gray")||strstr(argv[f],"low.gray"))assert(status(1)==MULTIPLE);
            if(strstr(argv[f],"mixed.gray"))assert(status(2)==MULTIPLE);
            assert(complete()==(strstr(argv[f],"gap.gray")||strstr(argv[f],"double.gray")||
                strstr(argv[f],"outside.gray")||strstr(argv[f],"two_scale.gray")||strstr(argv[f],"mixed.gray")||strstr(argv[f],"low.gray")?0:12));
        }
        release_photo();
    }
    return 0;
}

