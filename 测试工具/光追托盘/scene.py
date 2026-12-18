import json, sys, random, math
from pathlib import Path
import numpy as np
import bpy
from mathutils import Vector, Matrix, Euler
from bpy_extras.object_utils import world_to_camera_view

cfg=json.loads(Path(sys.argv[sys.argv.index("--")+1]).read_text("utf-8-sig"))
layout=json.loads(Path(cfg["layout"]).read_text("utf-8-sig"))
out=Path(cfg["output"])
out.mkdir(parents=True,exist_ok=True)
rng=random.Random(cfg["seed"])
bpy.ops.wm.read_factory_settings(use_empty=True)
s=bpy.context.scene
s.gravity.z=-981
s.render.fps=60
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

def body(obj,kind,shape):
    bpy.ops.object.select_all(action="DESELECT")
    bpy.context.view_layer.objects.active=obj
    obj.select_set(True)
    bpy.ops.rigidbody.object_add(type=kind)
    rb=obj.rigid_body
    rb.collision_shape=shape
    rb.use_margin=True
    rb.collision_margin=.001
    rb.friction=.76
    rb.angular_damping=.6
    return rb

bpy.ops.wm.stl_import(filepath=cfg["stl"],global_scale=.1)
tray=bpy.context.object
tray.location=(-W/2,-H/2,0)
paint(tray,(.085,.093,.092))
body(tray,"PASSIVE","MESH")
s.rigidbody_world.substeps_per_frame=12
s.rigidbody_world.solver_iterations=20
bpy.ops.mesh.primitive_plane_add(size=300,location=(0,0,-.01))
paint(bpy.context.object,(.27,.23,.18))

def sticker(code,size):
    bpy.ops.mesh.primitive_plane_add(size=size)
    obj=bpy.context.object
    tree,bs=paint(obj,(1,1,1))
    tex=tree.nodes.new("ShaderNodeTexImage")
    tex.image=bpy.data.images.load(code["path"])
    tex.interpolation="Closest"
    tree.links.new(tex.outputs["Color"],bs.inputs["Base Color"])
    return obj

anchors=[]
for key,code in zip(("TL","TR","BR","BL"),cfg["anchors"],strict=True):
    obj=sticker(code,layout["anchor_qr"]["outer_mm"]/10)
    obj.location=center(layout["corner_tags"][key],Z+.005)
    anchors.append((key,code,obj))

parts=[]
size=layout["device_qr"]["outer_mm"]/10
# Two pentagonal frusta sharing the wider ring. All lengths in cm.
rings=[(-1.8,1.76),(0,1.92),(1.8,1.76)]
vertices=[]
for z,edge in rings:
    radius=edge/(2*math.sin(math.pi/5))
    for j in range(5):
        a=math.tau*(j+.5)/5
        vertices.append((radius*math.cos(a),radius*math.sin(a),z))
faces=[]
for base in (0,5):
    for j in range(5):
        a,b=base+j,base+(j+1)%5
        faces.append((a,b,b+5,a+5))
faces.extend([(4,3,2,1,0),(10,11,12,13,14)])
for i,(slot,code) in enumerate(zip(layout["slots"],cfg["codes"],strict=True)):
    mesh=bpy.data.meshes.new(code["slot"])
    mesh.from_pydata(vertices,[],faces)
    mesh.update()
    obj=bpy.data.objects.new(code["slot"],mesh)
    s.collection.objects.link(obj)
    paint(obj,rng.choice([(.15,.17,.18),(.52,.54,.55),(.33,.32,.28)]))
    face=rng.choice(list(obj.data.polygons))
    n=face.normal.copy()
    x=(obj.data.vertices[face.vertices[1]].co-obj.data.vertices[face.vertices[0]].co).normalized()
    frame=Matrix((x,n.cross(x),n)).transposed().to_4x4()
    frame.translation=face.center+n*.005
    label=sticker(code,size)
    label.parent=obj
    label.matrix_local=frame @ Matrix.Rotation(rng.randrange(4)*math.pi/2,4,"Z")
    body(obj,"ACTIVE","CONVEX_HULL")
    parts.append(dict(obj=obj,label=label,slot=slot,code=code,face=face.index,attempts=0,index=i))

def corners(obj):
    return [obj.matrix_world @ obj.data.vertices[i].co for i in (2,3,1,0)]
focal=24*math.hypot(w,h)/math.hypot(36,24)
zenith=[Vector((0,0,Z+focal*max(W/w,H/h)/fill)) for fill in (.98,.5)]

def zenith_clear(p):
    # Convex part and planar label. At tray height the entire sight cone
    # must remain inside the convex rounded pocket for any sub-lip corner.
    label=p["label"]
    gw=p["index"]==0
    width,height=layout["gw_wh" if gw else "slot_wh"]
    r=layout["gw_r" if gw else "slot_r"]/10
    origin=center(p["slot"],Z)
    normal=label.matrix_world.col[2].xyz
    graph=bpy.context.evaluated_depsgraph_get()
    for eye in zenith:
        for v in corners(label):
            ray=eye-v
            if normal.dot(ray)<=0 or s.ray_cast(graph,eye,-ray.normalized(),distance=ray.length-.001)[0]:
                return False
            if v.z<Z:
                for point in (v,v+ray*((Z-v.z)/ray.z)):
                    x,y,_=point-origin
                    if math.hypot(max(0,abs(x)-width/20+r),max(0,abs(y)-height/20+r))>r:
                        return False
    return True

