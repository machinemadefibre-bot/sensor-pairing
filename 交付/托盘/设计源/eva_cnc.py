"""Rebuild the one-piece EVA STEP, machining DXF and drawing from layout.json."""

import re
import ezdxf
from OCP.TopExp import TopExp_Explorer
from math import pi
from OCP.TopAbs import TopAbs_SOLID
from OCP.BRepBuilderAPI import (BRepBuilderAPI_MakeEdge, BRepBuilderAPI_MakeFace,
                                 BRepBuilderAPI_Sewing, BRepBuilderAPI_MakeSolid)
from OCP.BRepPrimAPI import BRepPrimAPI_MakePrism, BRepPrimAPI_MakeRevol
from OCP.BRepLib import BRepLib
from OCP.BRepAlgoAPI import BRepAlgoAPI_Cut
from OCP.gp import gp_Ax1, gp_Ax2, gp_Pnt, gp_Dir, gp_Elips, gp_Vec
from OCP.TopoDS import TopoDS
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.pagesizes import A4, landscape
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from build import ROOT, src, W, H, T, round_face, EDGE, GRIP, TAG, UP, outline, wire, offset, slab, write_step, A

OUT = ROOT / '05 EVA整块加工'
NAME = '12P_V1_EVA_CNC'
DEPTH, INSET, RADIUS = 8, 2, 2
MID = T - DEPTH
POCKET = f'POCKET_{DEPTH:g}MM'
HANDLE = 'HANDLE_THRU'
PROFILE = 'PROFILE_THRU'


def pocket(rect):
    # The major axis points down and the minor axis points outwards.
    # Sweep the same exact quarter ellipse along each side and around each corner.
    x,y,w,h,r = rect
    a,b = w/2-r, h/2-r
    sew = BRepBuilderAPI_Sewing()
    sew.Add(BRepBuilderAPI_MakeFace(wire(rect,T)).Face())
    sew.Add(BRepBuilderAPI_MakeFace(wire(offset(rect,-INSET),MID)).Face())
    for dx,dy,length in [(0,-1,2*a),(1,0,2*b),(0,1,2*a),(-1,0,2*b)]:
        u,v = x+a*(dx-dy), H-y+b*(dy+dx)
        centre = gp_Pnt(u+(r-INSET)*dx,v+(r-INSET)*dy,T)
        frame = gp_Ax2(centre,gp_Dir(dy,-dx,0),gp_Dir(0,0,-1))
        arc = BRepBuilderAPI_MakeEdge(gp_Elips(frame,DEPTH,INSET),0,pi/2).Edge()
        axis = gp_Ax1(gp_Pnt(u,v,T),gp_Dir(0,0,1))
        sew.Add(BRepPrimAPI_MakeRevol(arc,axis,pi/2).Shape())
        sew.Add(BRepPrimAPI_MakePrism(arc,gp_Vec(dy*length,-dx*length,0)).Shape())
    sew.Perform()
    solid = BRepBuilderAPI_MakeSolid(TopoDS.Shell(sew.SewedShape())).Solid()
    BRepLib.OrientClosedSolid_s(solid)
    return solid


def model():
    block = slab(EDGE,0,T,[GRIP])
    for rect in [TAG,*UP]:
        block = BRepAlgoAPI_Cut(block,pocket(rect)).Shape()
    for z in (0, T):
        block = round_face(block, z, [(GRIP, RADIUS)])
    path = OUT / '标准12槽定位装配托盘.step'
    write_step(path, TopExp_Explorer(block, TopAbs_SOLID).Current())
    data = path.read_text('ascii').replace("'12P_V1'", repr(NAME))
    data = re.sub(r"'Open CASCADE STEP translator [^']+'", repr(NAME), data)
    path.write_text(data, encoding='ascii', newline='\n')


def machining():
    doc = ezdxf.new('R2010', units=4)
    doc.header['$MEASUREMENT'] = 1
    doc.header['$LASTSAVEDBY'] = A
    for layer, color, contours in [(POCKET, 3, [TAG, *UP]), (HANDLE, 30, [GRIP]), (PROFILE, 7, [EDGE])]:
        doc.layers.add(layer, color=color)
        for rect in contours:
            doc.modelspace().add_lwpolyline(outline(rect), format='xyb', close=True,
                                           dxfattribs={'layer': layer})
    doc.saveas(OUT / (NAME + '.dxf'))


