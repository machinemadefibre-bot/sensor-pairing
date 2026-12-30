"""IT-FT-H01. External CAD in millimetres. Build with cadquery-ocp-novtk."""
import json, getpass
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from OCP.gp import gp_Pnt, gp_Dir, gp_Ax2
from OCP.BRepPrimAPI import BRepPrimAPI_MakeCylinder, BRepPrimAPI_MakeBox, BRepPrimAPI_MakeCone
from OCP.BRepAlgoAPI import BRepAlgoAPI_Cut
from OCP.BRepFilletAPI import BRepFilletAPI_MakeFillet
from OCP.BRepMesh import BRepMesh_IncrementalMesh
from OCP.TopExp import TopExp_Explorer
from OCP.TopoDS import TopoDS
from OCP.TopAbs import TopAbs_EDGE
from OCP.StlAPI import StlAPI_Writer
from OCP.XCAFDoc import XCAFDoc_DocumentTool, XCAFDoc_ColorGen
from OCP.TDocStd import TDocStd_Document
from OCP.TCollection import TCollection_ExtendedString as String
from OCP.TDataStd import TDataStd_Name
from OCP.Quantity import Quantity_Color, Quantity_TOC_sRGB
from OCP.STEPCAFControl import STEPCAFControl_Writer
from OCP.STEPControl import STEPControl_AsIs

BASE = Path(__file__).resolve().parent
W, D, H = 115., 122., 32.
X,Y=W/2,D/2
ANT_LENGTH, DIN_HEIGHT, STRAP = 7.,7.5,1.5
parts = []
colors = dict(coat='292b31', rim='1f2125', polymer='34363a', black='0e0e10', gold='d7a459',
              contact='b8ac8d',steel='99989a', white='f6f8fa', ivory='f0ede1', plate='595f62',
              red='b11924',green='149c54',amber='cbc333',terminal='2fca91', inner='074436')
up=(0,0,1)
front=(0,-1,0)
back=(0,1,0)
left=(-1,0,0)
right=(1,0,0)
down=(0,0,-1)

def add(label,color,part):
    parts.append((label,color,part))

def box(x,y,z,w,d,h,r=0):
    solid=BRepPrimAPI_MakeBox(gp_Pnt(x-w/2,y-d/2,z-h/2),w,d,h).Shape()
    if not r:
        return solid
    f=BRepFilletAPI_MakeFillet(solid)
    edges=TopExp_Explorer(solid,TopAbs_EDGE)
    used=[]
    while edges.More():
        e=TopoDS.Edge(edges.Current())
        if not any(e.IsSame(other) for other in used):
            f.Add(r,e)
            used.append(e)
        edges.Next()
    return f.Shape()

def pin(x,y,z,r,h,direction=up):
    return BRepPrimAPI_MakeCylinder(gp_Ax2(gp_Pnt(x,y,z), gp_Dir(*direction)),r,h).Shape()

def cut(s,*tools):
    for tool in tools:
        s=BRepAlgoAPI_Cut(s,tool).Shape()
    return s

def screw(name,x,y,z,axis,r):
    a,b,c=axis
    h=1.1
    solid=pin(x-a*h,y-b*h,z-c*h,r,h,axis)
    for dims in ((.72,r*1.43), (r*1.43,.72)):
        sx,sy=dims
        dims3=(sx,sy,1.4) if c else (1.4,sy,sx)
        solid=cut(solid,box(x,y,z,*dims3))
    add(name,'rim',pin(x-a*1.3,y-b*1.3,z-c*1.3,r+.21,.2,axis))
    add(name+' Phillips','steel',solid)

def enclosure():
    shell=box(0,0,(H-1)/2,W,D,H-1,.85)
    cover=box(-2.75,0,H-.5,W-5.5,D,1,.39)
    add('Folded lip','rim',box(X-2.64,0,H-.5,5.28,D-.35,1,.4))
    for i,y in enumerate((55,-52)):
        x=X-10
        bore=pin(x,y,H-1.3,3,1.8)
        shell=cut(shell,bore)
        cover=cut(cover,bore)
        screw('Lid %d'%i,x,y,H,up,2.74)
    for x in (-30,30):
        for y in (-30,30):
            shell=cut(shell,pin(x,y,-.1,2.05,4.1))
            add('Insert bottom %s %s'%(x,y),'black',pin(x,y,3.7,2,.3))
    strap=box(-X+5,0,-STRAP/2,10,62,STRAP,.32)
    for y in (-20,20):
        strap=cut(strap,pin(-X+5,y,.2,2.9,2,down))
        screw('Base %d'%y,-X+5,y,-STRAP,down,2.61)
    add('Bracket','coat',strap)
    shell=cut(shell,box(1.1-X,35,18,5,12,10,.5),box(1.1-X,5,15,5,9.6,3.6,1.74),
              box(-36,1-Y,18.7,26,9,8.8,.38),box(-15,1-Y,19.5,12.6,9,9.4,.4))
    add('Case','coat',shell)
    add('Lid','coat',cover)

