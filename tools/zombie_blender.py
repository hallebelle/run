# Renders zombie sprite frames. Run:
#   blender -b -P tools/zombie_blender.py -- TYPE ANIM FRAMES OUTDIR [SAMPLES]
# TYPE 0 walker, 1 heavy, 2 runner. ANIM walk or die. FRAMES e.g. 0,1,2,3
# Original procedural model, no outside assets. Front view, orthographic camera.
import bpy, sys, os
from math import sin, cos, radians

argv = sys.argv[sys.argv.index('--') + 1:]
ZT = int(argv[0]); ANIM = argv[1]
FRAMES = [int(x) for x in argv[2].split(',')]
OUT = argv[3]
SAMPLES = int(argv[4]) if len(argv) > 4 else 24
RES_Y, RES_X = 660, 420            # 2.2 m x 1.4 m canvas at 300 px/m (packed down to 150 px/m)
NWALK, NDIE = 8, 4

bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene

TYPES = [
    dict(w=1.00, sc=1.00, skin=(.24, .25, .20), skind=(.06, .06, .05), cloth=(.07, .09, .14), clothd=(.02, .025, .035),
         pants=(.035, .035, .045), hair=True, longsleeve=False, bareTorso=False, lean=.20, reach=.95, spread=.10,
         bend=.35, stride=.50, sway=1.0, tilt=.12, blood=.55, speed=1.0),
    dict(w=1.28, sc=1.05, skin=(.29, .24, .19), skind=(.08, .06, .05), cloth=(.15, .06, .05), clothd=(.04, .02, .02),
         pants=(.07, .06, .04), hair=False, longsleeve=False, bareTorso=True, lean=.10, reach=.65, spread=.32,
         bend=.25, stride=.38, sway=1.6, tilt=.06, blood=.75, speed=.8),
    dict(w=.84, sc=.97, skin=(.25, .28, .22), skind=(.07, .08, .06), cloth=(.12, .09, .05), clothd=(.035, .025, .02),
         pants=(.04, .05, .09), hair=True, longsleeve=True, bareTorso=False, lean=.40, reach=1.25, spread=.06,
         bend=.55, stride=.62, sway=.8, tilt=.22, blood=.45, speed=1.4),
][ZT]
T = TYPES


def mk(name, base, dark, blood=0.0, rough=.8, scale=7.0, bump=.35, seed=0.0, under=None):
    m = bpy.data.materials.new(name); m.use_nodes = True
    nt = m.node_tree; nt.nodes.clear(); N = nt.nodes.new; L = nt.links.new
    out = N('ShaderNodeOutputMaterial'); bsdf = N('ShaderNodeBsdfPrincipled')
    tc = N('ShaderNodeTexCoord'); mp = N('ShaderNodeMapping')
    mp.inputs['Location'].default_value = (seed, seed * .7, seed * 1.3)
    n1 = N('ShaderNodeTexNoise'); n1.inputs['Scale'].default_value = scale; n1.inputs['Detail'].default_value = 8
    r1 = N('ShaderNodeValToRGB'); r1.color_ramp.elements[0].position = .32; r1.color_ramp.elements[1].position = .68
    mix1 = N('ShaderNodeMixRGB'); mix1.inputs['Color1'].default_value = (*base, 1); mix1.inputs['Color2'].default_value = (*dark, 1)
    n2 = N('ShaderNodeTexNoise'); n2.inputs['Scale'].default_value = scale * .4; n2.inputs['Detail'].default_value = 4
    r2 = N('ShaderNodeValToRGB'); r2.color_ramp.elements[0].position = .78 - .3 * blood; r2.color_ramp.elements[1].position = .82 - .3 * blood
    mix2 = N('ShaderNodeMixRGB'); mix2.inputs['Color2'].default_value = (.05, .003, .003, 1)
    last = mix2
    if under:                                    # torn cloth: patches where the skin shows through
        n3 = N('ShaderNodeTexNoise'); n3.inputs['Scale'].default_value = 3.2; n3.inputs['Detail'].default_value = 2
        r3 = N('ShaderNodeValToRGB'); r3.color_ramp.elements[0].position = .68; r3.color_ramp.elements[1].position = .70
        mix3 = N('ShaderNodeMixRGB'); mix3.inputs['Color2'].default_value = (*under, 1)
        L(mp.outputs['Vector'], n3.inputs['Vector']); L(n3.outputs['Fac'], r3.inputs['Fac'])
        L(r3.outputs['Color'], mix3.inputs['Fac']); L(mix2.outputs['Color'], mix3.inputs['Color1'])
        last = mix3
    bm = N('ShaderNodeBump'); bm.inputs['Strength'].default_value = bump; bm.inputs['Distance'].default_value = .02
    L(tc.outputs['Object'], mp.inputs['Vector'])
    L(mp.outputs['Vector'], n1.inputs['Vector']); L(mp.outputs['Vector'], n2.inputs['Vector'])
    L(n1.outputs['Fac'], r1.inputs['Fac']); L(r1.outputs['Color'], mix1.inputs['Fac'])
    L(n2.outputs['Fac'], r2.inputs['Fac']); L(r2.outputs['Color'], mix2.inputs['Fac'])
    L(mix1.outputs['Color'], mix2.inputs['Color1'])
    L(last.outputs['Color'], bsdf.inputs['Base Color'])
    L(n1.outputs['Fac'], bm.inputs['Height']); L(bm.outputs['Normal'], bsdf.inputs['Normal'])
    bsdf.inputs['Roughness'].default_value = rough
    L(bsdf.outputs['BSDF'], out.inputs['Surface'])
    return m


