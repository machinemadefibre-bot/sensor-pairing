"""Conditioned EVA compression moulding concept. All dimensions are part mm."""
from math import radians, tan, cos
from OCP.BRepAlgoAPI import BRepAlgoAPI_Cut
from OCP.BRepOffsetAPI import BRepOffsetAPI_ThruSections
from build import (A, ROOT, UP, DOWN, W, H, T, EDGE, GRIP, DEPTH, MID, INSET,
                   cut_back, offset, round_face, slab, wire, write_step, dxf_layers)

OUT = ROOT/'06 EVA模压评审'
DRAFT = 3
PARTING = T/2
SLOPE = tan(radians(DRAFT))
RIM_OFFSET = PARTING*SLOPE
END = offset(EDGE,-RIM_OFFSET)
# Tangent arc correction for the non-perpendicular intersection with the floor.
ROOT_R = (INSET-DEPTH*SLOPE)/(1/cos(radians(DRAFT))-SLOPE)


def loft(*levels):
    op = BRepOffsetAPI_ThruSections(True,True)
    for contour,z in levels:
        op.AddWire(wire(contour,z))
    op.Build()
    return op.Shape()


def pressed():
    block = loft((END,0),(EDGE,PARTING),(END,T))
    for z in (0,T):
        block = round_face(block,z,[(END,1.2)])
    block = cut_back(block,DOWN)
    for rect in UP:
        lower = offset(rect,-DEPTH*SLOPE)
        core = loft((lower,MID),(rect,T))
        core = round_face(core,MID,[(lower,ROOT_R)])
        block = BRepAlgoAPI_Cut(block,core).Shape()
    return block


def finish(block):
    part = BRepAlgoAPI_Cut(block,slab(GRIP,-1,T+1)).Shape()
    for z in (0,T):
        part = round_face(part,z,[(GRIP,2)])
    return part


def models():
    OUT.mkdir(exist_ok=True)
    block = pressed()
    write_step(OUT/'01_EVA_AS_PRESSED.step',block)
    write_step(OUT/'02_EVA_FINISHED.step',finish(block))
    dxf_layers(OUT/'03_HANDLE.dxf',[('REFERENCE_PARTING',8,[EDGE]),('PUNCH',1,[GRIP])])


