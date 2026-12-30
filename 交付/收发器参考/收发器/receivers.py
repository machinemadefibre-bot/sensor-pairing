"""Blender 4.5 • build three interchangeable receivers and a scale comparison."""
from pathlib import Path
import bpy, math
from mathutils import Vector, Matrix

out=Path(__file__).resolve().parent
bpy.ops.wm.read_factory_settings(use_empty=True)
sc=bpy.context.scene
unit=.001

def material(name,rgb,rough=.46,metal=0,glow=0):
    m=bpy.data.materials.new(name)
    m.use_nodes=True
    p=m.node_tree.nodes.get("Principled BSDF").inputs
    p["Base Color"].default_value=(*rgb,1)
    p["Metallic"].default_value=metal
    p["Roughness"].default_value=rough
    if glow:
        p["Emission Color"].default_value=(*rgb,1)
        p["Emission Strength"].default_value=glow
    return m

plastic=material('Case',(.048,.057,.069))
trim=material('Graphite',(.085,.091,.102),.43,.2)
rubber=material('Gasket',(.008,.009,.012),.7)
dark=material('Inset',(.003,.004,.006),.55)
glass=material('Glass',(.007,.011,.017),.2,.22)
lcd=material('LCD',(.005,.014,.028),.25,.1)
grey=material('Key',(.41,.44,.46),.38,.28)
white=material('Silk',(.88,.89,.91))
blue=material('Bus',(.018,.29,.65),glow=.6)
cyan=material('Wire',(.11,.66,.82),glow=.5)
red=material('Point',(.83,.078,.049),glow=.4)
ink=material('Ink',(.0005,)*3,.85)
ink.node_tree.nodes.get('Principled BSDF').inputs['Specular IOR Level'].default_value=.01
font=bpy.data.fonts.load("C:/Windows/Fonts/arial.ttf")
qr=(out/'AH01.qr').read_text().splitlines()

def box(name,x,y,z,w,d,h,m,b=0):
    bpy.ops.mesh.primitive_cube_add(size=1,location=(x*unit,y*unit,z*unit))
    obj=bpy.context.object
    obj.name=name
    obj.dimensions=(w*unit,d*unit,h*unit)
    bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
    obj.data.materials.append(m)
    if b:
        bevel=obj.modifiers.new("Edge","BEVEL")
        bevel.width=b*unit
        bevel.segments=5
        bevel.harden_normals=True
        bpy.ops.object.modifier_apply(modifier=bevel.name)
        normals=obj.modifiers.new("Normals","WEIGHTED_NORMAL")
        bpy.ops.object.modifier_apply(modifier=normals.name)
    return obj

def label(text,x,y,z,h,m=white):
    bpy.ops.object.text_add(location=(x*unit,y*unit,z*unit))
    o=bpy.context.object
    o.name=text
    o.data.body=text
    o.data.font=font
    o.data.align_x='CENTER'
    o.data.align_y='CENTER'
    o.data.materials.append(m)
    bpy.ops.object.convert(target='MESH')
    o.scale*=h*unit/o.dimensions.y

def mark(x,y,z):
    box("AH01",x,y,z+.046,14,14,.092,white,.04)
    pitch=10/len(qr)
    verts=[];faces=[]
    for j,row in enumerate(qr):
        for i,t in enumerate(row):
            if t=='1':
                faces.append(tuple(range(len(verts),len(verts)+4)))
                for u,v in [(0,0),(1,0),(1,1),(0,1)]:
                    verts.append(((x-5+(i+u)*pitch)*unit,(y+5-(j+1-v)*pitch)*unit,(z+.105)*unit))
    me=bpy.data.meshes.new("Print")
    me.from_pydata(verts,[],faces)
    me.materials.append(ink)
    sc.collection.objects.link(bpy.data.objects.new('YT|GW|FEED9001',me))

