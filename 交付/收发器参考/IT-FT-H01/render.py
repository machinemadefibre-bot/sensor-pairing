"""Blender 4.5 renderer, 1 scene unit = 100 mm."""
import bpy, os, json, math, sys
from pathlib import Path
from mathutils import Vector, Matrix

here=Path(__file__).resolve().parent
cache=Path(os.environ['H01_MESHES'])
palette,parts=json.loads((cache/'parts.json').read_text())
codes=json.loads((here/'markings.json').read_text())
mm=.01
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
scene.render.engine='CYCLES'
scene.cycles.samples=18
scene.cycles.use_denoising=True
scene.cycles.max_bounces=4
scene.render.resolution_percentage=100
scene.view_settings.look='AgX - Medium High Contrast'
scene.view_settings.exposure=-.4
prefs=bpy.context.preferences.addons['cycles'].preferences
prefs.compute_device_type='OPTIX'
prefs.refresh_devices()
for d in prefs.devices:
    d.use=d.type=='OPTIX'
    if d.use:
        scene.cycles.device='GPU'

def link(name,data):
    obj=bpy.data.objects.new(name,data)
    scene.collection.objects.link(obj)
    return obj

def mat(name,rgb,metal=0,rough=.48,grain=0):
    m=bpy.data.materials.new(name)
    m.use_nodes=True
    nodes=m.node_tree.nodes
    shader=nodes.get('Principled BSDF')
    shader.inputs['Base Color'].default_value=(*rgb,1)
    shader.inputs['Roughness'].default_value=rough
    shader.inputs['Metallic'].default_value=metal
    if grain:
        nt=m.node_tree
        bump=nodes.new('ShaderNodeBump')
        noise=nodes.new('ShaderNodeTexNoise')
        noise.inputs['Scale'].default_value=grain
        bump.inputs['Strength'].default_value=.28
        bump.inputs['Distance'].default_value=.00065
        nt.links.new(nodes.new('ShaderNodeTexCoord').outputs['Object'],noise.inputs['Vector'])
        nt.links.new(noise.outputs['Fac'],bump.inputs['Height'])
        nt.links.new(bump.outputs['Normal'],shader.inputs['Normal'])
    return m

mats={}
for key,rgb in palette.items():
    color=[(v/255)**2.2 for v in bytes.fromhex(rgb)]
    metal=.86 if key in ('steel','gold','contact') else .26 if key=='coat' else 0
    rough=.25 if metal>.6 or key in ('red','amber','green') else .53
    mats[key]=mat(key,color,metal,rough,490 if key in ('coat','polymer') else 0)
mats['print']=mat('print',(.63,.67,.69))
def mesh(filename,material):
    bpy.ops.wm.stl_import(filepath=str(filename),global_scale=mm,use_scene_unit=False)
    o=bpy.context.object
    o.data.materials.append(material)
    for p in o.data.polygons:
        p.use_smooth=True
    o.data.set_sharp_from_angle(angle=.53)
    return o

for name,key,file in parts:
    mesh(cache/file,mats[key]).name=name

# Printing coordinates, local y upwards on each panel.
def frame(face):
    x,y,z=Vector((1,0,0)),Vector((0,1,0)),Vector((0,0,1))
    return {'front':(x,z,-y,61),'back':(-x,z,y,61),'side':(-y,z,-x,57.5),
            'lid':(x,y,z,32),'rail':(y,z,x,60.)}[face]

def plane(face,x,y,gap):
    u,v,n,t=frame(face)
    return (u*x+v*y+n*(t+gap))*mm

def fill(face,name,paths,key,gap):
    verts=[]
    faces=[]
    for path in paths:
        i=len(verts)
        verts.extend(plane(face,x,y,gap) for x,y in path)
        faces.append(tuple(range(i,len(verts))))
    data=bpy.data.meshes.new(name)
    data.from_pydata(verts,[],faces)
    data.materials.append(mats[key])
    return link(name,data)

def rect(x,y,w,h):
    return [(x,y),(x+w,y),(x+w,y+h),(x,y+h)]