def solid(name, col, rough=.6):
    m = bpy.data.materials.new(name); m.use_nodes = True
    b = m.node_tree.nodes['Principled BSDF']
    b.inputs['Base Color'].default_value = (*col, 1); b.inputs['Roughness'].default_value = rough
    return m


skin = mk('skin', T['skin'], T['skind'], T['blood'] * .7, .8, 22, .12, 1.0)
skin2 = mk('skin2', T['skin'], T['skind'], T['blood'] * .8 + .15, .8, 24, .12, 5.0)
cloth = mk('cloth', T['cloth'], T['clothd'], T['blood'] * .8, .95, 44, .08, 2.0, under=(.09, .03, .03))
pants = mk('pants', T['pants'], tuple(c * .5 for c in T['pants']), T['blood'] * .6, .95, 40, .08, 3.0, under=(.07, .025, .025))
shoe = solid('shoe', (.012, .012, .012), .6)
black = solid('black', (.002, .002, .002), .5)
eye = solid('eye', (.30, .28, .17), .4)
hairm = solid('hair', (.02, .016, .012), .9)
blood = solid('blood', (.05, .003, .003), .8)

col = scene.collection


def empty(name, parent, loc, order='XYZ'):
    e = bpy.data.objects.new(name, None); col.objects.link(e)
    e.parent = parent; e.location = loc; e.rotation_mode = order
    return e


def ell(name, parent, loc, rad, mat, seg=24, rings=14):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=seg, ring_count=rings, radius=1)
    o = bpy.context.active_object; o.name = name
    o.scale = rad; o.parent = parent; o.location = loc
    bpy.ops.object.shade_smooth()
    o.data.materials.append(mat)
    return o


w = T['w']
root = empty('root', None, (0, 0, 0))
root.scale = (T['sc'],) * 3
hips = empty('hips', root, (0, 0, .95))
ell('pelvis', hips, (0, 0, -.02), (.165 * w, .105, .11), pants)
spine = empty('spine', hips, (0, 0, .10))
torso_mat = skin2 if T['bareTorso'] else cloth
ell('waist', spine, (0, 0, .07), (.145 * w, .10, .15), torso_mat)
ell('chest', spine, (0, 0, .33), (.19 * w, .115, .24), torso_mat)
ell('shoulders', spine, (0, 0, .52), (.235 * w, .095, .075), torso_mat)
ell('traps', spine, (0, 0, .58), (.12 * w, .08, .06), torso_mat)
if T['bareTorso']:                               # torn shirt remnant over one shoulder
    ell('scrap', spine, (.13 * w, -.01, .43), (.11 * w, .125, .17), cloth)
