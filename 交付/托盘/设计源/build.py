"""Parametric 12P_V1 tray. Run with Python 3.12, see requirements.txt."""
from pathlib import Path
import json
from math import pi,tan,sqrt
from tempfile import TemporaryDirectory
from getpass import getuser

from OCP.BRepLib import BRepLib
from OCP.BRepAlgoAPI import BRepAlgoAPI_Cut
from OCP.BRepBuilderAPI import BRepBuilderAPI_Sewing, BRepBuilderAPI_MakeSolid
from OCP.BRepPrimAPI import BRepPrimAPI_MakeRevol
from OCP.gp import gp_Elips, gp_Ax2, gp_Pnt, gp_Vec, gp_Trsf, gp_Ax1, gp_Dir
from OCP.GC import GC_MakeArcOfCircle
from OCP.BRepBuilderAPI import (BRepBuilderAPI_MakeEdge, BRepBuilderAPI_MakeWire,
                                 BRepBuilderAPI_MakeFace, BRepBuilderAPI_Transform)
from OCP.BRepPrimAPI import BRepPrimAPI_MakePrism
from OCP.BRepAlgoAPI import BRepAlgoAPI_Fuse, BRepAlgoAPI_Common
from OCP.BRepAdaptor import BRepAdaptor_Curve
from OCP.BRepFilletAPI import BRepFilletAPI_MakeChamfer, BRepFilletAPI_MakeFillet
from OCP.TopExp import TopExp_Explorer
from OCP.TopAbs import TopAbs_EDGE
from OCP.TopoDS import TopoDS
from OCP.collections import List_TopoDS_Shape
from OCP.ShapeUpgrade import ShapeUpgrade_UnifySameDomain
from OCP.BRepMesh import BRepMesh_IncrementalMesh
from OCP.StlAPI import StlAPI_Writer
from OCP.STEPControl import STEPControl_Writer, STEPControl_AsIs
import ezdxf

ROOT = Path(__file__).resolve().parent.parent
src = json.loads((ROOT/'layout.json').read_text(encoding='utf-8'))
W,H,T = (src[k] for k in ('width_mm','height_mm','thickness_mm'))
BASE,SKIN,RIB = (src[k] for k in ('base','skin','rib'))
A = getuser()
MID = T - src['pocket_depth_mm']
EDGE = W/2,H/2,W,H,src['corner_r']
GRIP = tuple(src['handle'])
INSET = src['pocket_inset_mm']
DEPTH = src['pocket_depth_mm']
UP = [(p['x'],p['y'],*src['slot_wh'],src['slot_r']) for p in src['slots']]
WALL = src['fdm_base_wall']
RIM = [(EDGE,src['fdm_edge_r'])]
FRONT = RIM+[(GRIP,src['fdm_handle_front_r'])]
BACK = RIM+[(GRIP,src['fdm_handle_back_r'])]
X1, X2 = [(a+b)/2 for a,b in zip(src['col_x'], src['col_x'][1:])]
# Stagger all seam lines between the two printable layers.
PITCH_Y = [(a+b)/2 for a,b in zip(src['row_y'],src['row_y'][1:])]
TOP_Y = [v+4 for v in PITCH_Y]
BASE_Y = [v-4 for v in PITCH_Y]
TOP_X, BASE_X = [X1,X2], [X1-4,X2+4]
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

def join(first,*parts):
    base,add = List_TopoDS_Shape(),List_TopoDS_Shape()
    base.Append(first)
    for item in parts: add.Append(item)
    op=BRepAlgoAPI_Fuse()
    op.SetArguments(base)
    op.SetTools(add)
    op.Build()
    un=ShapeUpgrade_UnifySameDomain(op.Shape(), True,True,False)
    un.Build()
    return un.Shape()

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
        body=tmp.read_text('ascii').replace("('Author')","('"+A+"')").replace("'Open CASCADE Shape Model'","'12P_V1'").replace("'Open CASCADE'","'"+A+"'")
        path.write_text(body,encoding='utf-8',newline='\n')

def write_stl(path,shape,turn_at=0,drop=0):
    # Top and Base print with their broad smooth faces on the bed.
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
        path.write_bytes((A+' | 12P_V1 | mm').encode('utf-8').ljust(80,b' ')+tmp.read_bytes()[80:])

def dxf(path,rects):
    doc=ezdxf.new('R2010',units=4)
    doc.header['$INSUNITS']=4
    doc.header['$MEASUREMENT']=1
    doc.header['$LASTSAVEDBY']=A
    doc.layers.add('CUT',color=7)
    sp=doc.modelspace()
    for r in rects:
        sp.add_lwpolyline(outline(r),format='xyb',close=True,dxfattribs={'layer':'CUT'})
    doc.saveas(path)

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


