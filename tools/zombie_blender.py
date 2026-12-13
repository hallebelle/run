# Renders zombie frames (original procedural model, no outside assets).
#   blender -b -P tools/zombie_blender.py -- TYPE FRAMES OUTDIR [SAMPLES]
# TYPE 0 walker, 1 heavy, 2 runner. FRAMES like 0,1,2: 0-15 walk cycle, 16-19 fall.
# The body is one surface (capsules joined by voxel remesh) rebuilt for each pose; colours are
# computed in bone space so they stay put between frames. Legs use IK with a fixed stride
# (STRIDE below), so the game can advance the animation by distance and the feet do not slide.
import bpy, bmesh, sys, os, json
import numpy as np
from math import sin, cos, pi, radians, sqrt, acos, atan2
from mathutils import Vector, Matrix, noise
from bpy_extras.object_utils import world_to_camera_view

argv = sys.argv[sys.argv.index('--') + 1:]
ZT = int(argv[0]); FRAMES = [int(x) for x in argv[1].split(',')]
OUT = argv[2]; SAMPLES = int(argv[3]) if len(argv) > 3 else 24
NWALK, NDIE = 16, 4

T = [
    dict(w=1.0, limb=1.0, h=1.0, stride=.90, duty=.62, lean=.30, drop=.05, lift=(.11, .035), sway=.045, roll=.10,
         arm=((1.38, .22, .30), (.22, .16, .60)), tilt=.30,
         skin=(.23, .26, .19), shirt=(.13, .16, .20), pants=(.045, .042, .040), hair=.55, tear=.63, gore=.625),
    dict(w=1.38, limb=1.25, h=1.04, stride=.70, duty=.66, lean=.14, drop=.04, lift=(.07, .05), sway=.085, roll=.07,
         arm=((.45, .32, .35), (.30, .36, .25)), tilt=-.18,
         skin=(.29, .22, .17), shirt=(.11, .032, .028), pants=(.055, .048, .030), hair=0, tear=.59, gore=.64),
    dict(w=.86, limb=.86, h=.98, stride=1.50, duty=.45, lean=.62, drop=.09, lift=(.24, .17), sway=.03, roll=.08,
         arm=((1.45, .24, .55), (.75, .30, 1.30)), tilt=.14,
         skin=(.25, .28, .22), shirt=(.085, .07, .042), pants=(.028, .040, .075), hair=.8, tear=.61, gore=.62),
][ZT]
W, LB, H = T['w'], T['limb'], T['h']
SKIN, SHIRT, PANTS, SHOE, HAIR = range(5)


def V(*a): return Vector(a)
def rx(a): return Matrix.Rotation(a, 4, 'X')
def ry(a): return Matrix.Rotation(a, 4, 'Y')
def rz(a): return Matrix.Rotation(a, 4, 'Z')
def tr(v): return Matrix.Translation(v)


def limb(a, b):
    """Frame at a whose -Z axis points at b."""
    q = V(0, 0, -1).rotation_difference((b - a).normalized())
    return tr(a) @ q.to_matrix().to_4x4()