def chint(face,x,y,w,gap):
    # Glyph outlines from the white lid mark. The broken I meets the H.
    glyphs=[
       [(19,14),(14,14),(14,16),(6,16),(5,15),(5,5),(6,4),(14,4),(14,6),(19,6),(19,4),(16,0),(4,0),(0,4),(0,16),(4,20),(16,20),(19,16)],
       rect(21,0,5,20),rect(26,8,10,4),rect(36,0,5,20),
       rect(41,8,6,4),rect(42,0,5,8),rect(42,15,5,5),
       [(49,0),(49,20),(54,20),(65,8),(65,20),(70,20),(70,0),(65,0),(54,12),(54,0)],
       rect(71,15,20,5),rect(78.5,0,5,15)]
    fill(face,'CHINT', [[(x+(a-45.5)*w/91,y+(b-10)*w/91) for a,b in p] for p in glyphs],'white',gap)

fonts={}
def text(face,msg,x,y,w,h,gap=.025,key='white',font='arial.ttf'):
    if font not in fonts:
        fonts[font]=bpy.data.fonts.load(str(Path('C:/Windows/Fonts')/font))
    data=bpy.data.curves.new(msg,'FONT')
    data.body=msg
    data.font=fonts[font]
    data.resolution_u=5
    o=link(msg,data)
    data.materials.append(mats[key])
    bpy.context.view_layer.objects.active=o
    o.select_set(True)
    bpy.ops.object.convert(target='MESH')
    o.select_set(False)
    coords=[v.co.copy() for v in o.data.vertices]
    xmin,xmax=min(p.x for p in coords),max(p.x for p in coords)
    ymin,ymax=min(p.y for p in coords),max(p.y for p in coords)
    for v,p in zip(o.data.vertices,coords):
        v.co=plane(face,x+w*((p.x-xmin)/(xmax-xmin)-.5),y+h*((p.y-ymin)/(ymax-ymin)-.5),gap)
    o.data.update()

bpy.ops.object.select_all(action='DESELECT')
chint('lid',-39,48.5,21,.025)
for i in range(4):
    text('back',f'ANT{4-i}',-30+20*i,15.3,10.7,3.1)
for i,ch in enumerate("A BA B"):
    px=-36+(i-2.5)*4.05
    if ch==' ':
        fill('front','Ground',[rect(px-.15,10.85,.3,1.4),rect(px-1.2,10.55,2.4,.29),rect(px-.85,10,.17*10,.29),rect(px-.46,9.45,.92,.29)],'white',.025)
    else:
        text('front',ch,px,11,2.05,2.35)
text('front','RS485',-36,7,8.5,2.2)
text('front','V-   V+',-15,11,8,2.3)
text('front','DC 10-36V',-15,7,13,2.28)
text('front','ANT',40,12,5.3,2.14)
def side(*args,**kw):
    text('side',*args,**kw)
side('Manual',-51,27.4,8.9,1.95)
side('Add.',-35,27.4,5,1.95)
for i in range(4):
    side(str(i+1),-38.81+2.54*i,16.2,1.02,1.39)
side('ON ↓',-37,14.4,4.1,1.16,font='ARIALUNI.TTF')
for i in range(3):
    side(f'L{i+1}',-23.5+i*4.4,13.6,2.6,1.83)
side('Type-C',-5,19.7,8.3,2.1)
chint('side',7.4,26.65,12.6,.21)
side('IT-FT-H01(分体收发器)',36.9,26.65,40.1,3.25,.21,'print','msyhbd.ttc')
side('工作频段: 920.5-924.5MHz',16.5,21.55,30.7,2.35,.21,'print','msyh.ttc')
side('发射频率: ≤2W(e.r.p.)',14,17.55,25.7,2.35,.21,'print','msyh.ttc')
side('出厂日期:',6.75,13.55,11.2,2.35,.21,'print','msyh.ttc')
side('防护等级: IP41',46.9,21.55,18.65,2.35,.21,'print','msyh.ttc')
side('通信接口: RS485',46.9,17.55,18.65,2.35,.21,'print','msyh.ttc')
side('DC供电: 10-36V',46.9,13.55,18.65,2.35,.21,'print','msyh.ttc')
side('浙江曜泰数智科技有限公司',18.6,5.3,34.7,2.14,.21,'print','msyhbd.ttc')
fill('side','Rules',[rect(1.1,24.1,55.6,.13),rect(1.1,7.56,35.3,.11),rect(13,11.65,13.75,3.75)],'print',.21)
def line(x,y,u,v,width):
    a,b=-(v-y),u-x
    m=width/(2*math.hypot(a,b))
    a,b=a*m,b*m
    return [(x-a,y-b),(u-a,v-b),(u+a,v+b),(x+a,y+b)]
