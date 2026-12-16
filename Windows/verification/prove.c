/* Evaluate actual QR indexing, type selection and plate row bounds. */
#include "job.h"
#include <assert.h>
static void verify_preview(unsigned mode,unsigned count,unsigned position);
void verify(unsigned n,unsigned x,unsigned y,unsigned pattern,unsigned row,unsigned gw,
            unsigned mode,unsigned count,unsigned position) {
    verify_preview(mode,count,position);
    __CPROVER_assume(n>=21 && n<=177 && x<n && y<n);
    unsigned char q[CODE_LIMIT];
    q[0]=(unsigned char)n;
    unsigned bit=n*y+x;
    unsigned v=cell(q,(int)x,(int)y);
    assert(1+bit/8<CODE_LIMIT);
    assert(v==((q[1+bit/8]&(1u<<(bit%8)))!=0));
    __CPROVER_assume(pattern<LAYOUTS && gw<=1);
    __CPROVER_assume(!second_pass((int)pattern)||!gw);
    unsigned available=pattern==T3||pattern==T3BUS||pattern==T15_SECOND ? 3 :
        pattern==T6||pattern==T18_SECOND ? 6 : pattern==T9 ? 9 : 12;
    __CPROVER_assume(row<available+gw);
    unsigned k=5+row-gw;
    assert(4<=k && k<17);
    LabelSize label=label_size(false),mark=label_size(true);
    assert(label.ink==10 && label.margin==2 && cut_size(label)==14);
    assert(mark.ink==18 && mark.margin==4 && cut_size(mark)==26);
    Center c=plate_center((int)k,gw!=0);
    assert(c.x>=28 && c.x<=154 && c.y>=21 && c.y<=125);
    assert(c.x+34<210 && c.y+16<169-16);
    assert(cut_size(label)/2+3<11 && 13+2<26-cut_size(label)/2-3);
    Center corner=corner_center((int)(row%4),gw!=0);
    assert(corner.x>16 && corner.x<210-16 && corner.y>=16 && corner.y+16<279);
    if(row<gw)assert(c.x==91 && c.y==21);
    else {
        assert(c.x==28+63*(int)((row-gw)%3));
        assert(c.y==21+26*(int)(gw+(row-gw)/3));
    }
    if (k==4){assert(row==0 && gw==1);return;}
    int index=(int)k-5;
    const char *s=type_at((int)pattern,index);
    if(pattern==TCUSTOM){assert(!s);return;}
    assert(s && s[0]=='S' && s[2]==0);
    char type=s[1];
    assert(type==(pattern==T3||second_pass((int)pattern)?'2':pattern==T3BUS?'3':
                  pattern==T12A?'1':index/3==3?'3':index/3==2?'2':'1'));
}

/* A nonempty page is selected only after checking its index against pages(). */
static void verify_preview(unsigned mode,unsigned count,unsigned position){
    __CPROVER_assume(mode<=MARKS && count>0 && count<=PER_PAGE && position<count);
    Preview p=preview_area((int)mode,(int)count);
    int w=p.width*p.scale,h=p.height*p.scale;
    assert(p.scale>=6 && w>0 && h>0 && w<=1560 && h<=2040);
    assert(w*h*4<=12729600);
    if(mode==PLATE){
        assert(w==1560 && h==2040);
    }else if(mode==MARKS){
        assert(p.width==210 && p.height==297);
    }else{
        unsigned cx=20+38*(position%5),cy=20+39*(position/5);
        assert(cx+20<=(unsigned)p.width && cy+20<=(unsigned)p.height);
        assert(p.width<=192 && p.height<=274);
    }
}