def pose(i):
    """Returns capsules (matrix, p0, p1, r0, r1, depth_scale, region, tag) and the head matrix."""
    die = max(0, i - NWALK + 1) / NDIE if i >= NWALK else 0.0
    p = 0.0 if i >= NWALK else i / NWALK
    ph = 2 * pi * p
    caps = []
    def cap(M, a, b, r0, r1, reg, flat=1.0, tag=''):
        caps.append((M, V(*a), V(*b), r0, r1, flat, reg, tag))
    L, D = T['stride'], T['duty']
    travel = L * D
    hipz = (.93 - T['drop']) * H - .022 * cos(2 * ph) - .25 * die
    swayx = T['sway'] * sin(ph)
    lean = T['lean'] * (1 - die) - .25 * die
    pelvis = tr(V(swayx, 0, hipz)) @ rz(.10 * sin(ph)) @ ry(T['roll'] * sin(ph + .6))
    cap(pelvis, (-.075 * W, 0, 0), (.075 * W, 0, 0), .105 * W, .105 * W, PANTS, .85)
    spine = pelvis @ rx(lean * .55) @ rz(-.14 * sin(ph))
    cap(spine, (0, 0, .02), (0, 0, .25), .125 * W, (.165 if ZT == 1 else .112) * W, SHIRT, .78 if ZT != 1 else .98, 'belly')
    chest = spine @ tr(V(0, 0, .25)) @ rx(lean * .75) @ ry(-.12 * sin(ph + .3))
    cap(chest, (0, 0, -.02), (0, .02, .17), .135 * W, .165 * W, SHIRT, .72)
    cap(chest, (-.155 * W, .01, .21), (.155 * W, .01, .19), .075 * LB, .075 * LB, SHIRT)
    neck = chest @ tr(V(0, .01, .23)) @ rx(.15 - lean * .25)
    cap(neck, (0, 0, 0), (0, -.025, .10), .052 * LB, .045 * LB, SKIN)
    loll = T['tilt'] + .16 * sin(ph + 1.7) - .3 * die
    head = neck @ tr(V(0, -.025, .10)) @ rx(-lean * .55 + .10 * sin(2 * ph) - .5 * die) @ ry(loll) @ rz(.14 * sin(ph + .5))
    cap(head, (0, .01, .085), (0, .0, .115), .092, .09, SKIN, 1.08, 'head')
    cap(head, (0, -.03, .075), (0, -.02, -.005), .07, .042, SKIN, .95, 'head')        # face down to chin
    cap(head, (-.055, -.075, .105), (.055, -.075, .105), .02, .02, SKIN, 1, 'head')   # brow ridge
    cap(head, (0, -.088, .085), (0, -.108, .05), .012, .017, SKIN, 1, 'head')         # nose
    for s in (-1, 1):
        cap(head, (s * .05, -.07, .04), (s * .03, -.07, .03), .022, .018, SKIN, 1, 'head')
        cap(head, (s * .09, .01, .07), (s * .097, .015, .095), .014, .017, SKIN, .7, 'head')   # ears
    if T['hair']:
        cap(head, (-.02, .035, .15), (.035, .045, .13), .083, .078, HAIR, 1.05, 'hair')
        cap(head, (-.075, .045, .12), (-.085, .05, -.02 if ZT == 2 else .05), .035, .012, HAIR, 1, 'hair')

    for k, s in enumerate((1, -1)):            # arms: +x first
        pitch, out, bend = T['arm'][k]
        pitch += .16 * sin(ph + 2.4 * k) ; bend += .18 * sin(ph + 1.1 + 2 * k)
        if ZT == 2: pitch += .35 * sin(ph + pi * k)
        pitch = pitch * (1 - die) + (-.1 if k == 0 else .55) * die
        out = out * (1 - die) + (.9 if k == 0 else .35) * die
        sh = chest @ tr(V(s * .205 * W, .01, .19))
        ua = sh @ rz(-s * .08) @ rx(-pitch) @ ry(-s * out)
        cap(ua, (0, 0, 0), (0, 0, -.29), .062 * LB, .043 * LB, SHIRT)
        fa = ua @ tr(V(0, 0, -.29)) @ rx(-bend) @ ry(s * .10)
        cap(fa, (0, 0, 0), (0, 0, -.26), .044 * LB, .026 * LB, SHIRT if (ZT == 0 and k == 0) else SKIN, 1, 'fore')
        hd = fa @ tr(V(0, 0, -.26)) @ rx(.35 if k else -.2)
        cap(hd, (0, 0, 0), (0, 0, -.06), .030 * LB, .034 * LB, SKIN, .55)
        for f in range(4):                    # crooked fingers
            x = (f - 1.5) * .019
            cap(hd, (x * .8, 0, -.06), (x * 1.3, -.012, -.105), .0115, .010, SKIN)
            cap(hd, (x * 1.3, -.012, -.105), (x * 1.45, -.045 - .008 * f, -.125), .010, .008, SKIN)
        cap(hd, (-s * .025, 0, -.02), (-s * .055, -.03, -.065), .013, .010, SKIN)

    for k, s in enumerate((1, -1)):            # legs
        q = (p + .5 * k) % 1.0
        if q < D:
            y, z = -travel / 2 + travel * q / D, 0.0
        else:
            u = (q - D) / (1 - D)
            y, z = travel / 2 - travel * u * u * (3 - 2 * u), T['lift'][k] * sin(pi * u)
        if i >= NWALK:
            y, z = (-.12 if k else .14), 0.0
        foot = V(s * (.105 * W) + (s * .03 if k else 0), y, .065 + z)
        hip = pelvis @ V(s * .095 * W, 0, -.02)
        a, b = .44 * H, .43 * H
        d = foot - hip
        dl = min(max(d.length, abs(a - b) + .01), a + b - .001)
        n = d.normalized()
        foot = hip + n * dl
        x = (a * a - b * b + dl * dl) / (2 * dl)
        fw = V(s * .12, -1, 0); fw = (fw - n * fw.dot(n)).normalized()
        knee = hip + n * x + fw * sqrt(max(a * a - x * x, 0))
        cap(limb(hip, knee), (0, 0, 0), (0, 0, -(knee - hip).length), .088 * LB, .056 * LB, PANTS)
        shin = limb(knee, foot); sl = (foot - knee).length
        bare = ZT == 0 and k == 0
        cap(shin, (0, 0, 0), (0, 0, -sl * .55), .056 * LB, .052 * LB, PANTS)
        cap(shin, (0, 0, -sl * .55), (0, 0, -sl), .046 * LB, .032 * LB, SKIN if bare else PANTS)
        ft = tr(foot) @ rz(s * (.45 if k else .12)) @ rx(0 if z < .02 else .3)
        cap(ft, (0, .025, -.015), (0, -.13, -.035), .050, .038, SHOE, 1, 'foot')

    if die:
        fall = tr(V(.06 * die, .05 * die, 0)) @ rz(.2 * die) @ rx(-radians(88) * die ** 1.3) @ ry(.18 * die)
        lift = tr(V(0, 0, .09 * die))
        caps = [(lift @ fall @ c[0],) + c[1:] for c in caps]
        head = lift @ fall @ head
    S = Matrix.Scale(H, 4) if ZT == 1 else Matrix.Identity(4)
    return [(S @ c[0],) + c[1:] for c in caps], S @ head


