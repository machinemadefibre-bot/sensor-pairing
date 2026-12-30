"""Parametric FRONT16_BACK24 tray. Run with Python 3.12, see requirements.txt."""
from pathlib import Path
import json
from math import pi,tan,sqrt
from tempfile import TemporaryDirectory
from getpass import getuser

from OCP.BRepLib import BRepLib
from OCP.BRepOffsetAPI import BRepOffsetAPI_ThruSections
from OCP.BRepAlgoAPI import BRepAlgoAPI_Cut
from OCP.BRepBuilderAPI import BRepBuilderAPI_Sewing, BRepBuilderAPI_MakeSolid
from OCP.BRepPrimAPI import BRepPrimAPI_MakeRevol
from OCP.gp import gp_Elips, gp_Ax2, gp_Pnt, gp_Vec, gp_Trsf, gp_Ax1, gp_Dir
from OCP.GC import GC_MakeArcOfCircle
from OCP.BRepBuilderAPI import (BRepBuilderAPI_MakeEdge, BRepBuilderAPI_MakeWire,
                                 BRepBuilderAPI_MakeFace, BRepBuilderAPI_Transform)
from OCP.BRepPrimAPI import BRepPrimAPI_MakePrism
from OCP.BRepAlgoAPI import BRepAlgoAPI_Common
from OCP.BRepAdaptor import BRepAdaptor_Curve
from OCP.BRepFilletAPI import BRepFilletAPI_MakeChamfer, BRepFilletAPI_MakeFillet
from OCP.TopExp import TopExp_Explorer
from OCP.TopAbs import TopAbs_EDGE
from OCP.TopoDS import TopoDS
from OCP.BRepMesh import BRepMesh_IncrementalMesh
from OCP.StlAPI import StlAPI_Writer
from OCP.STEPControl import STEPControl_Writer, STEPControl_AsIs
import ezdxf

ROOT = Path(__file__).resolve().parent.parent
src = json.loads((ROOT/'layout.json').read_text(encoding='utf-8'))
W,H,T = (src[k] for k in ('width_mm','height_mm','thickness_mm'))
A = getuser()
EDGE = W/2,H/2,W,H,src['corner_r']
GRIP = tuple(src['handle'])
F,B = src['front'],src['back']
INSET = F['pocket_inset_mm']
DEPTH = F['pocket_depth_mm']
MID = T-DEPTH
BD = B['pocket_depth_mm']
BI = B['pocket_inset_mm']

def slots(face):
    return [(p['x'],p['y'],*face['slot_wh'],face['slot_r']) for p in face['slots']]

UP = slots(F)
# Left and right swap when the face turns about the vertical axis.
DOWN = [(W-x,y,w,h,r) for x,y,w,h,r in slots(B)]
RIM = [(EDGE,1.2),(GRIP,2)]
NAME = 'FRONT16_BACK24'
FDM = ROOT/'01 打印件'
EVA = ROOT/'02 EVA分层'
CAD = ROOT/'03 实体模型'
FULL,SMALL,ADD = FDM/'大热床',FDM/'小热床',FDM/'共用'
for path in (FULL,SMALL,ADD,EVA,CAD):
    path.mkdir(parents=True,exist_ok=True)

def offset(c,t):
    x,y,w,h,r=c
    return x,y,w+2*t,h+2*t,r+t

def outline(rect):
    x,y,w,h,r = rect
    l,b = x-w/2, H-y-h/2
    m,t = x+w/2,b+h
    if r==0:
        return [(l,b,0),(m,b,0),(m,t,0),(l,t,0)]
    q = tan(pi/8)
    return [(l+r,b,0),(m-r,b,q),(m,b+r,0),(m,t-r,q),
            (m-r,t,0),(l+r,t,q),(l,t-r,0),(l,b+r,q)]

def wire(rect,z):
    pts = outline(rect)
    w = BRepBuilderAPI_MakeWire()
    for (x,y,q),(u,v,_) in zip(pts,pts[1:]+pts[:1]):
        a,b = gp_Pnt(x,y,z),gp_Pnt(u,v,z)
        if q:
            k = gp_Pnt((x+u+q*(v-y))/2,(y+v+q*(x-u))/2,z)
            edge = BRepBuilderAPI_MakeEdge(GC_MakeArcOfCircle(a,k,b).Value())
        else:
            edge = BRepBuilderAPI_MakeEdge(a,b)
        w.Add(edge.Edge())
    return w.Wire()

def slab(rect,z1,z2,holes=()):
    face = BRepBuilderAPI_MakeFace(wire(rect,z1))
    for cutout in holes:
        face.Add(TopoDS.Wire(wire(cutout,z1).Reversed()))
    return BRepPrimAPI_MakePrism(face.Face(),gp_Vec(0,0,z2-z1)).Shape()

def section(shape,left,top,right,bottom):
    box = slab(((left+right)/2,(top+bottom)/2,right-left,bottom-top,0),-1,T+1)
    return BRepAlgoAPI_Common(shape,box).Shape()

def round_face(shape,z,profiles,bed_direction=0):
    # Each profile is one tangent contour. On the bed, start with a 45° lead-in
    # and blend into the wall using the same radius and depth as a full round.
    def key(x,y,z):
        return round(x,6),round(y,6),round(z,6)
    def edges(s):
        result={}
        it=TopExp_Explorer(s,TopAbs_EDGE)
        while it.More():
            e=TopoDS.Edge(it.Current())
            c=BRepAdaptor_Curve(e)
            p=c.Value((c.FirstParameter()+c.LastParameter())/2)
            result[key(*p.Coord())]=e
            it.Next()
        return result

    contours=[(x,H-y-h/2,r) for (x,y,_,h,_),r in profiles]
    lead=2-sqrt(2)
    if bed_direction:
        bevel=BRepFilletAPI_MakeChamfer(shape)
        paths=edges(shape)
        for x,y,r in contours:
            bevel.Add(lead*r,paths[key(x,y,z)])
        shape=bevel.Shape()
    blend=BRepFilletAPI_MakeFillet(shape)
    paths=edges(shape)
    for x,y,r in contours:
        blend.Add(r,paths[key(x,y,z+bed_direction*lead*r)])
    return blend.Shape()

