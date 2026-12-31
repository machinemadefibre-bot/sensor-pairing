import json, sys, random, math
from pathlib import Path
import numpy as np
import bpy
from mathutils import Vector, Matrix
from bpy_extras.object_utils import world_to_camera_view

cfg=json.loads(Path(sys.argv[sys.argv.index("--")+1]).read_text("utf-8-sig"))
layout=json.loads(Path(cfg["layout"]).read_text("utf-8-sig"))
layout.update(layout[cfg["face"]])
out=Path(cfg["output"])
out.mkdir(parents=True,exist_ok=True)
rng=random.Random(cfg["seed"])
bpy.ops.wm.read_factory_settings(use_empty=True)
s=bpy.context.scene


s.render.engine="CYCLES"

def select_gpu():
    prefs=bpy.context.preferences.addons["cycles"].preferences
    found=[]
    for backend in ("OPTIX","CUDA"):
        devices=prefs.get_devices_for_type(backend)
        for gpu in devices:
            if gpu.type!=backend:
                continue
            found.append(f"{backend} {gpu.name}")
            if "RTX 5060" not in gpu.name:
                continue
            prefs.compute_device_type=backend
            for device in prefs.devices:
                device.use=device.type==backend and device.id==gpu.id
            s.cycles.device="GPU"
            print("STAGE gpu",backend,gpu.name,flush=True)
            return dict(backend=backend,name=gpu.name)
    raise RuntimeError(f"Cycles found no RTX 5060 via OptiX or CUDA. Available devices: {found}")

gpu=select_gpu()
s.cycles.samples=cfg.get("samples",8)
s.cycles.use_denoising=False
s.cycles.max_bounces=3
s.cycles.filter_width=1.1
s.render.resolution_percentage=100
w=s.render.resolution_x=cfg.get("width",3000)
h=s.render.resolution_y=cfg.get("height",4000)
s.world=bpy.data.worlds.new("Studio")
s.world.color=(.65,.65,.65)
s.view_settings.view_transform="Standard"
W,H=layout["width_mm"]/10,layout["height_mm"]/10
Z=layout["thickness_mm"]/10
def center(p,z):
    return Vector((p["x"]/10-W/2,H/2-p["y"]/10,z))

def paint(obj,color):
    m=bpy.data.materials.new(obj.name)
    m.use_nodes=True
    bs=m.node_tree.nodes.get("Principled BSDF")
    bs.inputs["Base Color"].default_value=(*color,1)
    bs.inputs["Roughness"].default_value=.62
    obj.data.materials.append(m)
    return m.node_tree,bs

bpy.ops.wm.stl_import(filepath=cfg["stl"],global_scale=.1)
tray=bpy.context.object
tray.location=(-W/2,-H/2,0)
if cfg["face"]=="back":
    tray.location=(W/2,-H/2,Z)
    tray.rotation_euler.y=math.pi
paint(tray,(.085,.093,.092))
bpy.ops.mesh.primitive_plane_add(size=300,location=(0,0,-.01))
paint(bpy.context.object,(.27,.23,.18))

def sticker(code,size):
    bpy.ops.mesh.primitive_plane_add(size=size)
    obj=bpy.context.object
    apply_code(obj,code)
    return obj

def apply_code(obj,code):
    tree,bs=paint(obj,(1,1,1))
    tex=tree.nodes.new("ShaderNodeTexImage")
    tex.image=bpy.data.images.load(code["path"])
    tex.interpolation="Closest"
    tree.links.new(tex.outputs["Color"],bs.inputs["Base Color"])


anchors=[]
for key,code in zip(("TL","TR","BR","BL"),cfg["anchors"],strict=True):
    obj=sticker(code,layout["anchor_qr"]["outer_mm"]/10)
    obj.location=center(layout["corner_tags"][key],Z+.005)
    anchors.append((key,code,obj))

# All dimensions in cm. Corners follow the QR texture TL, TR, BR, BL.

floor=Z-layout["pocket_depth_mm"]/10
focal=24*math.hypot(w,h)/math.hypot(36,24)
uv=[(0,1),(1,1),(1,0),(0,0)]
faces=[(3,2,1,0),(4,5,6,7)]+[(i,(i+1)%4,(i+1)%4+4,i+4) for i in range(4)]