def capsule_mesh(bm, c):
    M, a, b, r0, r1, flat = c[:6]
    tmp = bmesh.new()
    for o, r in ((a, r0), (b, r1)):
        ret = bmesh.ops.create_icosphere(tmp, subdivisions=2, radius=r, matrix=tr(o))
        for v in ret['verts']:
            v.co.y = o.y + (v.co.y - o.y) * flat
    res = bmesh.ops.convex_hull(tmp, input=tmp.verts[:])
    idx = {}
    for f in [g for g in res['geom'] if isinstance(g, bmesh.types.BMFace)]:
        vs = []
        for v in f.verts:
            if v not in idx: idx[v] = bm.verts.new(M @ v.co)
            vs.append(idx[v])
        try: bm.faces.new(vs)
        except ValueError: pass
    tmp.free()


def fbm(p, sc, off):
    return np.array([noise.fractal(Vector((x * sc + off, y * sc, z * sc)), 1.0, 2.0, 4) for x, y, z in p]) * .32 + .5


def colour(co, caps):
    n = len(co); best = np.full(n, 1e9); who = np.zeros(n, int); local = np.zeros((n, 3))
    P = np.c_[co, np.ones(n)]
    for j, (M, a, b, r0, r1, flat, reg, tag) in enumerate(caps):
        q = (P @ np.array(M.inverted()).T)[:, :3]
        a, b = np.array(a), np.array(b)
        q2 = q.copy(); q2[:, 1] = a[1] + (q[:, 1] - a[1]) / flat
        ab = b - a
        t = np.clip((q2 - a) @ ab / max(ab @ ab, 1e-9), 0, 1)
        d = np.linalg.norm(q2 - a - t[:, None] * ab, axis=1) - (r0 + (r1 - r0) * t)
        m = d < best
        best[m] = d[m]; who[m] = j; local[m] = q[m]
    reg = np.array([c[6] for c in caps])[who]
    key = local + (who % 23)[:, None] * .37           # stable per body part, moves with the bone
    n1, n2, n3, n4 = fbm(key, 9, 0), fbm(key, 4.5, 11), fbm(key, 30, 23), fbm(key, 14, 37)
    tags = np.array([c[7] for c in caps])[who]
    torn = (reg == SHIRT) & (n2 > T['tear'])
    torn |= (reg == PANTS) & (n2 > T['tear'] + .10)
    reg = np.where(torn, SKIN, reg)
    base = np.array([T['skin'], T['shirt'], T['pants'], (.035, .03, .027), (.045, .035, .025)])
    col = base[reg] * (.55 + .9 * n1)[:, None]
    col[reg == SKIN] *= np.where(n4[reg == SKIN] > .60, .55, 1.0)[:, None]       # rot blotches
    edge = (n2 > T['tear'] - .035) & ((reg == SHIRT) | (reg == PANTS))
    col[edge] *= .55                                                               # frayed rim of a tear
    col *= np.where(n3 > .66, .62, 1.0)[:, None]                                  # grime
    gore = (n2 * .5 + n4 * .5 > T['gore']) & (reg != SHOE)
    gore |= (tags == 'head') & (local[:, 2] < .038 + .03 * (n4 - .5)) & (local[:, 1] < -.04)   # bloody mouth
    gore |= torn & (n2 < T['tear'] + .025)
    col[gore] = np.array((.085, .006, .004)) * (.5 + n1[gore])[:, None]
    sock = (tags == 'head') & (np.minimum(np.linalg.norm(local - (.036, -.095, .078), axis=1),
                                          np.linalg.norm(local - (-.036, -.095, .078), axis=1)) < .033)
    col[sock] *= .18
    mouth = (tags == 'head') & ((local[:, 0] / .036) ** 2 + ((local[:, 2] - .022) / .017) ** 2 < 1) & (local[:, 1] < -.05)
    col[mouth] = (.012, .002, .002)
    teeth = mouth & (np.abs(local[:, 2] - .032) < .006) & (np.sin(local[:, 0] * 500) > -.3)
    col[teeth] = (.42, .36, .22)
    return np.clip(col, 0, 1)