neck = empty('neck', spine, (0, 0, .60))
ell('neckm', neck, (0, 0, .05), (.055, .055, .09), skin)
head = empty('head', neck, (0, 0, .09))
ell('skull', head, (0, 0, .09), (.092, .108, .115), skin)
ell('jaw', head, (0, -.02, -.025), (.068, .08, .06), skin2)
ell('brow', head, (0, -.075, .105), (.085, .05, .025), skin)
ell('nose', head, (0, -.108, .03), (.018, .025, .03), skin)
for sx in (-1, 1):
    ell('sock', head, (sx * .04, -.092, .08), (.03, .024, .026), black, 12, 8)
    ell('eye', head, (sx * .04, -.105, .08), (.013, .01, .012), eye, 12, 8)
ell('mouth', head, (0, -.088, -.03), (.042, .02, .02), black, 12, 8)
if T['hair']:
    ell('hair', head, (0, .03, .14), (.098, .11, .075), hairm, 16, 10)

arms = []
for sx, name in ((1, 'L'), (-1, 'R')):
    sh = empty('sh' + name, spine, (sx * .25 * w, 0, .50), 'YXZ')
    ell('ball', sh, (0, 0, 0), (.065, .065, .065), cloth)
    ell('uarm', sh, (0, 0, -.15), (.058 * (.9 + .1 * w), .058, .18), cloth)
    el = empty('el' + name, sh, (0, 0, -.31))
    ell('elbow', el, (0, 0, 0), (.05, .05, .05), cloth if T['longsleeve'] else skin2)
    ell('farm', el, (0, 0, -.15), (.047, .047, .17), cloth if T['longsleeve'] else skin2)
    ell('hand', el, (0, -.01, -.34), (.042, .03, .075), skin2)
    arms.append((sh, el, sx))

legs = []
for sx, name in ((1, 'L'), (-1, 'R')):
    hp = empty('hp' + name, hips, (sx * .10 * w, 0, -.05))
    ell('hipb', hp, (0, 0, 0), (.085 * (.9 + .1 * w), .085, .085), pants)
    ell('thigh', hp, (0, 0, -.23), (.085 * (.9 + .1 * w), .085, .26), pants)
    kn = empty('kn' + name, hp, (0, 0, -.46))
    ell('kneeb', kn, (0, 0, 0), (.065, .065, .065), pants)
    ell('shin', kn, (0, 0, -.20), (.062, .062, .22), skin2 if (ZT == 0 and sx == 1) else pants)
    ell('foot', kn, (0, -.06, -.41), (.05, .11, .04), shoe)
    legs.append((hp, kn, sx))

# camera, lights, world
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); col.objects.link(cam)
cam.data.type = 'ORTHO'; cam.data.ortho_scale = 2.2; cam.data.sensor_fit = 'VERTICAL'
scene.camera = cam
sun = bpy.data.objects.new('sun', bpy.data.lights.new('sun', 'SUN')); col.objects.link(sun)
sun.data.energy = 3.2; sun.data.color = (.86, .92, 1.0); sun.data.angle = .12
sun.rotation_euler = __import__('mathutils').Vector((.35, .7, -.65)).to_track_quat('-Z', 'Y').to_euler()
fill = bpy.data.objects.new('fill', bpy.data.lights.new('fill', 'SUN')); col.objects.link(fill)
fill.data.energy = .8; fill.data.color = (.7, .8, 1.0); fill.data.angle = .5
fill.rotation_euler = __import__('mathutils').Vector((-.6, .3, -.5)).to_track_quat('-Z', 'Y').to_euler()
wd = bpy.data.worlds.new('w'); wd.use_nodes = True; scene.world = wd
bg = wd.node_tree.nodes['Background']; bg.inputs['Color'].default_value = (.42, .47, .52, 1); bg.inputs['Strength'].default_value = .55