def foam():
    pieces = []
    for name,z1,z2,cuts in [('01_ABS_1',0,BASE,[GRIP]),('02_EVA_9',BASE,MID,[GRIP]),
                            ('03_EVA_4',MID,MID+4,[GRIP,*(offset(r,-INSET) for r in UP)]),
                            ('04_EVA_4',MID+4,T,[GRIP,*UP])]:
        layer=slab(EDGE,z1,z2,cuts)
        pieces.append(layer)
        dxf(EVA/(name+'.dxf'),[EDGE,*cuts])
        write_step(EVA/(name+'.step'),layer)
    write_step(CAD/'12P_V1_EVA.step',*pieces)
    for n,r in [(6,2),(9,3)]:
        h = UP[-1][1]-UP[3*r][1]+UP[0][3]+5
        w = UP[2][0]-UP[0][0]+UP[0][2]+5
        dxf(EVA/f'Mask_{n}.dxf',[(w/2,H-h/2,w,h,4)])

def make_shell():
    face=slab(EDGE,T-SKIN,T,[GRIP])
    def support(rect):
        return slab(rect,MID,T-SKIN)
    rail=[slab(EDGE,MID,T-SKIN,[offset(EDGE,-RIB)]),
          slab(offset(GRIP,2.8),MID,T-SKIN,[GRIP])]
    rail.extend(support(offset(r,RIB)) for r in UP)
    for px in TOP_X:
        rail.append(support((px,H/2,2*RIB,H,0)))
    for py in TOP_Y:
        rail.append(support((W/2,py,W-2*RIB,2*RIB,0)))
    return cut_pockets(round_face(join(face,*rail),T,FRONT,-1),UP)

def make_base():
    # All 12 pockets share a single smooth top face. No ribs break through it.
    bottom = MID-src['lower_skin']
    plate=slab(EDGE,bottom,MID,[GRIP])
    rail=[slab(EDGE,0,bottom,[offset(EDGE,-WALL)]),
          slab(offset(GRIP,2.8),0,bottom,[GRIP])]
    for px in src['col_x']:
        at_handle=abs(px-GRIP[0])<GRIP[2]/2
        depth=GRIP[1]-GRIP[3]/2-2 if at_handle else H-WALL
        rail.append(slab((px,(depth+WALL)/2,RIB,depth-WALL,0),0,bottom))
    for px in BASE_X:
        rail.append(slab((px,H/2,2*RIB,H-2*WALL,0),0,bottom))
    ys=src['row_y']
    for py in [*ys,ys[0]-UP[0][3]/2,*BASE_Y,ys[-1]+UP[-1][3]/2]:
        rail.append(slab((W/2,py,W-2*WALL,2*RIB if py in BASE_Y else RIB,0),0,bottom))
    for px in (GRIP[0]-GRIP[2]/4,GRIP[0]+GRIP[2]/4):
        a,b=GRIP[1]+GRIP[3]/2+2,H-WALL
        rail.append(slab((px,(a+b)/2,2*RIB,b-a,0),0,bottom))
    return round_face(join(plate,*rail),0,BACK)

def split(part,name,columns,rows,flip):
    write_stl(FULL/(name+'.stl'),part,flip)
    limits = [0,*rows,H]
    for row,(a,b) in enumerate(zip(limits,limits[1:]),1):
        xs=[0,*columns,W]
        for col,left,right in zip('ABC',xs,xs[1:]):
            piece=section(part,left,a,right,b)
            write_stl(SMALL/f'{name}_{row}{col}.stl',piece,flip)

def accessories():
    rim=offset(UP[0],-.5)
    lid=join(slab(offset(UP[0],1.5),T,T+1.2),slab(rim,T-3.2,T,[offset(rim,-RIB)]))
    write_stl(ADD/'Mask.stl',lid,T+1.2)
    coupon=offset(UP[0],5)
    rim=[(coupon,src['fdm_edge_r'])]
    mouth=rim
    fit=cut_pockets(slab(coupon,0,T),UP[:1])
    fit=round_face(round_face(fit,0,rim,1),T,mouth)
    write_stl(ADD/'Fit.stl',fit)
    sample=join(slab(coupon,T-SKIN,T),
                slab(offset(UP[0],RIB),MID,T-SKIN),
                slab(coupon,MID,T-SKIN,[offset(coupon,-RIB)]))
    z=MID-src['lower_skin']
    foot=join(slab(coupon,z,MID),slab(coupon,0,z,[offset(coupon,-WALL)]),
              slab((*UP[0][:2],RIB,coupon[3]-2*WALL,0),0,z),
              slab((*UP[0][:2],coupon[2]-2*WALL,RIB,0),0,z))
    write_stl(ADD/'Fit_Top.stl',cut_pockets(round_face(sample,T,mouth,-1),UP[:1]),T)
    write_stl(ADD/'Fit_Base.stl',round_face(foot,0,rim),MID)

def create():
    foam()
    single=cut_pockets(slab(EDGE,0,T,[GRIP]),UP)
    single=round_face(round_face(single,0,BACK,1),T,FRONT)
    write_stl(FDM/'12P_V1.stl',single)
    write_step(CAD/'12P_V1.step',single)
    shell,back=make_shell(),make_base()
    write_step(CAD/'12P_V1_FDM.step',shell,back)
    split(shell,'Top',TOP_X,TOP_Y,T)
    split(back,'Base',BASE_X,BASE_Y,MID)
    accessories()

if __name__=='__main__':
    create()


