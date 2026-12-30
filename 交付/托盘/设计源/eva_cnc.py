"""Dual-face machining drawings, viewing each face with the handle downward."""
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.pagesizes import A3, landscape
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from build import ROOT,CAD,NAME,F,B,EDGE,GRIP,UP,DOWN,W,H,T,BD,BI,DEPTH,INSET,A,offset,dxf_layers,slots,write_step,write_stl,blank

OUT=ROOT/'05 EVA整块加工'
pdfmetrics.registerFont(TTFont('CN','msyh.ttc'))
INK='#16312C'
GREEN='#006C55'
ORANGE='#99510F'

def sheet(c,face,front):
    def txt(x,y,s,size=12,col=INK,center=False):
        c.setFillColor(col)
        c.setFont('CN',size)
        (c.drawCentredString if center else c.drawString)(x,y,str(s))
    def line(x,y,u,v,col=INK):
        c.setStrokeColor(col)
        c.setLineWidth(.85)
        c.line(x,y,u,v)
    def dim(x,y,u,v,val):
        line(x,y,u,v)
        for a,b in [(x,y),(u,v)]:line(a-3,b-3,a+3,b+3)
        if y==v:txt((x+u)/2,y+6,val,12,INK,True)
        else:txt(x-19,(y+v)/2-4,val,12,INK,True)
    h=face['pocket_depth_mm']
    d=face['pocket_inset_mm']
    w,l=face['slot_wh']
    r=face['slot_r']
    name='正面  ·  通用传感器' if front else '背面  ·  柔性标签'
    txt(48,773,name+'    '+face['mold_code'],24)
    txt(838,775,f'双面整块 EVA     {W} × {H} × {T} mm      {1 if front else 2} / 2',15)
    line(48,751,1144,751)
    x0=97
    y0=82
    k=605/H
    top=y0+H*k
    xr=x0+W*k
    def rect(p,fill,edge):
        x,y,a,b,rad=p
        c.setStrokeColor(edge)
        c.setFillColor(fill)
        c.setLineWidth(.8)
        c.roundRect(x0+(x-a/2)*k,top-(y+b/2)*k,a*k,b*k,rad*k,stroke=1,fill=1)
    rect(EDGE,'#EFEFEA',INK)
    rect(GRIP,'#FFFFFF',ORANGE)
    for p,slot in zip(slots(face),face['slots']):
        rect(p,'#D7E7DC',GREEN)
        rect(offset(p,-d),'#FCFDFA',GREEN)
        txt(x0+p[0]*k,top-p[1]*k-3,slot['code'],11 if front else 9,GREEN,True)
    dim(x0,top+15,xr,top+15,W)
    dim(x0-15,y0,x0-15,top,H)
    for x in (x0,xr):line(x,top-4,x,top+21)
    for y in (y0,top):line(x0-21,y,x0+4,y)
    txt((xr+x0)/2,46,'面向加工面，提手朝下。外轮廓 R20，孔口与平底同心。',12,INK,True)
    xx=688
    txt(xx,699,'加工基准与位置',18,GREEN)
    txt(xx,667,'本面左上角为原点，向右 X、向下 Y，单位 mm。')
    txt(xx,639,'列 X     '+'    '.join(map(str,face['col_x'])))
    txt(xx,613,'行 Y     '+'    '.join(map(str,face['row_y'])))
    txt(xx,587,'提手中心 (230,493)，净孔 74 × 23，R11，双面孔沿 R2。')
    txt(xx,561,'两面共用外框及提手，沿竖向中轴左右翻面后重新找正。')
    line(xx,540,1144,540)
    txt(xx,505,f'盲槽  × {len(face["slots"])}    /    深 {h}',18,GREEN)
    txt(xx,475,f'槽口    {w} × {l}     R{r:g}         平底    {w-2*d} × {l-2*d}     R{r-d:g}')
    txt(xx,447,'内壁整圈四分之一椭圆，与平底相切。' if front else '整周直线坡，四个圆角同心渐变。坡角约 7.595°（相对平面）。')
    txt(xx,418,'正面槽底 Z = 10，背面槽底 Z = 1，重叠区域净厚 9。')
    line(xx,395,1144,395)
    txt(xx,359,'槽边局部放大',18,GREEN)
    a,b,y,z=815,905,271,161 if front else 233
    if not front:b=1090
    line(xx,y,a,y)
    if front:
        c.setStrokeColor(ORANGE)
        c.setLineWidth(1.6)
        c.arc(a,z,2*b-a,2*y-z,180,90)
    else:line(a,y,b,z,ORANGE)
    line(b,z,1140,z)
    dim(a,311,b,311,d)
    for x,v in ((a,y),(b,z)):line(x,v-5,x,315)
    line(a,y,1143,y)
    dim(1137,y,1137,z,h)
    txt(xx,109,'DXF 中的内外两圈用于描述坡面边界。加工曲面按 STEP 成形。',12,GREEN)
    txt(xx,79,'仅外轮廓与提手切穿。正背槽均从各自的表面进刀。')
    txt(xx,48,'示意比例，按标注尺寸加工。',11)
    c.showPage()

def create():
    OUT.mkdir(parents=True,exist_ok=True)
    part=blank()
    write_step(OUT/(NAME+'.step'),part)
    write_stl(OUT/(NAME+'.stl'),part)
    dxf_layers(OUT/(NAME+'.dxf'),[
        ('OUTLINE',7,[EDGE]),('HANDLE',2,[GRIP]),
        ('FRONT_OPEN',3,UP),('FRONT_FLOOR_8',5,[offset(p,-INSET) for p in UP]),
        ('BACK_OPEN',1,DOWN),('BACK_FLOOR_1',4,[offset(p,-BI) for p in DOWN])])
    c=Canvas(str(OUT/'整块EVA加工图.pdf'),pagesize=landscape(A3))
    c.setAuthor(A)
    c.setCreator(A)
    c.setProducer(A)
    c.setTitle('双面 EVA 加工图')
    sheet(c,F,True)
    sheet(c,B,False)
    c.save()

if __name__=='__main__':
    create()