def material(name, attr=True, col=(0, 0, 0), emit=0.0):
    m = bpy.data.materials.new(name); m.use_nodes = True
    nt = m.node_tree; b = nt.nodes['Principled BSDF']
    b.inputs['Roughness'].default_value = .78
    if attr:
        a = nt.nodes.new('ShaderNodeAttribute'); a.attribute_name = 'c'
        nt.links.new(a.outputs['Color'], b.inputs['Base Color'])
        tc = nt.nodes.new('ShaderNodeTexCoord'); nz = nt.nodes.new('ShaderNodeTexNoise'); nz.inputs['Scale'].default_value = 28
        bu = nt.nodes.new('ShaderNodeBump'); bu.inputs['Strength'].default_value = .6; bu.inputs['Distance'].default_value = .03
        nt.links.new(tc.outputs['Object'], nz.inputs['Vector']); nt.links.new(nz.outputs['Fac'], bu.inputs['Height'])
        nt.links.new(bu.outputs['Normal'], b.inputs['Normal'])
    else:
        b.inputs['Base Color'].default_value = (*col, 1)
        b.inputs['Emission Color'].default_value = (*col, 1); b.inputs['Emission Strength'].default_value = emit
    return m


bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
col_ = scene.collection
body_mat = material('body'); eye_mat = material('eye', False, (.42, .42, .30), .15)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); col_.objects.link(cam); scene.camera = cam
DIST, EYEH, VH, CZ = 5.2, 1.6, 2.2, .95       # perspective camera at the player's eye height
cam.location = (0, -DIST, EYEH); cam.rotation_euler = (radians(90), 0, 0)
cam.data.sensor_fit = 'VERTICAL'; cam.data.sensor_height = 32
cam.data.lens = 32 * DIST / VH; cam.data.shift_y = (CZ - EYEH) / VH