def write_step(path,*parts):
    with TemporaryDirectory() as d:
        tmp=Path(d)/'part.step'
        w=STEPControl_Writer()
        for p in parts: w.Transfer(p,STEPControl_AsIs)
        w.Write(str(tmp))
        body=tmp.read_text('ascii').replace("('Author')","('"+A+"')").replace("'Open CASCADE Shape Model'","'FRONT16_BACK24'").replace("'Open CASCADE'","'"+A+"'")
        path.write_text(body,encoding='utf-8',newline='\n')

def write_stl(path,shape,turn_at=0,drop=0):
    # Both printable halves sit on their flat mating faces.
    tr=gp_Trsf()
    if turn_at:
        tr.SetRotation(gp_Ax1(gp_Pnt(0,H/2,turn_at/2),gp_Dir(1,0,0)),pi)
    else:
        tr.SetTranslation(gp_Vec(0,0,-drop))
    out=BRepBuilderAPI_Transform(shape,tr,True).Shape()
    BRepMesh_IncrementalMesh(out,0.012,False,0.14,True).Perform()
    with TemporaryDirectory() as d:
        tmp=Path(d)/'part.stl'
        w=StlAPI_Writer()
        w.ASCIIMode=False
        w.Write(out,str(tmp))
        path.write_bytes((A+' | FRONT16_BACK24 | mm').encode('utf-8').ljust(80,b' ')+tmp.read_bytes()[80:])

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


def cut_pockets(shape,slots):
    for rect in slots:
        shape=BRepAlgoAPI_Cut(shape,pocket(rect)).Shape()
    return shape


def ramp(rect):
    # Equal offsets at the four arcs produce 7.5 mm run on the entire perimeter.
    loft = BRepOffsetAPI_ThruSections(True,True)
    loft.AddWire(wire(rect,0))
    loft.AddWire(wire(offset(rect,-BI),BD))
    loft.Build()
    return loft.Shape()

def cut_back(shape,rects):
    for rect in rects:
        shape=BRepAlgoAPI_Cut(shape,ramp(rect)).Shape()
    return shape

def blank(low=0,high=T):
    block=slab(EDGE,low,high,[GRIP])
    if low==0:
        block=round_face(block,0,RIM)
        block=cut_back(block,DOWN)
    if high==T:
        block=round_face(block,T,RIM)
        block=cut_pockets(block,UP)
    return block

def dxf_layers(path,profiles):
    doc=ezdxf.new('R2010',units=4)
    doc.header['$MEASUREMENT']=1
    doc.header['$LASTSAVEDBY']=A
    for layer,color,contours in profiles:
        doc.layers.add(layer,color=color)
        for rect in contours:
            doc.modelspace().add_lwpolyline(outline(rect),format='xyb',close=True,dxfattribs={'layer':layer})
    doc.saveas(path)

def foam():
    pieces=[]
    cuts=[('EDGE',7,[EDGE]),('HANDLE',3,[GRIP])]
    for name,low,high,tools in [
        ('01_BACK24_3',0,3,[('OPEN_BACK',1,DOWN),('FLOOR_1',4,[offset(r,-BI) for r in DOWN])]),
        ('02_CORE_7',3,MID,[]),
        ('03_FRONT16_8',MID,T,[('OPEN_FRONT',1,UP),('FLOOR_8',4,[offset(r,-INSET) for r in UP])])]:
        layer=blank(low,high)
        pieces.append(layer)
        dxf_layers(EVA/(name+'.dxf'),cuts+tools)
        write_step(EVA/(name+'.step'),layer)
    write_step(CAD/(NAME+'_EVA.step'),*pieces)

def midpoints(values):
    return [(a+b)/2 for a,b in zip(values,values[1:])]

def split(part,name,columns,rows,flip=0,drop=0):
    write_stl(FULL/(name+'.stl'),part,flip,drop)
    ys=[0,*rows,H]
    xs=[0,*columns,W]
    for row,(a,b) in enumerate(zip(ys,ys[1:]),1):
        for col,(left,right) in enumerate(zip(xs,xs[1:]),1):
            piece=section(part,left,a,right,b)
            write_stl(SMALL/f'{name}_{row}{col}.stl',piece,flip,drop)

def samples(split_z):
    # Include both complete pocket profiles on one full-thickness fitting coupon.
    rect=(80,80,110,140,5)
    front=(*rect[:2],*UP[0][2:])
    back=(*rect[:2],*DOWN[0][2:])
    top=cut_pockets(slab(rect,split_z,T),[front])
    bottom=cut_back(slab(rect,0,split_z),[back])
    write_stl(ADD/'Fit_Front.stl',top,drop=split_z)
    write_stl(ADD/'Fit_Back.stl',bottom,turn_at=split_z)

def create():
    foam()
    single=blank()
    write_stl(FDM/(NAME+'.stl'),single)
    write_step(CAD/(NAME+'.step'),single)
    split_z=6
    top,base=blank(split_z,T),blank(0,split_z)
    write_step(CAD/(NAME+'_FDM.step'),top,base)
    split(top,'Front',midpoints(F['col_x']),midpoints(F['row_y']),drop=split_z)
    split(base,'Back',[107,239,335],midpoints(B['row_y']),flip=split_z)
    samples(split_z)

if __name__=='__main__':
    create()
