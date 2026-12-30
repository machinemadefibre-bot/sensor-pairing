"""A4 cut sheet and full-scale A1 layout for FRONT16 + BACK24."""
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.pagesizes import A4,A1
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.graphics.barcode.qrencoder import QRCode,QRErrorCorrectLevel
from build import ROOT,A,src,EDGE,GRIP,slots,W,H
pdfmetrics.registerFont(TTFont('CN','msyh.ttc'))
c=Canvas(str(ROOT/'04 托盘标贴与定位图.pdf'),pagesize=A4)
c.setTitle('五类传感器配对托盘  /  FRONT16 + BACK24')
c.setAuthor(A)
c.setCreator(A)
c.setProducer(A)
white,dark,ink='#ffffff','#1d2526','#15191a'
phase=['#f2c13a','#058354','#cd3732','#505960']
def box(x,y,w,h,r,fill=dark,stroke=None):
    c.setFillColor(fill)
    c.setStrokeColor(stroke or fill)
    c.setLineWidth(.12)
    c.roundRect(x-w/2,y-h/2,w,h,r,stroke=int(stroke is not None),fill=1)
def label(x,y,s,size,col=white):
    c.saveState()
    c.setFillColor(col)
    c.setFont('CN',size)
    c.translate(x,y)
    c.scale(1,-1)
    c.drawCentredString(0,-size*.35,s)
    c.restoreState()
def anchor(x,y,payload,trim=False):
    tag=src['anchor_qr']
    size=tag['outer_mm']
    box(x,y,size,size,0,white)
    q=QRCode(2,QRErrorCorrectLevel.M)
    q.addData(payload)
    q.make()
    unit=tag['ink_mm']/q.moduleCount
    l=x-tag['ink_mm']/2
    t=y-tag['ink_mm']/2
    path=c.beginPath()
    for j,row in enumerate(q.modules):
        for i,on in enumerate(row):
            if on:path.rect(l+i*unit,t+j*unit,unit,unit)
    c.setFillColor('#000000')
    c.drawPath(path,stroke=0,fill=1)
    if trim:
        c.setStrokeColor(ink)
        for a in (-1,1):
            for b in (-1,1):
                u,v=x+a*size/2,y+b*size/2
                c.line(u+a*.5,v,u+a*2.5,v)
                c.line(u,v+b*.5,u,v+b*2.5)
def ruler(x,y):
    c.setStrokeColor(ink)
    c.setLineWidth(.2)
    c.line(x,y,x+100,y)
    for n in range(101):c.line(x+n,y,x+n,y-(4 if n%10==0 else 2 if n%5==0 else 1))
    label(x,y+3,'0',2.7,ink)
    label(x+100,y+3,'100 mm',2.7,ink)
def labels(face,sheet):
    front=face is src['front']
    def pos(desk,board):return desk if sheet else board
    for k,at in face['corner_tags'].items():
        x,y=pos((35+46*list(face['corner_tags']).index(k),36),(at['x'],at['y']))
        anchor(x,y,at['payload'],sheet)
        if sheet:label(x,y+19,k,3.8,ink)
    for col,cx in enumerate(face['col_x']):
        i=col%4
        w,h=(44,9) if front else (24,6)
        sx=33+col%4*48
        sy=87+col//4*17
        x,y=pos((sx,sy),(cx,21 if front else 39))
        box(x,y,w,h,1.4,phase[i])
        label(x,y,['A 相','B 相','C 相','N / 环境'][i],3.8 if front else 3,ink if not i else white)
    for i,slot in enumerate(face['slots']):
        x,y=pos((33+i%4*48,133+i//4*17),(slot['x'],slot['y']+(55 if front else 67)))
        box(x,y,16,5.8,1)
        box(x-5.2,y,1.6,3.4,.3,phase[i%4])
        label(x+1,y,slot['code'],3)
    if sheet:
        label(105,12,face['mold_code'],4,ink)
        ruler(55,260)

for sheet in (True,False):
    for face in (src['front'],src['back']):
        if sheet:
            c.setPageSize(A4)
            c.translate(0,A4[1])
            c.scale(mm,-mm)
        else:
            c.setPageSize(A1)
            c.translate((A1[0]-W*mm)/2,(A1[1]+H*mm)/2)
            c.scale(mm,-mm)
            box(*EDGE,'#606b70')
            for p in slots(face):box(*p,'#333b3e')
            box(*GRIP,white)
            ruler(W/2-50,H+25)
        labels(face,sheet)
        c.showPage()
c.save()
