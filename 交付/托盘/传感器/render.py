"""Blender 4.5 renderer, 1 scene unit = 100 mm."""
import bpy, os, json, math, sys
from pathlib import Path
from mathutils import Vector, Matrix

here=Path(__file__).resolve().parent
cache=Path(os.environ['TRAY_CACHE'])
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

mats={'white':mat('White',(.8,.8,.8)), 'coat':mat('Ink',(.018,.024,.032))}
def mesh(filename,material):
    bpy.ops.wm.stl_import(filepath=str(filename),global_scale=mm,use_scene_unit=False)
    o=bpy.context.object
    o.data.materials.append(material)
    for p in o.data.polygons:
        p.use_smooth=True
    o.data.set_sharp_from_angle(angle=.53)
    return o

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
tray_file=here.parent/'05 EVA整块加工'/'12P_V1_EVA_CNC.stl'
layout=json.loads((tray_file.parent.parent/'layout.json').read_text(encoding='utf-8'))
tray=mesh(tray_file,mat('EVA',(.042,.052,.053),rough=.81,grain=270))
center=Vector((layout['width_mm']/2,layout['height_mm']/2))
floor_z=layout['floor_z_mm']
tray.location=(-center.x*mm,-center.y*mm,0)
floor.location.z=-.001
panel=json.loads((cache/'panel.json').read_text())
page_w,page_h=panel['page_mm']
silkscreen=mat('Printed stock',(.98,.98,.98),rough=.68)
nt=silkscreen.node_tree
image=nt.nodes.new('ShaderNodeTexImage')
image.image=bpy.data.images.load(str(cache/'labels.png'))
nt.links.new(image.outputs['Color'],nt.nodes.get('Principled BSDF').inputs['Base Color'])
def badge(x,y,w,h):
    vertices=[((x-center.x+u*w/2)*mm,(center.y-y+v*h/2)*mm,18.08*mm)
              for u,v in [(-1,-1),(1,-1),(1,1),(-1,1)]]
    m=bpy.data.meshes.new('Badge')
    m.from_pydata(vertices,[],[(0,1,2,3)])
    m.materials.append(silkscreen)
    layer=m.uv_layers.new()
    for i,(u,v,z) in enumerate(vertices):
        layer.data[i].uv=(.5+u/page_w/mm,.5+v/page_h/mm)
    link('Badge',m)
for x in layout['col_x']:
    badge(x,21,54,9)
badge(119,layout['handle'][1],39,7)
for y in layout['row_y']:
    badge(6,y,7.6,34)
for s in layout['slots']:
    x,y=(layout['handle'][0]+59,layout['handle'][1]) if s['code']=='B4' else (s['x'],s['y']+layout['slot_wh'][1]/2+8)
    badge(x,y,16,5.8)
resin=mat('Grey polymer',(.56,.61,.64),rough=.39,grain=1200)
insert=mat('Recessed insert',(.46,.475,.48),metal=.87,rough=.27)

def hex_sensor():
    """One continuous moulded body with a blind threaded side insert, dimensions in mm."""
    radius,height=15.,16.1
    flat=radius*math.cos(math.pi/6)
    hole_z=9.8
    # Two rings of the same hexagon keep the six flats continuous to the tray floor.
    vertices=[(radius*math.cos(a*math.pi/3),radius*math.sin(a*math.pi/3),z)
              for z in (0,height) for a in range(6)]
    faces=[(5,4,3,2,1,0),(6,7,8,9,10,11)]
    faces.extend((i,(i+1)%6,(i+1)%6+6,i+6) for i in range(6))
    shell=bpy.data.meshes.new('Moulded sensor')
    shell.from_pydata(vertices,[],faces)
    shell.materials.append(resin)
    body=link('Housing',shell)
    bpy.ops.object.select_all(action='DESELECT')
    bpy.context.view_layer.objects.active=body
    bevel=body.modifiers.new('Moulded corners','BEVEL')
    bevel.width=1.32
    bevel.segments=9
    bpy.ops.object.modifier_apply(modifier=bevel.name)
    bpy.ops.mesh.primitive_cylinder_add(vertices=80,radius=2.55,depth=9,
        location=(0,-flat+3.5,hole_z),rotation=(math.pi/2,0,0))
    tool=bpy.context.object
    bpy.context.view_layer.objects.active=body
    bore=body.modifiers.new('Side bore','BOOLEAN')
    bore.operation='DIFFERENCE'
    bore.object=tool
    bpy.ops.object.modifier_apply(modifier=bore.name)
    bpy.data.objects.remove(tool,do_unlink=True)
    lip=body.modifiers.new('Socket edge','BEVEL')
    lip.width=.22
    lip.segments=4
    lip.angle_limit=math.radians(40)
    bpy.ops.object.modifier_apply(modifier=lip.name)
    body.data.shade_smooth()
    body.data.set_sharp_from_angle(angle=.6)
    body.modifiers.new('Face','WEIGHTED_NORMAL')
    # The metal insert sits behind the plastic lip. A single helical groove runs inside it.
    steps=72
    rings=[(2.54,7.9),(2.54,.52),(2.43,.39),(2.06,.39),(1.88,.57)]
    rings.extend((None,.62+j*.05) for j in range(137))
    rings.append((1.9,7.9))
    v=[]
    f=[]
    for r,depth in rings:
        for k in range(steps):
            angle=k*math.tau/steps
            phase=(depth/.7-k/steps)%1
            distance=r if r is not None else 1.62+.59*abs(phase-.5)
            v.append((distance*math.cos(angle),depth-flat,hole_z+distance*math.sin(angle)))
    for j in range(len(rings)):
        u=j*steps
        w=((j+1)%len(rings))*steps
        for k in range(steps):
            m=(k+1)%steps
            f.append((u+k,u+m,w+m,w+k))
    socket=bpy.data.meshes.new('Threaded insert')
    socket.from_pydata(v,[],f)
    socket.materials.append(insert)
    socket.shade_smooth()
    socket.set_sharp_from_angle(angle=.6)
    return body,link('Socket',socket)