r = scene.render
r.engine = 'CYCLES'; scene.cycles.device = 'CPU'; scene.cycles.samples = SAMPLES
scene.cycles.use_denoising = False      # the apt build has no denoiser; the 2x downscale hides the noise
r.film_transparent = True
r.resolution_x, r.resolution_y, r.resolution_percentage = RES_X, RES_Y, 100
r.image_settings.file_format = 'PNG'; r.image_settings.color_mode = 'RGBA'
scene.view_settings.view_transform = 'Standard'


def walk_pose(ph):
    s, c = sin(ph), cos(ph)
    root.location = (.035 * s * T['sway'], 0, .025 * abs(c))
    root.rotation_euler = (0, 0, .05 * s)
    hips.rotation_euler = (0, .04 * s * T['sway'], 0)
    spine.rotation_euler = (T['lean'], -.07 * s * T['sway'], -.06 * s)
    neck.rotation_euler = (-T['lean'] * .5, T['tilt'] + .10 * sin(ph + .9), .10 * sin(ph * .5 + 1))
    head.rotation_euler = (.12 * sin(ph + .4), 0, 0)
    for (hp, kn, sx) in legs:
        side = 1 if sx > 0 else -1
        hp.rotation_euler = (-T['stride'] * s * side, 0, 0)
        kn.rotation_euler = (.08 + .85 * max(0, c * side), 0, 0)
    for (sh, el, sx) in arms:
        side = 1 if sx > 0 else -1
        sh.rotation_euler = (-T['reach'] + .12 * sin(ph + .5 * side), -sx * (T['spread'] + .05 * s * side), 0)
        el.rotation_euler = (-(T['bend'] + .2 * sin(ph + 1.2 + side)), 0, 0)


def die_pose(d):
    e = d ** 0.8
    root.location = (.05 * e, .25 * e, -.02 * e)
    root.rotation_euler = (-radians(86) * e, radians(14) * e, radians(10) * e)
    hips.rotation_euler = (0, 0, 0)
    spine.rotation_euler = (T['lean'] * (1 - e) - .2 * e, 0, 0)
    neck.rotation_euler = (-.3 * e, T['tilt'] * (1 - e) + .3 * e, 0)
    head.rotation_euler = (0, 0, 0)
    for (hp, kn, sx) in legs:
        hp.rotation_euler = (-.5 * e * (1 if sx > 0 else .3), 0, 0)
        kn.rotation_euler = (.1 + .9 * e * (1 if sx > 0 else .5), 0, 0)
    for (sh, el, sx) in arms:
        sh.rotation_euler = (-T['reach'] * (1 - e) - .4 * e, -sx * (T['spread'] + .7 * e), 0)
        el.rotation_euler = (-(T['bend'] * (1 - e) + .3 * e), 0, 0)


os.makedirs(OUT, exist_ok=True)
for i in FRAMES:
    pitch = 0.0
    if ANIM == 'walk':
        walk_pose(2 * 3.14159265 * i / NWALK)
    else:
        d = i / (NDIE - 1); die_pose(d); pitch = radians(42) * d
    # keep the feet at the bottom of the canvas whatever the camera pitch
    up = (0, sin(pitch), cos(pitch)); fwd_rev = (0, -cos(pitch), sin(pitch))
    c0 = (0, 1.05 * up[1] - .05 * up[1] * 0, 1.05 * up[2] - .05 * 0)
    c0 = (0, (1.05 - .0) * up[1], (1.05 - .0) * up[2])
    cam.location = (0, c0[1] + 10 * fwd_rev[1], c0[2] + 10 * fwd_rev[2] - .0)
    cam.rotation_euler = (radians(90) - pitch, 0, 0)
    bpy.context.view_layer.update()
    r.filepath = os.path.join(OUT, 't%d_%s%02d.png' % (ZT, ANIM, i))
    bpy.ops.render.render(write_still=True)
