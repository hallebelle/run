# Camera and lights shared by the rise and coffin renders: the same as zombie_blender.py, on a wider canvas.
import bpy
from math import radians
from mathutils import Vector

PPM, CW, CH, BELOW = 150, 3.2, 2.8, .65       # render pixels per metre (packed at half), canvas metres, canvas below ground

def camera(scene):
    DIST, EYEH = 5.2, 1.6
    cam = bpy.data.objects.new('rcam', bpy.data.cameras.new('rcam')); scene.collection.objects.link(cam); scene.camera = cam
    cam.location = (0, -DIST, EYEH); cam.rotation_euler = (radians(90), 0, 0)
    cam.data.sensor_fit = 'VERTICAL'; cam.data.sensor_height = 32
    cam.data.lens = 32 * DIST / CH; cam.data.shift_y = (CH / 2 - BELOW - EYEH) / CH
    scene.render.resolution_x, scene.render.resolution_y = int(CW * PPM), int(CH * PPM)
    return cam

def ground_holdout(scene):
    """Whatever is below the ground is hidden (the camera looks down at it)."""
    me = bpy.data.meshes.new('gnd'); me.from_pydata([(-20, -4.5, 0), (20, -4.5, 0), (20, 20, 0), (-20, 20, 0)], [], [(0, 1, 2, 3)])
    ob = bpy.data.objects.new('gnd', me); scene.collection.objects.link(ob); ob.is_holdout = True
    return ob

def stage():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    camera(scene); ground_holdout(scene)
    def sun(name, d, e, c, ang):
        o = bpy.data.objects.new(name, bpy.data.lights.new(name, 'SUN')); scene.collection.objects.link(o)
        o.data.energy, o.data.color, o.data.angle = e, c, ang
        o.rotation_euler = Vector(d).to_track_quat('-Z', 'Y').to_euler()
    sun('key', (.45, .6, -.65), 3.8, (.88, .93, 1), .12)
    sun('rim', (-.7, -.25, -.45), 2.4, (.7, .82, 1), .2)
    sun('rim2', (.8, -.35, -.3), 1.2, (.8, .85, 1), .2)
    wd = bpy.data.worlds.new('w'); wd.use_nodes = True; scene.world = wd
    bg = wd.node_tree.nodes['Background']; bg.inputs['Color'].default_value = (.42, .47, .55, 1); bg.inputs['Strength'].default_value = .45
    r = scene.render
    r.engine = 'CYCLES'; scene.cycles.device = 'CPU'; scene.cycles.use_denoising = False; r.film_transparent = True
    r.image_settings.file_format = 'PNG'; r.image_settings.color_mode = 'RGBA'
    scene.view_settings.view_transform = 'Standard'

def shoot(path, samples=12):
    s = bpy.context.scene
    s.cycles.samples = samples; s.render.filepath = path + '.png'
    bpy.ops.render.render(write_still=True)
