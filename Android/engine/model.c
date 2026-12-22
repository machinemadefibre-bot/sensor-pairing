#include "binding.h"
#include "quirc.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#define JSMN_STRICT
#include "jsmn.h"

#define CAP (QUIRC_MAX_PAYLOAD+1)
typedef struct {
    char raw[CAP], id[CAP];
    int type, confirmed, valid, many;
} Device;
static Device devices[19];
static int target[19];
static char incoming[CAP], tmp[CAP];
static const char *kinds[]={"","S1","S2","S3","S4","GW"};
static int inside(int i) {return (unsigned)i<19;}
char *input(void) {return incoming;}
int input_size(void) {return CAP;}

static int same(const char *a,const char *b) {
    while (*a && toupper((unsigned char)*a)==toupper((unsigned char)*b)) {a++;b++;}
    return *a==*b;
}
static int kind(const char *s) {
    for (int i=0;i<6;i++) if (same(s,kinds[i])) return i;
    return -1;
}
static int set_field(Device *p,const char *key,const char *val) {
    if (same(key,"type") || same(key,"device_type")) {
        if (p->type || !*val) return 0;
        p->type=kind(val);
    } else if (same(key,"id") || same(key,"sn") || same(key,"device_id")) {
        if (*p->id || !*val) return 0;
        strcpy(p->id,val);
    }
    return 1;
}
static int literal(const char *s, int a, int b, int sep) {
    while(a<b && isspace((unsigned char)s[a])) a++;
    if(sep && (a==b || s[a++]!=sep)) return 0;
    while(a<b && isspace((unsigned char)s[a])) a++;
    return a==b;
}
static int fields_json(Device *p,char *s) {
    jsmn_parser parser;
    jsmn_init(&parser);
    int n=jsmn_parse(&parser,s,strlen(s),NULL,0);
    if (n<3 || n%2!=1) return 0;
    jsmntok_t *t=calloc(n,sizeof(*t));
    if (!t) return 0;
    jsmn_init(&parser);
    int ok=jsmn_parse(&parser,s,strlen(s),t,n)==n && t[0].end==(int)strlen(s);
    int pos=1;
    for (int j=1;j<n && ok;j+=2) {
        jsmntok_t k=t[j],v=t[j+1];
        int quoted=v.type==JSMN_STRING;
        ok=k.type==JSMN_STRING && (quoted || v.type==JSMN_PRIMITIVE) &&
           literal(s,pos,k.start-1,j==1?0:',') && literal(s,k.end+1,v.start-quoted,':');
        if(!ok) break;
        pos=v.end+quoted;
        if(!quoted){
            for(int i=v.start;i<v.end;i++) if(!isdigit((unsigned char)s[i])) ok=0;
            if(v.end-v.start>1 && s[v.start]=='0') ok=0;
        }
        if(ok) {
            char tail=s[v.end];
            s[k.end]=s[v.end]=0;
            ok=set_field(p,s+k.start,s+v.start);
            s[v.end]=tail;
        }
    }
    if(ok) ok=literal(s,pos,t[0].end-1,0);
    free(t);
    return ok;
}
static int unescape(char *s) {
    char *out=s;
    while (*s) {
        if(*s=='%'){
            if(!isxdigit((unsigned char)s[1]) || !isxdigit((unsigned char)s[2])) return 0;
            char hex[3]={s[1],s[2],0};
            *out=(char)strtol(hex,NULL,16);
            if(!*out) return 0;
            s+=3;
        } else {
            *out=(*s=='+')?' ':*s;
            s++;
        }
        out++;
    }
    *out=0;
    return 1;
}
static int fields_url(Device *p,char *s) {
    char *tail=strchr(s,'?');
    if (!tail) return 0;
    tail++;
    tail[strcspn(tail,"#")]=0;
    for (char *pair=strtok(tail,"&");pair;pair=strtok(NULL,"&")) {
        char *eq=strchr(pair,'=');
        if (eq) {
            *eq++=0;
            if (!unescape(pair) || !unescape(eq) || !set_field(p,pair,eq)) return 0;
        }
    }
    return 1;
}
static int parse(Device *p,int parsed_type) {
    char *s=strcpy(tmp,p->raw);
    if (parsed_type>=0) {
        if (parsed_type>5) return 0;
        p->type=parsed_type;
        strcpy(p->id,s);
    } else if (*s=='{') {
        if (!fields_json(p,s)) return 0;
    } else if (!strncmp(s,"https://",8) || !strncmp(s,"http://",7)) {
        if (!fields_url(p,s)) return 0;
    } else if (strchr(s,'|')) {
        char *type=strchr(s,'|');
        *type++=0;
        if (!*s || same(s,"MOLD")) return 0;
        char *id=strchr(type,'|');
        if (!id) return 0;
        *id++=0;
        char *end=strchr(id,'|');
        if (end) {
            *end++=0;
            if (!*end || strchr(end,'|')) return 0;
        }
        p->type=kind(type);
        if (p->type<=0) return 0;
        strcpy(p->id,id);
    } else {
        if (strlen(s)<8 || strspn(s,"0123456789abcdefABCDEF")!=strlen(s)) return 0;
        strcpy(p->id,s);
    }
    if (!*p->id || p->type<0) return 0;
    for (const unsigned char *a=(unsigned char*)p->id;*a;a++)
        if (iscntrl(*a) || isspace(*a) || *a=='|' || *a=='\\') return 0;
    return 1;
}
// Both strings are NUL terminated. Reset the visible state without writing
// two maximum-size QR buffers for each enabled or unused slot.
static void internal_pairing_callerThread_x_void_function_result_clearDevice_x(Device *parameter_pairing_callerThread_borrowed_device_ptr_output_device_x) {
    parameter_pairing_callerThread_borrowed_device_ptr_output_device_x->raw[0]=0;
    parameter_pairing_callerThread_borrowed_device_ptr_output_device_x->id[0]=0;
    parameter_pairing_callerThread_borrowed_device_ptr_output_device_x->type=0;
    parameter_pairing_callerThread_borrowed_device_ptr_output_device_x->confirmed=0;
    parameter_pairing_callerThread_borrowed_device_ptr_output_device_x->valid=0;
    parameter_pairing_callerThread_borrowed_device_ptr_output_device_x->many=0;
}
void begin_pair(void) {
    for (int i=0;i<19;i++) {
        internal_pairing_callerThread_x_void_function_result_clearDevice_x(devices+i);
        target[i]=target_type(i,0);
    }
}
int set_target(int i,int type) {
    if (i<1 || i>18 || type<0 || type>4) return 0;
    target[i]=target_type(i,type);
    return 1;
}
int expected(int i) {return inside(i)?target[i]:-1;}
void assign(int i,int explicit_type,int parsed_type) {
    if (!inside(i)) return;
    Device *p=devices+i;
    internal_pairing_callerThread_x_void_function_result_clearDevice_x(p);
    strcpy(p->raw,incoming);
    p->valid=parse(p,parsed_type);
    if (!p->valid) {p->id[0]=0;p->type=0;}
    else if (!p->type && explicit_type>0 && explicit_type<=5) p->confirmed=explicit_type;
}
void swap_slots(int a,int b) {
    if (inside(a) && inside(b)) {
        Device temp=devices[a]; devices[a]=devices[b]; devices[b]=temp;
    }
}
const char *identity(int i) {return inside(i)?devices[i].id:"";}
const char *original(int i) {return inside(i)?devices[i].raw:"";}
int actual(int i) {
    if (!inside(i)) return 0;
    Device *p=devices+i;
    return p->type?p->type:p->confirmed;
}
void mark_multiple(int i) {if(inside(i)) devices[i].many=1;}
int status(int i) {
    if (!inside(i)) return OFF;
    Device *p=devices+i;
    if (p->many) return MULTIPLE;
    return decision(i,target[i],*p->raw,p->valid,actual(i));
}
int complete(void) {
    int n=0;
    for (int i=0;i<19;i++) {
        int s=status(i);
        if (s>OPTIONAL) return 0;
        if (i && s==ACCEPT) n++;
    }
    return n;
}
int warn_value(int i) {return expected(i)==2?65:70;}
int alarm_value(int i) {return warn_value(i)+15;}