def sun(name, d, e, c, ang):
    o = bpy.data.objects.new(name, bpy.data.lights.new(name, 'SUN')); col_.objects.link(o)
    o.data.energy, o.data.color, o.data.angle = e, c, ang
    o.rotation_euler = V(*d).to_track_quat('-Z', 'Y').to_euler()


sun('key', (.45, .6, -.65), 3.8, (.88, .93, 1), .12)
sun('rim', (-.7, -.25, -.45), 2.4, (.7, .82, 1), .2)
sun('rim2', (.8, -.35, -.3), 1.2, (.8, .85, 1), .2)
wd = bpy.data.worlds.new('w'); wd.use_nodes = True; scene.world = wd
bg = wd.node_tree.nodes['Background']; bg.inputs['Color'].default_value = (.42, .47, .55, 1); bg.inputs['Strength'].default_value = .45
r = scene.render
r.engine = 'CYCLES'; scene.cycles.device = 'CPU'; scene.cycles.samples = SAMPLES
scene.cycles.use_denoising = False; r.film_transparent = True
r.resolution_x, r.resolution_y = 420, 660
r.image_settings.file_format = 'PNG'; r.image_settings.color_mode = 'RGBA'
scene.view_settings.view_transform = 'Standard'

os.makedirs(OUT, exist_ok=True)
made = []
for i in FRAMES:
    for o in made: bpy.data.objects.remove(o)
    caps, head = pose(i)
    bm = bmesh.new()
    for c in caps: capsule_mesh(bm, c)
    me = bpy.data.meshes.new('b'); bm.to_mesh(me); bm.free()
    ob = bpy.data.objects.new('b', me); col_.objects.link(ob)
    md = ob.modifiers.new('r', 'REMESH'); md.mode = 'VOXEL'; md.voxel_size = .0085
    sm = ob.modifiers.new('s', 'SMOOTH'); sm.factor = .5; sm.iterations = 3
    dg = bpy.context.evaluated_depsgraph_get()
    me2 = bpy.data.meshes.new_from_object(ob.evaluated_get(dg))
    ob.modifiers.clear(); ob.data = me2
    co = np.array([v.co for v in me2.vertices])
    c3 = colour(co, caps)
    ca = me2.color_attributes.new('c', 'FLOAT_COLOR', 'POINT')
    ca.data.foreach_set('color', np.c_[c3, np.ones(len(c3))].ravel().astype(np.float32))
    me2.materials.append(body_mat)
    for f in me2.polygons: f.use_smooth = True
    made = [ob]
    eyes = []
    for s in (-1, 1):
        p = head @ V(s * .034, -.091, .078)
        e = bmesh.new(); bmesh.ops.create_icosphere(e, subdivisions=2, radius=.011)
        m = bpy.data.meshes.new('e'); e.to_mesh(m); e.free(); m.materials.append(eye_mat)
        o = bpy.data.objects.new('e', m); col_.objects.link(o); o.location = p; made.append(o)
    bpy.context.view_layer.update()
    for s in (-1, 1):
        q = world_to_camera_view(scene, cam, head @ V(s * .034, -.103, .078))
        eyes += [int(q.x * 210), int((1 - q.y) * 330)]
    r.filepath = os.path.join(OUT, 't%d_%02d.png' % (ZT, i))
    bpy.ops.render.render(write_still=True)
    json.dump(eyes, open(os.path.join(OUT, 't%d_%02d.json' % (ZT, i)), 'w'))