def label_pose(slot,code):
    size=code["outer_mm"]/10
    width,height=layout["slot_wh"]
    half_x,half_y=width/20,height/20
    r=layout["slot_r"]/10
    origin=center(slot,floor)
    if cfg["face"]=="back":
        # Flexible label, supported by the floor with its code 44 mm off-centre.
        direction=rng.choice((-1,1))
        mid=origin+Vector((0,4.4*direction,.15))
        offsets=[size*direction*Vector((u-.5,v-.5,0)) for u,v in uv]
        return mid,offsets,Vector((0,0,1)),0 if direction==1 else math.pi
    if code.get("side_clip"):
        # QR centre (cm) and tilt from the seated clip model, hooks facing inwards.
        spin=math.atan2(origin.x,-origin.y)
        turn=Matrix.Rotation(spin,3,'Z')
        pose=turn @ Matrix.Rotation(-math.radians(13.77),3,'X')
        mid=origin+turn @ Vector((0,-.58166,1.75941))
        offsets=[pose @ Vector((size*(u-.5),size*(v-.5),0)) for u,v in uv]
        return mid,offsets,pose @ Vector((0,0,1)),spin
    # Uniform solid angle. Keep this normal through all fit retries.
    z=1-rng.random()
    az=rng.uniform(0,math.tau)
    tangent=Vector((-math.sin(az),math.cos(az),0))
    radial=math.sqrt(1-z*z)
    normal=Vector((radial*math.cos(az),radial*math.sin(az),z))
    other=normal.cross(tangent)
    while True:
        spin=rng.uniform(0,math.tau)
        x=tangent*math.cos(spin)+other*math.sin(spin)
        y=normal.cross(x)
        offsets=[size*((u-.5)*x+(v-.5)*y) for u,v in uv]
        dx,dy,dz=[max(abs(v[i]) for v in offsets) for i in range(3)]
        if dx<half_x and dy<half_y and dz<1:
            break
    while True:
        cx=rng.uniform(dx-half_x,half_x-dx)
        cy=rng.uniform(dy-half_y,half_y-dy)
        if all(math.hypot(max(0,abs(cx+p.x)-half_x+r),
                          max(0,abs(cy+p.y)-half_y+r))<=r for p in offsets):
            break
    mid=origin+Vector((cx,cy,rng.uniform(dz,2-dz)))
    return mid,offsets,normal,spin

def projected_part(slot,code):
    mid,offsets,normal,spin=label_pose(slot,code)
    top=[mid+v for v in offsets]
    bottom=[Vector((v.x,v.y,floor)) for v in top]
    mesh=bpy.data.meshes.new(code["slot"])
    mesh.from_pydata(top+bottom,[],faces)
    mesh.update()
    obj=bpy.data.objects.new(code["slot"],mesh)
    s.collection.objects.link(obj)
    paint(obj,rng.choice([(.15,.17,.18),(.52,.54,.55),(.33,.32,.28)]))
    apply_code(obj,code)
    mesh.polygons[0].material_index=1
    layer=mesh.uv_layers.new()
    for i in mesh.polygons[0].loop_indices:
        layer.data[i].uv=uv[mesh.loops[i].vertex_index]
    return dict(code=code,top=top,bottom=bottom,normal=normal,spin=spin)

parts=[]
for slot,code in zip(layout["slots"],cfg["codes"],strict=True):
    parts.append(projected_part(slot,code))
    print(f"STAGE drop 0 {len(parts)}/{len(cfg['codes'])}",flush=True)

lighting=random.Random(f'light-{cfg["seed"]}')
azimuth=lighting.uniform(0,math.tau)
radius=lighting.uniform(8,36)
bpy.ops.object.light_add(type="AREA",location=(radius*math.cos(azimuth),radius*math.sin(azimuth),lighting.uniform(32,58)))
lamp=bpy.context.object
lamp.data.energy=240*100**lighting.random()
s.world.color=(.65*lamp.data.energy/4800,)*3
lamp.data.size=30
lamp.rotation_euler=(-lamp.location).to_track_quat("-Z","Y").to_euler()
bpy.ops.object.camera_add()
cam=s.camera=bpy.context.object
cam.data.lens=24
cam.data.sensor_fit="HORIZONTAL"
cam.data.sensor_width=math.hypot(36,24)*w/math.hypot(w,h)
def project(v):
    a,b,_=world_to_camera_view(s,cam,v)
    return [a*w,(1-b)*h]
def mm(v):
    return [t*10 for t in v]
def truth(name,code,obj):
    pts=[obj.matrix_world @ obj.data.vertices[i].co for i in (2,3,1,0)]
    return dict(slot=name,text=code["text"],corners=[project(v) for v in pts],world_mm=[mm(v) for v in pts])