def rounded_shell(obj,r):
    bpy.context.view_layer.objects.active=obj
    bevel=obj.modifiers.new('Rounded perimeter','BEVEL')
    bevel.width=r
    bevel.segments=6
    bpy.ops.object.modifier_apply(modifier=bevel.name)
    obj.data.shade_smooth()
    obj.data.set_sharp_from_angle(angle=.65)
    obj.modifiers.new('Face','WEIGHTED_NORMAL')

def washer_sensor():
    # Local x spans the printed case, +y follows the lug to the eye.
    verts=[(x,y,z) for z in (0,10.5)
           for x,y in ((-16,-20),(16,-20),(16,-2),(-16,-2))]
    faces=[(3,2,1,0),(4,5,6,7)]
    faces.extend((i,(i+1)%4,(i+1)%4+4,i+4) for i in range(4))
    case=bpy.data.meshes.new('Rectangular case')
    case.from_pydata(verts,[],faces)
    case.materials.append(resin)
    body=link('Insulation',case)
    rounded_shell(body,1.)
    outline=[(-8,-2),(8,-2),(8,.7),(10,2.1)]
    outline.extend((10*math.cos(j*math.pi/72),10+10*math.sin(j*math.pi/72)) for j in range(73))
    outline.extend([(-10,2.1),(-8,.7)])
    n=len(outline)
    verts=[(x,y,z) for z in (4.4,6.1) for x,y in outline]
    faces=[tuple(reversed(range(n))),tuple(range(n,2*n))]
    faces.extend((j,(j+1)%n,(j+1)%n+n,j+n) for j in range(n))
    eye=bpy.data.meshes.new('Eye and shoulders')
    eye.from_pydata(verts,[],faces)
    eye.materials.append(mat('Tinned contact',(.57,.61,.65),metal=.86,rough=.33))
    tab=link('Lug',eye)
    bpy.ops.mesh.primitive_cylinder_add(vertices=96,radius=5,depth=4,location=(0,10,5.25))
    punch=bpy.context.object
    bpy.context.view_layer.objects.active=tab
    bore=tab.modifiers.new('Mounting hole','BOOLEAN')
    bore.operation='DIFFERENCE'
    bore.object=punch
    bpy.ops.object.modifier_apply(modifier=bore.name)
    bpy.data.objects.remove(punch,do_unlink=True)
    rounded_shell(tab,.19)
    return body,tab

def marked(parts,x,y,z,serial):
    before=set(scene.objects)
    chint('lid',x,y+1.4,13,z-32+.025)
    text('lid',serial,x,y-1.95,10,1.75,z-32+.025,'coat','arialbd.ttf')
    ink=list(set(scene.objects)-before)
    for ob in ink:
        ob.data.materials[0]=mats['coat']
        ob.data.transform(Matrix.Scale(1/mm,4))
    return [*parts,*ink]

def asset(parts,name):
    bpy.ops.object.select_all(action='DESELECT')
    for part in parts:
        part.scale=(.001,)*3
        part.select_set(True)
    bpy.ops.export_scene.gltf(filepath=str(library/(name+'.glb')),export_format='GLB',
                              use_selection=True,export_yup=True)
    bpy.ops.object.select_all(action='DESELECT')

graphite=mat('Reinforced polyamide',(.036,.045,.051),rough=.44,grain=460)
seal=mat('Gasket',(.012,.014,.016),rough=.56)
silver=mat('Passivated steel',(.62,.66,.69),metal=.84,rough=.33)
film=mat('Flexible laminate',(.78,.8,.82),rough=.38)
stock=mat('Adhesive paper',(.99,.99,.99),rough=.83)
carbon=mat('Carbon black',(.002,.002,.002),rough=.82)
for m in (stock,carbon):
    m.node_tree.nodes['Principled BSDF'].inputs['Specular IOR Level'].default_value=.018
