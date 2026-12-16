"""Extract the marker, slot and single-image schedules, abstracting pixel work."""
import subprocess as sp, tempfile, sys
from pathlib import Path

home=Path(__file__).resolve().parents[1]
out=Path(sys.argv[1]) if len(sys.argv)>1 else home/'out'/'scan-proof'
out.mkdir(exist_ok=True,parents=True)
src=(home/'engine/vision.c').read_text(encoding='utf8')
def part(a,b,text=src):
    start=text.index(a)
    return text[start:text.index(b,start)]
facade=r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
@FILTERS@;
enum { MAX_SAMPLING_SIDE=4096 };
static unsigned nd(void){unsigned n;__CPROVER_havoc_object(&n);return n;}
static int fatal,calibrated,issue,steps,side,tile,passes,sharps,ambiguity,expected,frames;
static int geometry,closeup,last_scale;
static unsigned width,height=400,loaded=400,count;
static uint8_t data,*gray=&data,*work=&data;
static struct Q {int finder_span;} dataQ,*qr=&dataQ;
static int calibrate(void){return geometry;}
static uint8_t *quirc_begin(struct Q *q,void *a,void *b){return &data;}
static void extract(uint8_t *buf,int x,int y,double k){frames++;}
static void denoise(uint8_t *buf){}
static void scan_markers(uint8_t *buf,enum filter kind,int x,int y,double k) {
    static const int sides[]={4096,4096,4096,4096,1750,2160,2160,1920,960,1280,1536,1536,2560,2560,1800,1800,1800,1800};
    static const int filters[]={ORIGINAL,ORIGINAL,ORIGINAL,ORIGINAL,ORIGINAL,LOCAL,UNBIASED,
        ORIGINAL,ORIGINAL,ORIGINAL,LOCAL,UNBIASED,FILTERED,LOW_CONTRAST,FILTERED,FILTERED,FILTERED,FILTERED};
    int i=18-expected+steps;
    assert(!fatal && i>=0 && i<18);
    assert(side==sides[i] && kind==filters[i]);
    assert(tile==(i<4?i:i<14?-1:i-14));
    count|=nd()&15;
    if(nd()==1)fatal=-2;
    steps++;
}
static void find(enum filter attempt,int maxside,int split) {
    side=maxside;tile=split;
    unsigned ox=0,oy=0;double k=1;
    uint8_t *buf=nd()?&data:NULL;
@FIND@
}
@LOCATE@
static void read_area(uint8_t *buf,enum filter kind,double scale,int w,int h){
    static const int filters[]={ORIGINAL,UNBIASED,ORIGINAL,LOCAL,ORIGINAL,LOCAL,ORIGINAL,ORIGINAL};
    assert(!ambiguity);
    if(closeup){
        int local=2*last_scale+1;
        assert(passes<local+2);
        assert(kind==(passes==local?LOCAL:passes<local && !(passes%2)?ORIGINAL:UNBIASED));
    } else assert(passes<8 && kind==filters[passes]);
    unsigned result=nd();
    if(result==2)ambiguity=1;
    passes++;
}
static void local_filter(uint8_t *buf,int radius,enum filter kind){
    assert(!ambiguity && passes==6+sharps && radius==(sharps?7:5) && kind==SHARPEN);
    sharps++;
}
static void slot(void){
@SLOT1@
        assert(a<3 && passes==2*a);
        assert(pitches[a]==(a==0?8.:a==1?16.:12.));
        double density=pitches[a];
        int half_w=1,half_h=1;uint8_t *dest=&data;
@SLOT2@
}
static unsigned full_scale;
static int failed;
static char payload[1];
static void start_area(void){ambiguity=0;}
static int prepare(int w,int h,int mode){failed=nd()==0;return !failed;}
@SINGLE@
static void single_schedule(unsigned full) {
    full_scale=full;
    closeup=1;passes=ambiguity=0;
    last_scale=full<3?full:2;
    const char *p=single();
    assert(p==(failed?NULL:payload));
    if(p&&!ambiguity)assert(passes==2*last_scale+3);
}
void verify(_Bool large,_Bool ok,_Bool ready,unsigned full) {
    __CPROVER_assume(full<=3);
    width=large?3000:300;
    expected=large?18:14;
    geometry=ok;
    if(!ready)loaded=0;
    int rc=locate();
    if(!ready){assert(rc==-3);assert(!steps);assert(single()==NULL);return;}
    assert(qr->finder_span==0);
    if(!fatal)assert(steps==expected && frames==expected-3);
    if(fatal)assert(rc==fatal);
    if(!fatal && count<15)assert(rc==-1);
    assert((rc==1)==(!fatal && count==15 && geometry));
    slot();
    if(!ambiguity)assert(passes==8 && sharps==2);
    single_schedule(full);
}
'''
pieces=dict(FILTERS=part('enum filter {',';',(home/'engine/pixels.h').read_text()),
    FIND=part('    if (!buf) {fatal=-3;return;}','\n}\nstatic inline Point minus'),
    LOCATE=part('int locate_step(','static char payload'),
    SINGLE=part('int single_step(','int multiple(void)').replace('fmax(1,fmax(width,height)/sides[a])','(a==full_scale?1:2)'),
    SLOT1=part('const double pitches[]=',';')+';\n'+part('    for (size_t a=0;a<sizeof pitches','        double density=fmin'),
    SLOT2=part('        read_area(dest,','    if (!slot && !*payload').replace('lround(density*j/5)','(density*j/5+0.5)'))
for key,value in pieces.items():facade=facade.replace('@'+key+'@',value)
(out/'scan.c').write_text(facade,encoding='utf8')
with tempfile.TemporaryDirectory() as tmp:
    w=Path(tmp)
    (w/'scan.c').write_text(facade,encoding='utf8')
    vc=r'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat'
    for name,opts in [('proof','--unwinding-assertions --bounds-check --pointer-check --signed-overflow-check --unsigned-overflow-check --undefined-shift-check --trace'),('reach','--cover location')]:
        cmd='cbmc --32 scan.c --function verify --unwind 19 --drop-unused-functions '+opts
        (w/'verify.cmd').write_text('@echo off\ncall "'+vc+'" >nul\n'+cmd+'\n',encoding='ascii')
        p=sp.run(['cmd.exe','/d','/c','verify.cmd'],cwd=w,stdout=sp.PIPE,stderr=sp.STDOUT)
        (out/('scan-'+name+'.txt')).write_bytes(p.stdout)
        print(p.stdout.decode('utf8','replace')[-350:])
        p.check_returncode()