def visibility(p):
    label=p["label"]
    nz=label.matrix_world.col[2].z
    graph=bpy.context.evaluated_depsgraph_get()
    hits=0
    for a in range(9):
        for b in range(9):
            pos=label.matrix_world @ Vector(((a-4)*size/8,(b-4)*size/8,0))
            if not s.ray_cast(graph,pos+Vector((0,0,50)),(0,0,-1),distance=49.999)[0]:
                hits+=1
    return nz,hits

print("STAGE drop 0 0/13",flush=True)
pending=parts[:]
while pending:
    s.frame_set(1)
    for p in pending:
        obj=p["obj"]
        p["attempts"]+=1
        gw=p["index"]==0
        obj.location=center(p["slot"],Z+rng.uniform(2.5,3.5))
        obj.location.x+=rng.uniform(-.8,.8)
        obj.location.y+=rng.uniform(-.04,.04) if gw else rng.uniform(-.34,.34)
        yaw=rng.uniform(-.016,.016) if gw else rng.uniform(-.45,.45)
        tilt=rng.uniform(-.11,.11)
        roll=rng.randrange(5)*math.tau/5+rng.uniform(-.08,.08)
        orientation=Euler((0,math.pi/2+tilt,yaw+rng.randrange(2)*math.pi)).to_matrix()
        obj.rotation_euler=(orientation @ Matrix.Rotation(roll,3,"Z")).to_euler()
    bpy.context.view_layer.update()
    for f in range(2,76):
        s.frame_set(f)
        if f==60:
            prev={o["index"]:o["obj"].matrix_world.copy() for o in pending}
    accepted=[]
    for p in pending:
        obj=p["obj"]
        pts=[obj.matrix_world @ v.co for v in obj.data.vertices]
        motion=max((v-prev[p["index"]] @ u.co).length for v,u in zip(pts,obj.data.vertices))
        nz,hits=visibility(p)
        delta=obj.matrix_world.translation-center(p["slot"],0)
        sw,sh=layout["gw_wh" if p["index"]==0 else "slot_wh"]
        if (motion<.005 and abs(min(v.z for v in pts)-layout["floor_z_mm"]/10)<.04
            and abs(delta.x)<sw/20 and abs(delta.y)<sh/20 and nz>0 and hits==81 and zenith_clear(p)):
            p.update(pose=obj.matrix_world.copy(),nz=nz,hits=hits,motion=motion)
            accepted.append(p)
    print("drop",pending[0]["attempts"],"accepted",len(accepted),"of",len(pending),flush=True)
    s.frame_set(1)
    for p in accepted:
        obj=p["obj"]
        bpy.context.view_layer.objects.active=obj
        bpy.ops.rigidbody.object_remove()
        obj.matrix_world=p["pose"]
        pending.remove(p)
    print(f"STAGE drop 0 {len(parts)-len(pending)}/{len(parts)}",flush=True)
    if pending:
        s.rigidbody_world.point_cache.frame_end=251+pending[0]["attempts"]

bpy.context.view_layer.update()
for p in parts:
    assert visibility(p)[1]==81 and zenith_clear(p)
lighting=random.Random(f'light-{cfg["seed"]}')
azimuth=lighting.uniform(0,math.tau)
radius=lighting.uniform(8,36)
bpy.ops.object.light_add(type="AREA",location=(radius*math.cos(azimuth),radius*math.sin(azimuth),lighting.uniform(32,58)))
lamp=bpy.context.object
lamp.data.energy=lighting.uniform(2400,7200)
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
    pts=corners(obj)
    return dict(slot=name,text=code["text"],corners=[project(v) for v in pts],world_mm=[mm(v) for v in pts])

vertices_part=vertices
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
        row=truth(p["code"]["slot"],p["code"],p["label"])
        row.update(face=p["face"],redrops=p["attempts"]-1,zenith_clear_corners=8,top_clear_rays=p["hits"],top_normal_z=p["nz"],motion_mm=p["motion"]*10,pose_cm=[list(r) for r in p["pose"]])
        slots.append(row)
    meta=dict(gpu=gpu,light=dict(position_mm=mm(lamp.location),energy=lamp.data.energy,size_mm=lamp.data.size*10),part_vertices_mm=[mm(v) for v in vertices_part],part_faces=faces,actual_fill=ratio,camera_rotation=[list(r) for r in cam.matrix_world.to_3x3()],zenith_eyes_mm=[mm(v) for v in zenith],seed=cfg["seed"],width=w,height=h,**view,distance_mm=distance*10,focal_mm=24,focal_px=focal,camera_mm=mm(cam.location),slots=slots,anchors=[truth(*a) for a in anchors],board=[project(v) for v in box])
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