def prism(name,material,outline,z0,z1,r=0):
    n=len(outline)
    vs=[(x,y,z) for z in (z0,z1) for x,y in outline]
    fs=[tuple(reversed(range(n))),tuple(range(n,n*2))]
    fs.extend((i,(i+1)%n,(i+1)%n+n,i+n) for i in range(n))
    m=bpy.data.meshes.new(name)
    m.from_pydata(vs,[],fs)
    m.materials.append(material)
    ob=link(name,m)
    if r:
        rounded_shell(ob,r)
    return ob

def block(name,material,x,y,z,w,h,d,r):
    return prism(name,material,rect(x-w/2,y-h/2,w,h),z,z+d,r)

def disk(name,material,x,y,z,r,d):
    outline=[(x+r*math.cos(j*math.tau/48),y+r*math.sin(j*math.tau/48)) for j in range(48)]
    return prism(name,material,outline,z,z+d,min(.11,d*.3))

def clip():
    parts=[block('Clip cover',resin,0,0,17.1,32.2,17.2,8.8,1.12),
           block('Seal',seal,0,0,16.3,30,15,.8,.22),
           block('Jaw carrier',graphite,0,0,15.1,27,13,1.2,.28)]
    for sign in (-1,1):
        parts.append(block('Spring',silver,sign*5.9,0,.8,1.1,8.4,14.3,.16))
        parts.append(block('Hook',silver,sign*5.1,0,0,2.7,8.4,.8,.15))
        parts.append(block('Clip end',insert,sign*11,-7.91,17.25,4.2,1.35,2,.22))
    flip=Matrix.Translation((0,0,25.9)) @ Matrix.Rotation(math.pi,4,'X')
    for part in parts:
        part.data.transform(flip)
    return parts

def collar():
    # Two hinged shells, measured bore diameter 42.4, estimated envelope Ø80.
    parts=[]
    for k in (0,1):
        for label,material,ri,ro,gap,z0,z1,rad in (
            ('Insulating core',resin,21.2,40,.22,0,8.4,.31),
            ('Face plate',graphite,21.85,39.5,1.6,8.4,9.6,.17)):
            # Preserve the circular inner bore up to each of the split lines.
            def split(r):
                start=math.asin(gap/r)
                return [(r*math.cos(a),r*math.sin(a)) for a in
                        [k*math.pi+start+(math.pi-2*start)*j/128 for j in range(129)]]
            parts.append(prism(label,material,split(ro)+list(reversed(split(ri))),z0,z1,rad))
    parts += [block('Hinge strap',resin,-30.7,0,8.4,16.6,3.15,1.05,.21),
              disk('Hinge pin',insert,-30.7,0,9.45,1.48,.54)]
    for side in (-1,1):
        for x,y in ((-30,7.7),(30,7.7),(20,24)):
            parts.append(disk('Screw collar',insert,x,y*side,9.6,1.7,.29))
            parts.append(disk('Screw head',silver,x,y*side,9.89,1.24,.16))
            parts.append(block('Slot',seal,x,y*side,10.05,1.48,.29,.015,0))
    return parts

def flexible():
    return [block('Back film',resin,0,0,0,107.8,15.8,.27,.11),
            block('Flexible tag',film,0,0,.27,108,16,1.23,.34)]

def symbol(index,x,y,z,size=14,ink=10):
    payload,rows=panel['symbols'][index]
    layer=block('Code backing',stock,x,y,z,size,size,.07,.02)
    pitch=ink/len(rows)
    verts,faces=[],[]
    for j,row in enumerate(rows):
        i=0
        while i<len(row):
            if row[i]=='0':
                i+=1
                continue
            end=row.find('0',i)
            if end<0:
                end=len(row)
            n=len(verts)
            verts.extend((u,v,z+.078) for u,v in rect(x-ink/2+i*pitch,y+ink/2-(j+1)*pitch,(end-i)*pitch,pitch))
            faces.append((n,n+1,n+2,n+3))
            i=end
    m=bpy.data.meshes.new(payload)
    m.from_pydata(verts,[],faces)
    m.materials.append(carbon)
    return [layer,link(payload,m)]

def place(parts,x,y,z,angle=0):
    origin=Matrix.Translation(((x-center.x)*mm,(center.y-y)*mm,z*mm))
    transform=origin @ Matrix.Rotation(angle,4,'Z') @ Matrix.Scale(mm,4)
    for ob in parts:
        ob.matrix_world=transform