def drawing():
    pdfmetrics.registerFont(TTFont('CN', 'msyh.ttc'))
    c = Canvas(str(OUT / '整块EVA加工图.pdf'), pagesize=landscape(A4))
    c.setTitle('12P_V1  整块 EVA 加工图')
    c.setAuthor(A)
    c.setCreator(A)
    c.setProducer(A)
    ink, green, amber, gray = '#182C2A', '#006B53', '#A74A13', '#536762'

    def text(x, y, msg, size=10, color=ink, center=False):
        c.setFillColor(color)
        c.setFont('CN', size)
        (c.drawCentredString if center else c.drawString)(x, y, str(msg))

    def line(x, y, u, v, color=gray, width=.6):
        c.setStrokeColor(color)
        c.setLineWidth(width)
        c.line(x, y, u, v)

    def dim(x, y, u, v, value):
        line(x, y, u, v)
        for a, b in [(x,y),(u,v)]:
            line(a-3, b-3, a+3, b+3)
        if y == v:
            text((x+u)/2, y+4, value, center=True)
        else:
            text(x-14, (y+v)/2-3, value, center=True)

    text(35, 548, '整块 EVA 托盘加工图', 21)
    text(568, 549, f'12P_V1   /   {W} × {H} × {T} mm   /   单件', 12)
    line(35, 531, 805, 531, ink, 1.2)
    x0, y0, k = 80, 54, 1.29
    yt, xr = y0+H*k, x0+W*k
    for rect, label, color, fill in [(EDGE,'',ink,'#F2F4F2'), (GRIP,'提手 · 贯穿',amber,'#FFF5E9'),
                                      (TAG,'GW',green,'#D8F2EA')] + [
            (r,s['code'],green,'#D8F2EA') for r,s in zip(UP,src['slots'][1:])]:
        x,y,w,h,r = rect
        cx,cy = x0+k*x, yt-k*y
        c.setStrokeColor(color)
        c.setFillColor(fill)
        c.setLineWidth(1.1)
        c.roundRect(cx-k*w/2,cy-k*h/2,k*w,k*h,k*r,stroke=1,fill=1)
        text(cx,cy+7 if y == src['row_y'][0] else cy-3,label,10,color,True)
    dim(x0,yt+12,xr,yt+12,W)
    dim(x0-17,y0,x0-17,yt,H)
    for x in (x0,xr):
        line(x,yt-8,x,yt+17)
    for y in (y0,yt):
        line(x0-22,y,x0+8,y)
    sy = yt-k*src['row_y'][0]
    c.setDash(6,3)
    line(x0-25,sy,xr+10,sy,amber)
    c.setDash()
    for xx in (x0-32,xr+16):
        text(xx,sy-3,'A',11,amber,True)
    text((x0+xr)/2,28,'正面俯视   /   提手朝下',10,gray,True)
    x = 462
    text(x,496,'加工轮廓与切深',15)
    text(x,469,f'{POCKET}    正面平底盲槽，深 {DEPTH}，保留 {MID}',12,green)
    for yy,rect,name in [(447,TAG,'采集器'),(427,UP[0],'传感器')]:
        text(x,yy,f'{name}   {1 if rect == TAG else len(UP)} 处     {rect[2]} × {rect[3]}    R{rect[4]}')
    text(x,397,f'{HANDLE}    提手贯穿     {GRIP[2]} × {GRIP[3]}    R{GRIP[4]}',11,amber)
    text(x,373,f'{PROFILE}    外轮廓切通     四角 R{EDGE[4]}',11)
    line(x,354,805,354)
    text(x,326,'中心坐标   /   正面左上角起算，向右 X，向下 Y',12)
    text(x,301,f"列 X    {'   /   '.join(map(str,src['col_x']))}")
    text(x,280,f"排 Y    {'   /   '.join(map(str,src['row_y']))}")
    text(x,259,f'采集器 ({TAG[0]}, {TAG[1]})        提手 ({GRIP[0]}, {GRIP[1]})')
    line(x,240,805,240)
    text(x,210,'A—A   横剖面',14)
    text(625,210,'整块材料，厚度方向放大',10,gray)
    left, bottom, scale, kz = 480, 99, 1.13, 4
    right, top, floor = left+W*scale, bottom+T*kz, bottom+MID*kz
    p = c.beginPath()
    p.moveTo(left,bottom)
    p.lineTo(left,top)
    for cx,cy,w,h,r in sorted(UP):
        if cy == src['row_y'][0]:
            a,b = left+(cx-w/2)*scale,left+(cx+w/2)*scale
            w0 = INSET*scale
            p.lineTo(a,top)
            p.arcTo(a, floor, a+2*w0, 2*top-floor, 180, 90)
            p.lineTo(b-w0,floor)
            p.arcTo(b-2*w0, floor, b, 2*top-floor, 270, 90)
    p.lineTo(right,top)
    p.lineTo(right,bottom)
    p.close()
    c.setFillColor('#D8F2EA')
    c.setStrokeColor(ink)
    c.setLineWidth(1)
    c.drawPath(p,stroke=1,fill=1)
    dim(left-10,bottom,left-10,top,T)
    line(b,floor,right+33,floor)
    line(right,top,right+33,top)
    line(right,bottom,right+33,bottom)
    dim(right+29,floor,right+29,top,DEPTH)
    dim(right+29,bottom,right+29,floor,MID)
    text(x,66,f'内壁椭圆过渡，高 {DEPTH}，每侧内收 {INSET}。提手双面 R{RADIUS}。详见第 2 页。',11,green)
    text(x,30,'单位 mm   /   示意比例   /   按标注尺寸及 STEP 加工',10,gray)
    c.showPage()
    text(35,548,'槽底与提手局部剖面',21)
    text(585,549,'12P_V1   /   整块 EVA   /   单位 mm',12)
    line(35,531,805,531,ink,1.2)
    text(40,491,'整周椭圆圆角',16,green)
    text(40,460,'槽口保持原尺寸，曲面从槽口起。',12)
    text(40,436,'高 8 mm，每侧向内收 2 mm，与平底相切。',12)
    text(40,390,'传感器槽   × 12',13)
    text(40,365,'槽口 66 × 45   R5     平底 62 × 41   R3',11)
    text(40,327,'采集器槽   × 1',13)
    text(40,302,'槽口 70 × 23   R3     平底 66 × 19   R1',11)
    text(40,258,'提手孔双面圆角',16,green)
    text(40,230,'贯穿净孔 74 × 23，平面转角 R11。',11)
    text(40,207,'正反面孔沿均为 R2，直壁高 14。',11)
    text(40,152,'加工基准',13)
    text(40,127,'DXF 给出槽口和提手净孔。内壁曲面及提手',11)
    text(40,105,'圆角按 STEP 成形，仅提手和外形切通。',11)
    text(40,52,'绿色为整块 EVA，橙线为椭圆轮廓。',11,green)
    def fill_path(path):
        c.setFillColor('#D8F2EA')
        c.setStrokeColor(ink)
        c.setLineWidth(1.25)
        c.drawPath(path,stroke=1,fill=1)
    p=c.beginPath()
    p.moveTo(391,496)
    p.lineTo(515,496)
    p.arcTo(515,304,611,688,180,90)
    p.lineTo(716,304)
    p.lineTo(716,266)
    p.lineTo(391,266)
    p.close()
    fill_path(p)
    c.setStrokeColor(amber)
    c.setLineWidth(2)
    c.arc(515,304,611,688,180,90)
    text(425,393,'EVA',16,green)
    text(593,449,'槽内',14)
    line(515,496,801,496)
    line(716,304,801,304)
    dim(796,304,796,496,DEPTH)
    line(515,496,515,276)
    line(563,304,563,276)
    dim(515,278,563,278,INSET)
    line(532,350,602,388,amber,1)
    text(604,388,'四分之一椭圆',12,amber)
    text(594,281,'平底   Z = 10',11,green)
    line(389,243,805,243)
    p=c.beginPath()
    p.moveTo(391,213)
    p.lineTo(497,213)
    p.curveTo(506.94,213,515,204.94,515,195)
    p.lineTo(515,69)
    p.curveTo(515,59.06,506.94,51,497,51)
    p.lineTo(391,51)
    p.close()
    fill_path(p)
    text(425,128,'EVA',16,green)
    text(562,128,'提手孔',14)
    for y,v in [(208,189),(56,75)]:
        line(510,y,570,v,amber,1)
        text(577,v-4,'R2',12,amber)
    line(497,213,801,213)
    line(497,51,801,51)
    dim(796,51,796,213,T)
    c.save()


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    model()
    machining()
    drawing()