def receiver(w,h,d,bw,bh,meter):
    rim=14 if meter else 17
    base=d-rim
    box('Cabinet',0,0,(base-2)/2,bw-3,bh-3,base-2,plastic,1.1)
    for sign in (-1,1):
        for row in (-1,1):
            for i in range(10):
                z=(base-4)*(.23+.055*i)
                box('Louvre',sign*(bw/2-1.39),row*bh*.215,z,.33,bh*.26,1.8,dark,.13)
                box('Lip',sign*(bw/2-1.18),row*bh*.215,z+1.26,.72,bh*.26,.78,trim,.26)
        for i in range(7):
            box('Rib',(-3+i)*bw/9,sign*(bh/2-1),base*.54,1.3,1.4,base*.68,plastic,.34)
    box('Seal',0,0,base-1,bw,bh,2,rubber,.72)
    box('Edge',0,0,base+2,w,h,4,rubber,1.25)
    box('Face',0,0,d-(rim-4)/2-1.2,w,h,rim-4-2.4,trim,2.1)
    box('Fascia',0,0,d-2.72,w-6,h-6,3,plastic,1.38)
    if meter:
        box('Bezel',0,9,d-1.125,97,78,.65,rubber,.25)
        box('Glass',0,9,d-.62,95,76,.38,glass,.15)
        box('Display',0,9,d-.38,77,62,.12,lcd)
        for i,reading in enumerate(('25.0','220.1','3.0')):
            label(reading,-18,26-i*13,d-.25,5.4)
            label(('°C','V','A')[i],19,26-i*13,d-.25,2.4,grey)
        for i,s in enumerate(('ESC','<','>','OK')):
            x=-32.25+i*21.5
            box('Socket',x,-40,d-1.09,20.8,9,.51,rubber,.23)
            box('Key',x,-40,d-.48,19.2,7.7,.86,grey,.39)
            label(s,x,-40,d,2.5,dark)
        mark(0,0,d-.32)
    else:
        box('Bezel',0,0,d-1.085,171,111,.69,rubber,.31)
        box('Display',0,0,d-.52,168,108,.44,glass,.18)
        box('LCD',0,0,d-.25,130,88,.16,lcd)
        for i in range(5):
            box('Menu',-74,33-16*i,d-.24,5,5,.15,trim)
            box('Icon',-74,33-16*i,d-.12,2,1,.1,white)
        box('Banner',0,36,d-.14,129,10,.08,blue)
        label('AH01',-49,36,d-.06,4)
        for i,x in enumerate((-14,8.5,31)):
            label('ABC'[i],x,25,d-.03,3.5)
            box('Line',x,4,d-.14,1,31,.08,cyan)
            box('Sensor',x,12,d-.08,8,5,.04,red if i==0 else blue)
            box('Readout',x,-22,d-.14,21,12,.08,blue)
            label(('25.0','25.1','25.2')[i],x,-22,d,2.7)
        box('Bus',8.5,19,d-.09,49,1,.04,cyan)
        mark(0,0,d-.16)

def product(model):
    bpy.ops.object.select_all(action='DESELECT')
    before=set(sc.objects)
    if model=='IT-FT-H01':
        bpy.ops.import_scene.gltf(filepath=str(out.parent/model/(model+'.glb')))
        mark(0,0,32)
        # Rest the cover on the rail strip and the opposing edge.
        tilt=Matrix.Rotation(math.atan(1.5/105),4,'Y')
        for o in set(sc.objects)-before:
            if o.parent is None:
                o.matrix_world=tilt @ o.matrix_world
    elif model=='IT-PX-H03':
        receiver(203,149,90.5,193,139,False)
    else:
        receiver(120,120,153,114,114,True)
    bpy.context.view_layer.update()
    objs=set(sc.objects)-before
    coords=[o.matrix_world@Vector(v) for o in objs if o.type=='MESH' for v in o.bound_box]
    low,high=[Vector([f(v[i] for v in coords) for i in range(3)]) for f in (min,max)]
    offset=-(low+high)/2
    offset.z=-low.z
    bpy.ops.object.select_all(action='DESELECT')
    for o in objs:
        o.select_set(True)
        if o.parent is None:
            o.location+=offset
    bpy.context.view_layer.update()
    print(model, 'XYZ (mm)', tuple(round(v*1000,3) for v in high-low))
    bpy.ops.export_scene.gltf(filepath=str(out/(model+'.glb')),use_selection=True,export_format='GLB',export_yup=True,export_cameras=False)
    return [o for o in objs if o.parent is None]

for model,x in [('IT-FT-H01',-191),('IT-PX-H03',0),('IT-DB-H04',188)]:
    for obj in product(model):
        obj.location.x+=x*unit

def light(pos,power,size):
    bpy.ops.object.light_add(type='AREA',location=pos)
    o=bpy.context.object
    o.data.energy=power
    o.data.size=size
    o.rotation_euler=(-Vector(pos)).to_track_quat('-Z','Y').to_euler()

bpy.ops.mesh.primitive_plane_add(size=15,location=(0,0,-.00001))
bpy.context.object.data.materials.append(material('Table',(.56,.58,.61)))
sc.world=bpy.data.worlds.new('Studio')
sc.world.use_nodes=True
sc.world.node_tree.nodes['Background'].inputs['Strength'].default_value=.65
sc.world.node_tree.nodes['Background'].inputs['Color'].default_value=(.78,.81,.84,1)
light((-.4,-.4,.65),6,.55)
light((.11,.35,.4),3,.35)
light((.55,-.25,.28),2.8,.5)
bpy.ops.object.camera_add()
sc.camera=cam=bpy.context.object
cam.data.type='ORTHO'
cam.data.ortho_scale=.61
cam.rotation_euler=(math.radians(33),0,math.radians(11))
cam.location=Vector((0,0,.052))+cam.rotation_euler.to_matrix()@Vector((0,0,1))
sc.render.engine='CYCLES'
sc.cycles.samples=12
sc.cycles.use_denoising=True
prefs=bpy.context.preferences.addons['cycles'].preferences
prefs.compute_device_type='OPTIX'
prefs.refresh_devices()
for d in prefs.devices:
    d.use=d.type=='OPTIX'
    if d.use:
        sc.cycles.device='GPU'
sc.view_settings.look='AgX - Medium High Contrast'
sc.render.resolution_x=3900
sc.render.resolution_y=1720
sc.render.resolution_percentage=100
sc.render.filepath=str(out/'三款收发器.png')
bpy.ops.render.render(write_still=True)