for index,(key,marker) in enumerate(layout['corner_tags'].items(),len(layout['slots'])):
    tag=symbol(index,0,0,18.02,26,20)
    before=set(scene.objects)
    for name,cy in ((key,11.47),(panel['symbols'][index][0].split(':',3)[-1],-11.47)):
        text('lid',name,0,cy,len(name)*1.35,1.79,18.1-32,'coat','arialbd.ttf')
    for ob in set(scene.objects)-before:
        ob.data.transform(Matrix.Scale(1/mm,4))
        tag.append(ob)
    place(tag,marker['x'],marker['y'],0)
def bent_washer():
    body,tab=washer_sensor()
    tab.data.transform(Matrix.Translation((0,.85,8.10)) @ Matrix.Rotation(math.pi/2,4,'X') @ Matrix.Translation((0,0,-5.25)))
    elbow=block('Fold',tab.data.materials[0],0,-1,4.4,16,2,1.7,.18)

    bend=[(0,6.1),(0,4.4)]+[(1.7*math.sin(t*math.pi/32),6.1-1.7*math.cos(t*math.pi/32)) for t in range(1,17)]
    corner=prism('Bend',tab.data.materials[0],bend,-7.8,7.8)
    corner.data.transform(Matrix.Rotation(math.tau/3,4,Vector((1,1,1))))
    for ob in (body,tab,elbow,corner):
        ob.data.transform(Matrix.Translation((0,9.15,0)))
    return [body,tab,elbow,corner]

library=here
# Coordinates in the local frame of each housing. Barcode faces stay horizontal.
designs=[
    ('六角传感器',hex_sensor,None,(0,0,16.1),0),
    ('垫片传感器',washer_sensor,(-7.6,-11),(7.5,-11,10.5),math.pi/2),
    ('L型垫片传感器',bent_washer,(-7.6,-1.85),(7.5,-1.85,10.5),0),
    ('卡扣传感器',clip,None,(0,0,10.8,10,7),0),
    ('套环传感器',collar,(0,30),(0,-30,9.6),0),
    ('柔性标签',flexible,(-42,0),(44,0,1.5),0)]
def channel(slot):
    radial=math.atan2(slot['x']-center.x,slot['y']-center.y)
    return (radial+math.pi/2)%math.pi-math.pi/2

for i,s in enumerate(layout['slots']):
    name,make,mark,point,angle=designs[i%len(designs)]
    pieces=list(make())
    serial=panel['symbols'][i][0].split('|')[-1]
    if mark:
        pieces=marked(pieces,*mark,point[2],serial)
    pieces.extend(symbol(i,*point))
    if i<len(designs):
        asset(pieces,name)
    for ob in pieces:
        ob.name=s['code']+' '+ob.name
    place(pieces,s['x'],s['y'],floor_z,channel(s) if make is clip else angle)
assembly=[o for o in scene.objects if o.type=='MESH' and o!=floor]
bpy.ops.object.select_all(action='DESELECT')
for ob in assembly:
    ob.select_set(True)
    ob.matrix_world=Matrix.Scale(.1,4)@ob.matrix_world
bpy.ops.export_scene.gltf(filepath=str(here/'五类混排装配.glb'),export_format='GLB',
                          use_selection=True,export_yup=True)
for ob in assembly:
    ob.matrix_world=Matrix.Scale(10,4)@ob.matrix_world
    ob.select_set(False)
scene.cycles.use_denoising=False
scene.cycles.pixel_filter_type='BOX'
scene.cycles.samples=8
shot('装盘俯视',(3800,4400),5.55,0,0,(0,0,.17))
shot('装盘俯视高清',(5700,6600),5.55,0,0,(0,0,.17))
scene.cycles.use_denoising=True
scene.cycles.samples=12
if '--top' not in sys.argv:
    for s,(name,make,mark,point,angle),scale,elevation in zip(layout['slots'],designs,(.57,.68,.82,.64,1.15,1.32),(53,38,50,36,31,28)):
        z=(floor_z+point[2]/2)*mm
        shot(name+'近景',(1600,1200),scale,elevation,math.degrees(channel(s)) if make is clip else -17,
             ((s['x']-center.x)*mm,(center.y-s['y'])*mm,z))

scene.cycles.use_denoising=False
scene.cycles.pixel_filter_type='BOX'
scene.cycles.samples=8
if '--top' not in sys.argv:
    cam.data.type='PERSP'
    cam.data.lens=24
    cam.data.sensor_fit='HORIZONTAL'
    cam.data.sensor_width=math.hypot(24,36)*.6
    cam.rotation_euler=(0,0,0)
    cam.location=Vector((0,0,mm*(layout['thickness_mm']+layout['width_mm']/.95*24/cam.data.sensor_width)))
    scene.render.resolution_x,scene.render.resolution_y=4500,6000
    scene.render.filepath=str(here/'装盘预览.png')
    bpy.ops.render.render(write_still=True)