bpy.context.view_layer.update()
vertices=np.empty(len(tray.data.vertices)*3,dtype=np.float32)
tray.data.vertices.foreach_get("co",vertices)
points=vertices.reshape(-1,3).astype(float)@np.array(tray.matrix_world.to_3x3()).T+np.array(tray.location)

def frame_board(axis,target,fill):
    # Keep the camera on its spherical ray. Rotate the optical axis until
    # opposite projected margins agree, then solve range for the tighter side.
    low=0
    high=2*focal*math.hypot(W,H)/(min(w,h)*fill)
    look=axis.copy()
    for _ in range(23):
        distance=(low+high)/2
        look=axis.copy()
        eye=target+distance*axis
        delta=points-np.array(eye)
        for _ in range(18):
            right=Vector((0,1,0)).cross(look).normalized()
            up=look.cross(right)
            rotation=Matrix((right,up,look)).transposed()
            local=delta@np.array(rotation)
            pixels=-focal*local[:,:2]/local[:,2:]
            lower,upper=pixels.min(axis=0),pixels.max(axis=0)
            dx,dy=(upper+lower)/2
            if max(abs(dx),abs(dy))<.002:
                break
            look=(look-right*float(dx*.65/focal)-up*float(dy*.65/focal)).normalized()
        ratio=float(max((upper-lower)/[w,h]))
        if ratio>fill:
            low=distance
        else:
            high=distance
    cam.location=eye
    cam.rotation_euler=rotation.to_euler()
    bpy.context.view_layer.update()
    return distance,ratio

def publish_preview(image,k,quality):
    path=out/f"preview-{k:04d}-{quality}.png"
    temp=path.with_suffix(".tmp.png")
    image.save_render(str(temp))
    temp.replace(path)
    print("STAGE preview",k+1,path.name,flush=True)

for k,view in enumerate(cfg["views"]):
    print("STAGE render",k+1,flush=True)
    theta,phi=map(math.radians,(view["theta"],view["phi"]))
    axis=Vector((math.sin(theta)*math.cos(phi),math.sin(theta)*math.sin(phi),math.cos(theta)))
    target=Vector((0,0,Z))
    box=[Vector((x,y,z)) for x in (-W/2,W/2) for y in (-H/2,H/2) for z in (0,Z)]
    distance,ratio=frame_board(axis,target,view["fill"])
    slots=[]
    for p in parts:
        slots.append(dict(slot=p["code"]["slot"],text=p["code"]["text"],outer_mm=p["code"]["outer_mm"],
                          corners=[project(v) for v in p["top"]],world_mm=[mm(v) for v in p["top"]],
                          base_mm=[mm(v) for v in p["bottom"]],height_mm=[10*(v.z-floor) for v in p["top"]],
                          normal=list(p["normal"]),top_normal_z=p["normal"].z,spin_rad=p["spin"]))
    meta=dict(sampling=cfg.get("sampling","fixed"),batch_seed=cfg.get("batch_seed"),round_index=cfg.get("round_index",0),scene_mode=cfg["face"],device_qr_mm=cfg["device_qr_mm"],gpu=gpu,light=dict(world_gray=s.world.color[0],position_mm=mm(lamp.location),energy=lamp.data.energy,size_mm=lamp.data.size*10),part_faces=faces,actual_fill=ratio,camera_rotation=[list(r) for r in cam.matrix_world.to_3x3()],seed=cfg["seed"],width=w,height=h,**view,distance_mm=distance*10,focal_mm=24,focal_px=focal,camera_mm=mm(cam.location),slots=slots,anchors=[truth(*a) for a in anchors],board=[project(v) for v in box])
    samples=s.cycles.samples
    s.render.resolution_x,s.render.resolution_y=240,320
    s.cycles.samples=2
    bpy.ops.render.render()
    publish_preview(bpy.data.images["Render Result"],k,"low")
    s.render.resolution_x,s.render.resolution_y=w,h
    s.cycles.samples=samples
    bpy.ops.render.render()
    image_path=out/f"{k:04d}.png"
    bpy.data.images["Render Result"].save_render(str(image_path))
    thumbnail=bpy.data.images.load(str(image_path))
    thumbnail.scale(240,320)
    publish_preview(thumbnail,k,"final")
    bpy.data.images.remove(thumbnail)
    (out/f"{k:04d}.json").write_text(json.dumps(meta,ensure_ascii=False,indent=2),"utf-8")
    print("STAGE ready",k+1,flush=True)