def drawing():
    from reportlab.pdfgen.canvas import Canvas
    from reportlab.lib.pagesizes import A3,landscape
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    from build import F,B,slots
    pdfmetrics.registerFont(TTFont('CN','msyh.ttc'))
    c=Canvas(str(OUT/'04 模压成品评审图.pdf'),pagesize=landscape(A3))
    c.setTitle('双面 EVA 托盘  /  模压成品评审图')
    c.setAuthor(A)
    c.setCreator(A)
    c.setProducer(A)
    ink,muted,green,amber,white='#152E2B','#536660','#006A54','#AC4D09','#FFFFFF'
    face,foam,sand='#F2F6F2','#C8E5DB','#FFF0DE'

    def text(x,y,v,sz=12,col=ink,center=False):
        c.setFont('CN',sz)
        c.setFillColor(col)
        (c.drawCentredString if center else c.drawString)(x,y,str(v))
    def line(x,y,a,b,col=muted,w=.8):
        c.setStrokeColor(col)
        c.setLineWidth(w)
        c.line(x,y,a,b)
    def box(x,y,w,h,r,fill,stroke=muted):
        c.setStrokeColor(stroke)
        c.setFillColor(fill)
        c.setLineWidth(.7)
        c.roundRect(x,y,w,h,r,stroke=1,fill=1)
    def dim(x,y,a,b,v):
        line(x,y,a,b)
        for u,t in [(x,y),(a,b)]:line(u-3,t-3,u+3,t+3)
        if y==b:text((x+a)/2,y+5,v,11,ink,True)
        else:text(x-16,(y+b)/2-4,v,11,ink,True)
    def page(i,title):
        text(48,781,title,23)
        text(820,782,'FRONT16    /    BACK24           460 × 512 × 18 mm',14)
        line(48,761,1142,761,ink,1.5)
        line(48,59,1142,59)
        text(48,32,'EVA 泡棉热压成形   /   回稳后的制品名义尺寸   /   单位 mm   /   示意图，按 STEP 评审',11,muted)
        text(890,32,'试模前由制品厂与模具厂共同评审',11,muted)
        text(1108,32,f'{i} / 2',12,green)
    def plan(info,left,front):
        x0,y0=left+47,228
        k=.865
        top=y0+H*k
        xr=x0+W*k
        def contour(p,fill,edge):
            x,y,w,h,r=p
            box(x0+k*(x-w/2),top-k*(y+h/2),k*w,k*h,k*r,fill,edge)
        contour(EDGE,face,ink)
        for rect,slot in zip(slots(info),info['slots']):
            contour(rect,foam,green)
            contour(offset(rect,-info['pocket_inset_mm']),white,green)
            text(x0+k*rect[0],top-k*rect[1]-3,slot['code'],11 if front else 8,green,True)
        c.setDash(3,2)
        contour(GRIP,sand,amber)
        c.setDash()
        for code,tag in info['corner_tags'].items():
            x,y=tag['x'],tag['y']
            contour((x,y,26,26,0),white,muted)
            text(x0+k*x,top-k*y-3,code,8,muted,True)
        dim(x0,top+14,xr,top+14,W)
        dim(x0-13,y0,x0-13,top,H)
        for x in (x0,xr):line(x,top-6,x,top+21)
        for y in (y0,top):line(x0-19,y,x0+6,y)
        text(left+4,722,('01    正面    /    上模沿 +Z 退出' if front else '02    背面    /    下模沿 −Z 退出'),17,green)
        text(left+4,198,'左上原点     X     '+'    '.join(str(v) for v in info['col_x']),11)
        text(left+4,178,'向下为正     Y     '+'    '.join(str(v) for v in info['row_y']),11)
    page(1,'双面模压成品    /    两面基准与取件方向')
    plan(F,70,True)
    plan(B,655,False)
    line(594,169,594,733)
    text(75,139,'16 个正面盲槽     口 94 × 94，R5     /     底 90 × 90，R3     /     深 8',13)
    text(659,139,'24 个背面盲槽     口 32 × 124，R8.25     /     底 17 × 109，R0.75     /     深 1',13)
    text(75,108,'橙色虚线标示后冲孔位，模压时保持实心。',12,amber)
    text(75,86,'四角方框标示 26 × 26 贴纸覆盖区，中心距分型外框两条相邻边各 21。',11,muted)
    text(659,108,'提手始终朝下，绕竖向中心线左右翻转。',12,amber)
    text(659,86,'扫码定位统一从最大外框量取。外侧平面不做定位凸边、凹框或浮雕。',11,muted)
    c.showPage()

    page(2,'分型、正面槽底切线与后冲工序')
    text(50,718,'A    外缘截面    /    Z = 9 分型，外圈最大',17,green)
    text(623,718,'B    正面槽壁    /    直拔面与底圆弧相切',17,green)
    line(592,405,592,730)
    line(49,388,1141,388)
    line(592,91,592,369)

    def draw(path):
        c.setFillColor(foam)
        c.setStrokeColor(green)
        c.setLineWidth(1.2)
        c.drawPath(path,stroke=1,fill=1)
    def arrow(x,y,h):
        end=y+h
        step=7 if h>0 else -7
        line(x,y,x,end,amber,1.5)
        line(x-4,end-step,x,end,amber,1.5)
        line(x+4,end-step,x,end,amber,1.5)

    p=c.beginPath()
    p.moveTo(143,563)
    p.lineTo(148,659)
    p.curveTo(149,670,152,671,163,671)
    p.lineTo(315,671)
    p.lineTo(315,455)
    p.lineTo(163,455)
    p.curveTo(152,455,149,456,148,467)
    p.close()
    draw(p)
    for y in (455,563,671):line(97,y,143,y)
    dim(104,455,104,563,9)
    dim(104,563,104,671,9)
    c.setDash(5,3)
    line(128,563,350,563,amber)
    line(143,453,143,674)
    c.setDash()
    text(170,627,'侧壁 3°',12)
    text(170,498,'侧壁 3°',12)
    text(170,574,'分型线',12,amber)
    arrow(293,620,68)
    arrow(293,506,-68)
    text(347,665,'正面  Z = 18',13)
    text(347,630,'单侧理论内收 0.472',12)
    text(347,607,'端面外沿双面 R1.2',12)
    text(354,557,'Z = 9    /    外框 R20',12,amber)
    text(347,485,'单侧理论内收 0.472',12)
    text(347,453,'背面  Z = 0',13)
    text(54,412,'修边后以最大外框为基准。每端平面起点距该基准约 1.610。',12,muted)

    k=26
    a,z=720,458
    b=a+k*INSET
    r=k*ROOT_R
    hi=z+k*DEPTH
    p=c.beginPath()
    p.moveTo(638,hi)
    p.lineTo(a,hi)
    p.arcTo(b-r,z,b+r,z+2*r,180+DRAFT,90-DRAFT)
    p.lineTo(843,z)
    p.lineTo(843,431)
    p.lineTo(638,431)
    p.close()
    draw(p)
    for x in (a,b):line(x,hi+22,x,hi)
    dim(a,hi+16,b,hi+16,2)
    line(814,z,875,z)
    line(a,hi,875,hi)
    dim(870,z,870,hi,8)
    c.setDash(4,3)
    line(a,hi,a,z)
    c.setDash()
    line(b,z,b,z+r,amber)
    line(b,z+r,885,532,amber)
    text(897,650,'槽口 Z = 18，单边 3°',13)
    text(897,612,'向槽底内收共 2',12)
    text(897,534,f'纵剖圆弧 R{ROOT_R:.5f}',13,amber)
    text(897,498,'切点高出净底约 1.579',12)
    text(897,456,'平底 Z = 10',13)
    text(623,412,'平面四角与直边同一拔模规律。相切圆弧不缩小 90 × 90 净底。',12,muted)

    text(50,348,'C    背面浅坡    /    沿四周连续展开',17,green)
    p=c.beginPath()
    p.moveTo(69,272)
    p.lineTo(140,272)
    p.lineTo(410,236)
    p.lineTo(552,236)
    p.lineTo(552,196)
    p.lineTo(69,196)
    p.close()
    draw(p)
    for x,y in ((140,272),(410,236)):line(x,y,x,307)
    dim(140,301,410,301,'7.5')
    line(140,272,547,272)
    dim(539,236,539,272,1)
    text(62,165,'坡与面夹角 7.595°，相对开模方向 82.405°。正背重合处余厚 9。',12)
    text(62,137,'竖放 16 × 108 标签，名义单边净空 0.5。',12)
    text(62,105,'试样需核查回弹后槽深、平底与翘曲，尤其检查 R0.75 转角。',11,muted)

    text(623,348,'D    提手    /    模压留实，回稳后冲孔',17,green)
    box(672,217,74*3,23*3,11*3,sand,amber)
    dim(672,304,894,304,74)
    for x in (672,894):line(x,281,x,310)
    for y in (217,286):line(886,y,941,y)
    dim(936,217,936,286,23)
    text(783,248,'PUNCH   /   R11',13,amber,True)
    text(961,261,'孔心 (230, 493)',12)
    text(961,231,'孔缘另修双面 R2',12)
    text(625,165,'冲切前按最大外框定位，平托两面。外框直边至孔净边 7.5。',12)
    text(625,137,'修圆后外缘窄处平面约 3.89，距最近正面槽口约 5.5。',12)
    text(625,105,'试样检查毛刺、撕裂及提手负载。排气、修边、顶出避开贴标平面。',11,muted)
    c.save()


if __name__=='__main__':
    models()
    drawing()
