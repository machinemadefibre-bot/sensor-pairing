"""A4 cut sheet and full-scale A1 layout for 12P_V1."""
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.pagesizes import A4,A1
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.graphics.barcode.qrencoder import QRCode,QRErrorCorrectLevel
from build import ROOT,A,src,EDGE,GRIP,UP,W,H
pdfmetrics.registerFont(TTFont('CN','msyh.ttc'))
c=Canvas(str(ROOT/'04 托盘标贴与定位图.pdf'),pagesize=A4)
c.setTitle('五类传感器配对托盘  /  12P_V1')
c.setAuthor(A)
c.setCreator(A)
c.setProducer(A)
white,dark,ink='#ffffff','#1d2526','#15191a'
phase=['#f2c13a','#058354','#cd3732']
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
def anchor(x,y,k,trim=False):
    tag=src['anchor_qr']
    size=tag['outer_mm']
    box(x,y,size,size,0,white)
    q=QRCode(2,QRErrorCorrectLevel.M)
    q.addData(src['corner_tags'][k]['payload'])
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
def labels(sheet):
    def pos(desk,board):return desk if sheet else board
    for k,at in src['corner_tags'].items():
        anchor(*pos((30 if k[1]=='L' else 180,28 if k[0]=='T' else 269),(at['x'],at['y'])),k,sheet)
    x,y=pos((105,249),(119,GRIP[1]))
    box(x,y,39,7,1.4)
    label(x,y,'12P_V1',3.3)
    for i,cx in enumerate(src['col_x']):
        x,y=pos((42+63*i,61),(cx,21))
        box(x,y,54,9,1.8,phase[i])
        label(x,y,'ABC'[i]+'  相',4,ink if not i else white)
        for j,cy in enumerate(src['row_y']):
            x,y=pos((42+63*i,80+20*j),(GRIP[0]+59,GRIP[1]) if i==1 and j==3 else (cx,cy+UP[0][3]/2+8))
            box(x,y,16,5.8,1)
            box(x-5.2,y,1.6,3.4,.3,phase[i])
            label(x+1,y,'ABC'[i]+str(j+1),3)
    names=['上触头','下触头','电缆头','母排','上动触头','上静触头','下动触头','下静触头','电缆头','电缆头','母排','母排']
    for i,name in enumerate(names if sheet else names[:4]):
        j=i%4
        x,y=pos((22.5+63*(i//4)+j*13,192),(6,src['row_y'][j]))
        box(x,y,7.6,34,1.4)
        label(x,y-13,'R'+str(j+1 if i<8 else j%2+1),3)
        for n,ch in enumerate(name):label(x,y+3+5.3*(n-(len(name)-1)/2),ch,3.6)
c.translate(0,A4[1])
c.scale(mm,-mm)
labels(True)
ruler(55,272)
c.showPage()
c.setPageSize(A1)
c.translate((A1[0]-W*mm)/2,(A1[1]+H*mm)/2)
c.scale(mm,-mm)
box(*EDGE,'#606b70')
for p in UP:box(*p,'#333b3e')
box(*GRIP,white)
labels(False)
ruler(W/2-50,H+25)
c.save()