def aerials():
    for i,x in enumerate((30,10,-10,-30),1):
        name='ANT%d '%i
        add(name+'seat','gold',pin(x,Y,6,3.65,1.1,back))
        tube=pin(x,Y+1.1,6,2.74,ANT_LENGTH-1.1,back)
        tube=cut(tube,pin(x,Y+5.7,6,2.41,1.4,back))
        add(name+'socket','gold',tube)
        add(name+'insulator','ivory',cut(pin(x,Y+5.7,6,2.40,.98,back),pin(x,Y+5.6,6,.47,1.2,back)))
        for k in range(6):
            station=Y+1.3+.73*k
            for m,(r1,r2) in enumerate(((2.75,3.13),(3.13,2.75))):
                y=station+m*.34
                ridge=BRepPrimAPI_MakeCone(gp_Ax2(gp_Pnt(x,y,6),gp_Dir(*back)),r1,r2,.34).Shape()
                add(name+'thread %d.%d'%(k,m),'gold',cut(ridge,pin(x,y-.01,6,2.74,.36,back)))

def rail():
    foot=box(X+1.2,0,16,2.4,78,19,.48)
    foot=cut(foot,pin(X-.1,6,16,4,3,right),box(X+1,-10,16,4,12,10))
    add('Guide','polymer',foot)
    for i,sign in enumerate((-1,1)):
        y=sign*31.6
        end=box(X+4.95,y,16,DIN_HEIGHT-2.4,16.8,20,.8)
        end=cut(end,pin(X+2,sign*33,16,4.6,6,right))
        add('Rail end %s'%i,'polymer',end)
        screw('Rail screw %s'%i,X+3.7,sign*33,16,right,3.22)
        for z in (9,23):
            add('Retainer %s %s'%(i,z),'rim',box(X+4,sign*21, z,3.2,4.4,2,.21))
    add('Rail latch','rim',box(X+2.3,-10,16,3.1,11.7,9.5,.4))
    add('Release lever','polymer',box(X+5,-16,16,2.2,9,8,.53))

def panel():
    add('DIP recess','black',box(3.15-X,35,18,.8,11.85,9.8))
    add('DIP housing','red',box(1.4-X,35,18,2.7,11.4,9.28,.31))
    for i in range(4):
        y=38.81-2.54*i
        add('Switch slot %d'%i,'rim',box(-X,y,19.4,.1,1.64,5,.035))
        add('Actuator %d'%i,'ivory',box(-X-.8,y,21,1.5,1.65,1.51,.21))
    for i,color in enumerate(('green','amber','red')):
        y=23.5-i*4.4
        add('LED ring %d'%i,'rim',pin(-X,y,18,1.64,.28,left))
        add('LED %d'%i,color,pin(-X-.28,y,18,1.42,1.25,left))
    add('Type C liner','black',box(3.07-X,5,15,.9,9.3,3.42,.39))
    add('Type C shield','steel',cut(box(1-X,5,15,3.28,9.2,3.25,1.55),box(1-X,5,15,3.5,8.65,2.8,1.35)))
    add('Type C tongue','steel',box(-X-.63,5,15,.11,6.1,.63,.04))
    add('Identification','plate',box(-X-.09,-29,16,.18,59.5,28,.08))
    add('Serial','white',box(-X-.06,44,6.8,.12,23,9.7,.05))

def ports():
    for tag,x,z,n,pitch,w,h in (('RS485',-36,18.7,6,4.05,25.4,8.1),('DC',-15,19.5,2,5.08,12,8.9)):
        frame=box(x,2.5-Y,z,w,5,h,.25)
        for i in range(n):
            px=x+(i-(n-1)/2)*pitch
            opening=pitch-.4
            frame=cut(frame,box(px,1.8-Y,z,opening,4.6,h-1.45,.58))
            add('%s depth %d'%(tag,i),'inner',box(px,4-Y,z,opening-.4,.19,h-1.95))
            add('%s pin %d'%(tag,i),'contact',pin(px,3.9-Y,z,.56,3.4,front))
        add(tag,'terminal',frame)
    add('Plug rim','rim',pin(40,-Y,20,3.52,.35,front))
    add('Plug','polymer',pin(40,-Y-.35,20,3.11,.15,front))

def export(filename='IT-FT-H01.step'):
    doc=TDocStd_Document(String('MDTV-XCAF'))
    shapes=XCAFDoc_DocumentTool.ShapeTool_s(doc.Main())
    palette=XCAFDoc_DocumentTool.ColorTool_s(doc.Main())
    with TemporaryDirectory(dir=BASE) as tmp:
        folder=Path(tmp)
        cwd=Path.cwd()
        os.chdir(folder)
        records=[]
        try:
            for i,(name,key,s) in enumerate(parts):
                label=shapes.AddShape(s,False)
                TDataStd_Name.Set_s(label,String(name))
                rgb=bytes.fromhex(colors[key])
                color=Quantity_Color(*(v/255 for v in rgb),Quantity_TOC_sRGB)
                palette.SetColor(label,color,XCAFDoc_ColorGen)
                BRepMesh_IncrementalMesh(s,.009,False,.12,True).Perform()
                path=f'{i}.stl'
                StlAPI_Writer().Write(s,path)
                records.append((name,key,path))
            writer=STEPCAFControl_Writer()
            writer.Transfer(doc,STEPControl_AsIs)
            writer.Write('model.step')
        finally:
            os.chdir(cwd)
        data=(folder/'model.step').read_bytes().replace(b"('Author')",b"('"+getpass.getuser().encode()+b"')")
        (BASE/filename).write_bytes(data)
        if 'H01_MESHES' in os.environ:
            out=Path(os.environ['H01_MESHES'])
            out.mkdir(parents=True,exist_ok=True)
            for _,_,file in records:
                (folder/file).replace(out/file)
            (out/'parts.json').write_text(json.dumps([colors,records]),encoding='utf-8')

if __name__=='__main__':
    enclosure()
    aerials()
    rail()
    panel()
    ports()
    export()
