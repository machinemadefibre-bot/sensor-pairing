"""Blender 4.5, GLB coordinates in metres. Run in the sensor directory:
blender -b --factory-startup -P render_back.py -- 背面满装槽口.png ../../../docs/tray-back.webp
"""
from pathlib import Path
import math
import sys

import bpy
from mathutils import Euler, Vector

png,webp=(Path(p).resolve() for p in sys.argv[sys.argv.index('--')+1:])
here=Path(__file__).resolve().parent
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
scene.render.engine='CYCLES'
scene.cycles.samples=18
scene.cycles.use_denoising=True
scene.cycles.max_bounces=3
scene.view_settings.look='AgX - Medium High Contrast'
scene.view_settings.exposure=-.35
prefs=bpy.context.preferences.addons['cycles'].preferences
prefs.compute_device_type='CUDA'
prefs.refresh_devices()
for d in prefs.devices:
    d.use=d.type=='CUDA'
    if d.use:
        scene.cycles.device='GPU'

bpy.ops.import_scene.gltf(filepath=str(here/'背面装盘.glb'))
tray=bpy.data.objects['FRONT16_BACK24']
bpy.context.view_layer.objects.active=tray
# Older GLBs blend their normals across both 7.595° breaks of the ramp.
bpy.ops.mesh.customdata_custom_splitnormals_clear()
tray.data.shade_smooth()
tray.data.set_sharp_from_angle(angle=math.radians(6))
tray.data.update()

nt=tray.active_material.node_tree
eva=nt.nodes['Principled BSDF']
ao=nt.nodes.new('ShaderNodeAmbientOcclusion')
ao.inputs['Distance'].default_value=.004
ao.inputs['Color'].default_value=eva.inputs['Base Color'].default_value
ao.samples=5
nt.links.new(ao.outputs['Color'],eva.inputs['Base Color'])
noise=nt.nodes.new('ShaderNodeTexNoise')
noise.inputs['Scale'].default_value=1.8
bump=nt.nodes.new('ShaderNodeBump')
bump.inputs['Strength'].default_value=.3
bump.inputs['Distance'].default_value=.000055
nt.links.new(nt.nodes.new('ShaderNodeTexCoord').outputs['Object'],noise.inputs['Vector'])
nt.links.new(noise.outputs['Fac'],bump.inputs['Height'])
nt.links.new(bump.outputs['Normal'],eva.inputs['Normal'])
for name in ('Adhesive paper','Carbon black'):
    shader=bpy.data.materials[name].node_tree.nodes['Principled BSDF']
    shader.inputs['Specular IOR Level'].default_value=.018

bpy.ops.mesh.primitive_plane_add(size=10,location=(0,0,-.0001))
paper=bpy.data.materials.new('Paper')
paper.diffuse_color=(.55,.57,.61,1)
paper.roughness=.77
bpy.context.object.data.materials.append(paper)
scene.world=bpy.data.worlds.new('Studio')
scene.world.use_nodes=True
world=scene.world.node_tree.nodes['Background']
world.inputs['Color'].default_value=(.62,.65,.71,1)
world.inputs['Strength'].default_value=.18

def softbox(position,width,height,power,color):
    bpy.ops.object.light_add(type='AREA',location=position)
    lamp=bpy.context.object
    lamp.data.shape='RECTANGLE'
    lamp.data.size=width
    lamp.data.size_y=height
    lamp.data.energy=power
    lamp.data.color=color
    lamp.rotation_euler=(-lamp.location).to_track_quat('-Z','Y').to_euler()

softbox((-1.95,.7,.334),1.8,.115,550,(1.,.99,.975))
softbox((.1,.32,.56),.48,.28,1.55,(.87,.932,1))
bpy.ops.object.camera_add()
cam=scene.camera=bpy.context.object
cam.data.type='ORTHO'
cam.data.ortho_scale=.565
cam.rotation_euler=Euler(tuple(map(math.radians,(11,15,1.5))))
cam.location=Vector((0,0,.009))+cam.rotation_euler.to_matrix()@Vector((0,0,1))

width,height=1440,1663
scene.render.resolution_x,scene.render.resolution_y=3*width,3*height
scene.render.resolution_percentage=100
scene.render.image_settings.color_mode='RGB'
scene.render.filepath=str(png)
bpy.ops.render.render(write_still=True)
preview=bpy.data.images.load(str(png))
preview.scale(width,height)
preview.file_format='WEBP'
preview.save(filepath=str(webp),quality=95)