fill('side','Warning',[line(48,3.6,55,3.6,.36),line(55,3.6,51.5,9.7,.36),line(51.5,9.7,48,3.6,.36)],'print',.23)
side('!',51.5,5.92,.6,3,.23,'print')
side('e',42,6.8,3.1,2.82,.23,'print','arialbd.ttf')
circle=[(42+3*math.cos(i*math.pi/36),6.8+3*math.sin(i*math.pi/36)) for i in range(73)]
fill('side','Circular mark',[line(*circle[i],*circle[i+1],.79) for i in range(72) if i%36>2]+[[(44.03,6.56),(45.96,6.56),(45,7.6)],[(38.04,7),(39.96,7),(39,6)]],'print',.23)
side('20261009',19.85,13.55,10.7,1.68,.235,'black')
side('321000032610090278',-44,6.63,21.1,1.66,.152,'black')
side('SN:300001078',-44,4.1,13.5,1.6,.152,'black')
for name,rows,x,y,w,h,gap,key in [('Manual',codes['manual'],-55.5,26,9,9,.035,'white'),('Code128',[codes['serial']],-54.55,10.75,21.1,2.36,.15,'black')]:
    dx,dy=w/len(rows[0]),h/len(rows)
    fill('side',name,[rect(x+i*dx,y-(j+1)*dy,dx,dy) for j,row in enumerate(rows) for i,cell in enumerate(row) if cell=='0'],key,gap)

if '--tray' not in sys.argv:
    for ob in scene.objects:
        ob.scale*=.1
    bpy.ops.export_scene.gltf(filepath=str(here/'IT-FT-H01.glb'),export_format='GLB',export_yup=True,export_cameras=False)
    for ob in scene.objects:
        ob.scale*=10
device=list(scene.objects)
scene.world=bpy.data.worlds.new('Studio')
scene.world.use_nodes=True
scene.world.node_tree.nodes['Background'].inputs['Color'].default_value=(.62,.65,.71,1)
scene.world.node_tree.nodes['Background'].inputs['Strength'].default_value=.52
def light(pos,power,w,h,color):
    data=bpy.data.lights.new('Softbox','AREA')
    data.energy=power
    data.shape='RECTANGLE'
    data.size=w
    data.size_y=h
    data.color=color
    o=link('Box',data)
    o.location=pos
    o.rotation_euler=(-Vector(pos)).to_track_quat('-Z','Y').to_euler()

light((-3,-2.8,4),345,4,3,(1,.966,.89))
light((1.5,4.3,3.9),620,4.6,1.6,(.9,.945,1))
light((3,-2,3),210,2.3,3.1,(.95,.98,1))
bpy.ops.mesh.primitive_plane_add(size=100,location=(0,0,-.0151))
floor=bpy.context.object
floor.data.materials.append(mat('Paper',(.66,.68,.72),rough=.77))
cam=link('Camera',bpy.data.cameras.new('Lens'))
scene.camera=cam
cam.data.type='ORTHO'
def shot(filename,size,scale,tilt,yaw,at=(0,0,.16)):
    scene.render.resolution_x,scene.render.resolution_y=size
    cam.data.ortho_scale=scale
    cam.rotation_euler=(math.radians(tilt),0,math.radians(yaw))
    cam.location=Vector(at)+cam.rotation_euler.to_matrix()@Vector((0,0,10))
    scene.render.filepath=str(here/(filename+'.png'))
    bpy.ops.render.render(write_still=True)
if '--tray' not in sys.argv:
    shot('收发器',(1920,1550),2.04,55,-52)
    shot('铭牌与拨码',(2200,730),1.37,88,-90)
    shot('天线与卡扣',(1920,1380),2.04,61,147)
