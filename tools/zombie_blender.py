# Renders zombie frames (original procedural model, no outside assets).
#   blender -b -P tools/zombie_blender.py -- TYPE FRAMES OUTDIR [SAMPLES]
# TYPE 0 man in shirt, 1 man in suit (slow), 2 woman in blouse (runner), 3 man in hoodie (runner), 4 bald man in torn undershirt,
# 5 woman in dress (slow, barefoot), 6 woman in jacket and jeans (ponytail), 7 older woman in cardigan and skirt (slow). FRAMES like 0,1,2: 0-15 walk cycle, 16-19 fall.
# Skin, clothes, sculpted head and hair are separate surfaces rebuilt for each pose; all types share one
# build and are scaled to a set height. Colours are computed in bone space so they stay put between frames. Legs use IK with a fixed stride
# (STRIDE below), so the game can advance the animation by distance and the feet do not slide.
import bpy, bmesh, sys, os, json
import numpy as np
import math
from math import sin, cos, pi, radians, sqrt, acos, atan2
from mathutils import Vector, Matrix, noise
from bpy_extras.object_utils import world_to_camera_view

argv = sys.argv[sys.argv.index('--') + 1:]
CLOSE = os.environ.get('CLOSE')                              # death close-up: one head-and-shoulders render per type
ZT = int(argv[0]); FRAMES = [int(x) for x in argv[1].split(',')]
OUT = argv[2]; SAMPLES = int(argv[3]) if len(argv) > 3 else 24
NWALK, NDIE = 16, 4

T = [  # same build for all; only height varies a few percent. 0.42: all stand upright (lean .02, drop .015, tilt 0), no hunch. arm: (upper dir, fore dir) per side, x = outward, -y = forward
    dict(name='man in shirt', height=1.90, w=1.0, stride=.90, duty=.62, lean=.02, drop=.015, lift=(.11, .035), sway=.045, roll=.09,
         arm=(((.34, -.62, -.70), (.10, -.95, -.10)), ((.42, -.30, -.86), (.12, -.80, -.55))), tilt=.0,
         skin=(.36, .34, .27), shirt=(.36, .34, .26), pants=(.035, .032, .030), hairc=(.022, .014, .008), tear=.66,
         kind='shirt', hair='man', fore=(.80, .22), sleeve=1.0),
    dict(name='man in suit', height=1.93, w=1.03, stride=.72, duty=.66, lean=.02, drop=.015, lift=(.07, .045), sway=.065, roll=.07,
         arm=(((.40, -.20, -.90), (.20, -.62, -.72)), ((.30, -.82, -.45), (-.02, -.98, .14))), tilt=.0,
         skin=(.38, .31, .24), shirt=(.020, .019, .022), pants=(.018, .017, .020), hairc=(.012, .008, .006), tear=.70,
         kind='suit', hair='man', fore=(.84, .84), sleeve=1.0),
    dict(name='woman in blouse', height=1.87, w=.94, stride=1.50, duty=.45, lean=.02, drop=.015, lift=(.24, .17), sway=.03, roll=.08,
         arm=(((.42, -.72, -.52), (.02, -.99, .02)), ((.40, -.76, -.48), (.00, -.99, -.10))), tilt=.0,
         skin=(.40, .39, .33), shirt=(.50, .48, .40), pants=(.022, .020, .024), hairc=(.016, .009, .005), tear=.68,
         kind='blouse', hair='long', fore=(.22, .22), sleeve=1.0, fem=True),
    # 3 man in hoodie, hood up, jogging
    dict(name='man in hoodie', height=1.90, w=1.0, stride=1.45, duty=.48, lean=.02, drop=.015, lift=(.22, .18), sway=.03, roll=.08,
         arm=(((.40, -.62, -.62), (.06, -.98, -.10)), ((.34, -.40, -.84), (.06, -.60, -.80))), tilt=.0,
         skin=(.30, .23, .17), shirt=(.085, .095, .115), pants=(.030, .030, .036), hairc=(.02, .012, .008), tear=.72,
         kind='hoodie', hair='hood', fore=(.97, .97), sleeve=1.0),
    # 4 bald man, torn undershirt, jeans
    dict(name='bald man in undershirt', height=1.92, w=1.02, stride=1.12, duty=.58, lean=.02, drop=.015, lift=(.13, .05), sway=.07, roll=.10,
         arm=(((.30, -.78, -.55), (.04, -.99, .08)), ((.34, -.72, -.62), (.08, -.98, -.10))), tilt=.0,
         skin=(.37, .28, .22), shirt=(.30, .29, .25), pants=(.030, .055, .110), hairc=(.02, .012, .008), tear=.60,
         kind='tank', hair='bald', fore=(0, 0), sleeve=0.0),
    # 5 woman in torn dress, barefoot, drags a leg
    dict(name='woman in dress', height=1.80, w=.90, stride=.62, duty=.68, lean=.02, drop=.015, lift=(.11, .0), sway=.06, roll=.07,
         arm=(((.38, -.10, -.92), (.12, -.40, -.90)), ((.30, -.50, -.80), (.02, -.70, -.70))), tilt=.0,
         skin=(.34, .27, .21), shirt=(.050, .068, .125), pants=(.34, .27, .21), hairc=(.050, .028, .014), tear=.62,
         kind='dress', hair='long', fore=(0, 0), sleeve=.40, fem=True, hipk=1.07, skirt=(-.42, (.050, .068, .125)), barefoot=True),
    # 6 woman in jacket and jeans, ponytail
    dict(name='woman in jacket', height=1.80, w=.92, stride=1.05, duty=.60, lean=.02, drop=.015, lift=(.12, .08), sway=.04, roll=.08,
         arm=(((.40, -.55, -.72), (.08, -.97, -.20)), ((.36, -.60, -.70), (.10, -.96, -.28))), tilt=.0,
         skin=(.27, .20, .15), shirt=(.150, .085, .050), pants=(.030, .055, .110), hairc=(.014, .008, .004), tear=.70,
         kind='jacket', hair='ponytail', fore=(.98, .98), sleeve=1.0, fem=True, hipk=1.05),
    # 7 older woman, cardigan and long skirt, slow
    dict(name='older woman in cardigan', height=1.78, w=.92, stride=.55, duty=.70, lean=.02, drop=.015, lift=(.05, .04), sway=.05, roll=.06,
         arm=(((.34, -.40, -.85), (.10, -.85, -.52)), ((.38, -.30, -.88), (.08, -.78, -.60))), tilt=.0,
         skin=(.38, .35, .30), shirt=(.160, .070, .090), pants=(.022, .021, .024), hairc=(.17, .165, .16), tear=.72,
         kind='cardigan', hair='bob', fore=(.92, .92), sleeve=1.0, fem=True, hipk=1.07, skirt=(-.52, (.050, .050, .060))),
][ZT]
W = T['w']
KIND = T['kind']
WOMAN, SUIT = bool(T.get('fem')), KIND == 'suit'
HIPK = T.get('hipk', 1.0)
HAIR = T['hair']


def V(*a): return Vector(a)
def rx(a): return Matrix.Rotation(a, 4, 'X')
def ry(a): return Matrix.Rotation(a, 4, 'Y')
def rz(a): return Matrix.Rotation(a, 4, 'Z')
def tr(v): return Matrix.Translation(v)
I4 = Matrix.Identity(4)


def pose(i):
    """Skeleton of one frame: dict with the torso frames, head frame, limbs and feet (before height scaling)."""
    die = max(0, i - NWALK + 1) / NDIE if i >= NWALK else 0.0
    p = 0.0 if i >= NWALK else i / NWALK
    ph = 2 * pi * p
    L, D = T['stride'], T['duty']
    travel = L * D
    hipz = .93 - T['drop'] - .022 * cos(2 * ph) - .25 * die
    lean = T['lean'] * (1 - die) - .25 * die
    pelvis = tr(V(T['sway'] * sin(ph), 0, hipz)) @ rz(.09 * sin(ph)) @ ry(T['roll'] * sin(ph + .6))
    spine = pelvis @ rx(lean * .45) @ rz(-.12 * sin(ph))
    chest = spine @ tr(V(0, 0, .25)) @ rx(lean * .60) @ ry(-.09 * sin(ph + .3))
    neck = chest @ tr(V(0, .0, .25))
    loll = T['tilt'] + .13 * sin(ph + 1.7) - .3 * die
    head = neck @ tr(V(0, -.028, .145)) @ rx(-lean * .85 + .08 * sin(2 * ph) - .5 * die) @ ry(loll) @ rz(.13 * sin(ph + .5))
    arms = []
    for k, s in enumerate((1, -1)):
        d1, d2 = T['arm'][k]
        wob = .09 * sin(ph + 2.4 * k)
        def aim(d, fall):
            v = V(s * d[0], d[1], d[2] + wob).normalized()
            return v.lerp(V(s * fall[0], fall[1], fall[2]).normalized(), die).normalized()
        sh = chest @ V(s * .208 * W, .0, .175)
        el = sh + aim(d1, (.5, 0, -.75)) * .31
        wr = el + aim(d2, (.25, -.3, .7)) * .28
        arms.append((s, sh, el, wr))
    legs = []
    for k, s in enumerate((1, -1)):
        q = (p + .5 * k) % 1.0
        if q < D:
            y, z = -travel / 2 + travel * q / D, 0.0
        else:
            u = (q - D) / (1 - D)
            y, z = travel / 2 - travel * u * u * (3 - 2 * u), T['lift'][k] * sin(pi * u)
        if i >= NWALK:
            y, z = (-.12 if k else .14), 0.0
        foot = V(s * .11 + (s * .03 if k else 0), y, .07 + z)
        hip = pelvis @ V(s * .09 * W, 0, -.03)
        a, b = .45, .44
        d = foot - hip
        dl = min(max(d.length, abs(a - b) + .01), a + b - .001)
        n = d.normalized()
        foot = hip + n * dl
        x = (a * a - b * b + dl * dl) / (2 * dl)
        fw = V(s * .12, -1, 0); fw = (fw - n * fw.dot(n)).normalized()
        knee = hip + n * x + fw * sqrt(max(a * a - x * x, 0))
        legs.append((s, hip, knee, foot, (.40 if k else .10), z))
    fall = I4
    if die:
        fall = tr(V(.06 * die, .05 * die, .09 * die)) @ rz(.2 * die) @ rx(-radians(88) * die ** 1.3) @ ry(.18 * die)
    return dict(pelvis=pelvis, spine=spine, chest=chest, neck=neck, head=head, arms=arms, legs=legs, fall=fall, ph=ph)


# ---------- geometry ----------
def capsule(bm, a, b, r0, r1, M=I4, flat=1.0):
    a, b = V(*a), V(*b)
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


def loft(bm, rings, n=28):
    """rings: (frame, z, half width, half depth, y offset). A closed tube through them."""
    vs = [[bm.verts.new(M @ V(a * cos(2 * pi * j / n), y + b * sin(2 * pi * j / n), z)) for j in range(n)]
          for M, z, a, b, y in rings]
    for r0, r1 in zip(vs, vs[1:]):
        for j in range(n):
            bm.faces.new((r0[j], r0[(j + 1) % n], r1[(j + 1) % n], r1[j]))
    bm.faces.new(vs[0][::-1]); bm.faces.new(vs[-1])


def finish(name, bm, voxel=None, smooth=3):
    me = bpy.data.meshes.new(name); bm.to_mesh(me); bm.free()
    ob = bpy.data.objects.new(name, me); bpy.context.scene.collection.objects.link(ob)
    if voxel:
        md = ob.modifiers.new('r', 'REMESH'); md.mode = 'VOXEL'; md.voxel_size = voxel
        sm = ob.modifiers.new('s', 'SMOOTH'); sm.factor = .5; sm.iterations = smooth
        me2 = bpy.data.meshes.new_from_object(ob.evaluated_get(bpy.context.evaluated_depsgraph_get()))
        ob.modifiers.clear(); ob.data = me2
    return ob


def paint(ob, col, M):
    """col(local coords, noise a, b, c) -> colours; local = relative to M, so patterns move with the bone."""
    me = ob.data
    co = np.array([v.co for v in me.vertices])
    q = (np.c_[co, np.ones(len(co))] @ np.array(M.inverted()).T)[:, :3]
    c = np.clip(col(q, fbm(q, 8, ZT * 7), fbm(q, 4, 11 + ZT), fbm(q, 34, 23)), 0, 1)
    ca = me.color_attributes.new('c', 'FLOAT_COLOR', 'POINT')
    ca.data.foreach_set('color', np.c_[c, np.ones(len(c))].ravel().astype(np.float32))
    me.materials.append(body_mat)
    for f in me.polygons: f.use_smooth = True


def fbm(p, sc, off):
    return np.array([noise.fractal(Vector((x * sc + off, y * sc, z * sc)), 1.0, 2.0, 4) for x, y, z in p]) * .32 + .5


BLOOD = np.array((.060, .004, .003))


def bloody(c, mask, n):
    k = (.25 + 1.7 * np.clip(n[mask] - .2, 0, 1)) * np.where(n[mask] < .40, .55, 1.0)      # dried and wet parts
    c[mask] = BLOOD * k[:, None]


def skincol(q, n1, n2, n3):
    c = np.array(T['skin']) * (.62 + .75 * n1)[:, None]
    c[n2 > .62] *= (.66, .55, .62)                     # bruised patches
    c[n3 > .68] *= .7
    return c


# head: a sculpted sphere. Coordinates relative to the head centre, -Y is the face.
HA, HB, HC = .082, .100, .124
EX, EY, EZ = .033, -.072, .016


def head_shape(d, grow=1.0):
    x, y, z = d
    low = max(0.0, -z)
    p = V(x * HA * (1 - .38 * low ** 1.7), y * HB * (1 - .10 * low), z * HC) * grow
    if y < 0 and grow == 1.0:
        def g(cx, cz, sx, sz): return math.exp(-((p.x - cx) / sx) ** 2 - ((p.z - cz) / sz) ** 2)
        front = min(1.0, -y * 1.6)
        dy = .019 * (g(EX, EZ, .019, .014) + g(-EX, EZ, .019, .014))      # eye sockets
        dy -= .011 * (g(EX, .042, .030, .009) + g(-EX, .042, .030, .009))  # brow
        dy -= .022 * g(0, -.016, .011, .017) + .008 * g(0, .008, .008, .022)  # nose
        dy -= .007 * (g(.050, -.012, .018, .012) + g(-.050, -.012, .018, .012))
        dy += .009 * (g(.046, -.045, .016, .022) + g(-.046, -.045, .016, .022))  # hollow cheeks
        dy += (.046 if CLOSE else .030) * min(1.0, 1.6 * g(0, -.056, .022, .017))                  # open mouth
        dy -= .008 * g(0, -.092, .022, .014)                                  # chin
        if CLOSE:                                                              # sunken: deep sockets and cheeks, wasted temples, torn flesh
            dy += .020 * (g(EX, EZ, .020, .016) + g(-EX, EZ, .020, .016))
            dy -= .006 * (g(EX, .042, .032, .008) + g(-EX, .042, .032, .008))
            dy += .017 * (g(.047, -.035, .017, .026) + g(-.047, -.035, .017, .026))
            dy -= .006 * (g(.055, -.006, .016, .009) + g(-.055, -.006, .016, .009))   # cheekbones stand out
            sg, lift = (-1 if ZT % 2 else 1), .012 * (ZT // 2 % 3 - 1)                # wounds differ between types
            dy += .013 * g(-.048 * sg, -.040, .013, .019) + .010 * g(.026 * sg, .060 - abs(lift), .011, .014)
            p.x *= 1 - .16 * math.exp(-((p.z + .040) / .030) ** 2) - .07 * math.exp(-((p.z - .045) / .025) ** 2)
        p.y += dy * front
    return p


def sphere_mesh(M, fn, subdiv, keep=None):
    bm = bmesh.new()
    bmesh.ops.create_icosphere(bm, subdivisions=subdiv, radius=1)
    dirs = {v: v.co.normalized().copy() for v in bm.verts}
    if keep:
        bmesh.ops.delete(bm, geom=[f for f in bm.faces if not keep(f.calc_center_median().normalized())], context='FACES')
    for v in bm.verts:
        v.co = M @ fn(dirs[v])
    return bm


def headcol(q, n1, n2, n3):
    c = skincol(q, n1, n2, n3)
    x, y, z = q.T
    front = y < -.035
    for s in (-1, 1):                                      # dark rotten sockets
        d = np.sqrt(((x - s * EX) / .022) ** 2 + ((z - EZ) / .017) ** 2)
        k = np.clip(1.45 - d, 0, 1)[:, None] * front[:, None]
        c = c * (1 - k) + np.array((.035, .006, .008)) * k
    c[front & (np.abs(x) < .007) & (z < -.026) & (z > -.036)] *= .3
    mr = (x / .030) ** 2 + ((z + .056) / .021) ** 2
    blood = front & (z < -.030) & (((x / (.046 + .03 * (n2 - .5))) ** 2 + ((z + .070) / (.052 + .06 * (n1 - .5))) ** 2) < 1)
    blood |= (n2 > .70) & (n1 > .52)
    bloody(c, blood, n3)
    mouth = front & (mr < 1)
    c[mouth] = (.008, .001, .001)
    teeth = mouth & (mr > .45) & (np.abs(np.abs(z + .056) - .013) < .0045) & (np.sin(x * 620) > -.55)
    c[teeth] = (.40, .32, .17)
    if CLOSE:                                            # skin detail that only shows up close: veins, blotches, scratches
        vein = front & ~mouth & (np.abs(np.sin(x * 210 + 9 * n1 + z * 60) * np.sin(z * 170 + 8 * n2)) < .07) & (n3 > .42)
        c[vein] *= np.array((.55, .42, .60))
        c[~mouth] *= (.72 + .56 * fbm(q, 160, 3))[~mouth][:, None]
        gash = front & (np.abs((x - .034) * .8 + (z - .052) + .006 * (n2 - .5)) < .0028) & (np.abs(x - .034) < .026)
        c[gash] = (.09, .004, .004)
        drip = front & (z < -.02) & (np.sin(x * 520 + 6 * n1) > .86) & (np.abs(x) < .05)
        c[drip] = (.07, .002, .002)
        def d2(cx, cz, sx, sz): return np.sqrt(((x - cx) / sx) ** 2 + ((z - cz) / sz) ** 2) + 1.1 * (fbm(q, 90, 3) - .5)
        for s in (-1, 1):                                   # bruised hollows
            k = np.clip(1.6 - d2(s * EX, EZ - .004, .027, .023), 0, 1)[:, None] * front[:, None]
            c = c * (1 - k) + np.array((.028, .003, .010)) * k
            c *= 1 - .6 * (np.clip(1.4 - d2(s * .047, -.030, .018, .030), 0, 1) * front)[:, None]
        for cx, cz, sx, sz in ((-.048, -.040, .017, .024), (.026, .060, .014, .017), (.052, .012, .007, .020)):
            sg, lift = (-1 if ZT % 2 else 1), .012 * (ZT // 2 % 3 - 1)
            d = d2(cx * sg, cz - abs(lift) if cz > 0 else cz + lift * (cx > 0), sx, sz)
            c[front & (d < 1.35)] = (.050, .001, .001)        # ragged bloody rim
            raw = front & (d < .95)
            c[raw] = np.array((.30, .018, .012)) * (.35 + 1.3 * fbm(q * np.array((1, 1, .3)), 260, 3))[raw][:, None]
        bone = front & (d2(.027 * (-1 if ZT % 2 else 1), .062 - abs(.012 * (ZT // 2 % 3 - 1)), .005, .007) < 1); c[bone] = (.45, .36, .22)
        tooth = front & (d2(-.048 * (-1 if ZT % 2 else 1), -.042, .012, .013) < 1) & (np.sin(x * 700) > -.2) & (np.abs(np.abs(z + .043) - .005) < .004)
        c[tooth] = (.38, .29, .14)
        run = np.zeros(len(x), bool)                        # blood running from eyes, nose, wounds and scalp
        for cx, top, ln, w in ((EX, EZ - .012, .075, .0035), (-EX - .006, EZ - .012, .050, .0028), (.004, -.026, .030, .004),
                               (.026, .048, .060, .0032), (-.020, .095, .050, .0045), (-.048, -.055, .050, .005)):
            run |= (np.abs(x - cx - .004 * np.sin(z * 160 + cx * 900)) < w * (.6 + n2)) & (z < top) & (z > top - ln)
        run &= front & ~mouth
        c[run] = (.11, .002, .001)
        smear = front & ~mouth & (z < -.015 + .05 * (n1 - .5)) & (fbm(q, 55, 4) > .46)
        smear |= front & ~mouth & (fbm(q + 3.1, 48, 4) > .62)
        c[smear] = c[smear] * .2 + np.array((.10, .002, .001))
    return c


def build_head(M):
    ob = finish('head', sphere_mesh(M, head_shape, 6))
    paint(ob, headcol, M)
    # hair: a shell over the top and back of the skull
    def keep(d):
        z = d.z * HC; y = d.y * HB
        line = .082 if y < -.04 else (.048 if y < .0 else -.055)
        if WOMAN: line = .075 if y < -.05 else -.09
        return z > line + .006 * sin(40 * d.x + 23 * d.y)
    def hfn(d):
        k = noise.noise(d * 7 + V(3, 1, 2))
        p = head_shape(d, 1.07 + .06 * k + (.05 if WOMAN else 0))
        if d.z > 0: p.z += .006
        return p
    parts = [] if HAIR in ('bald', 'hood') else [finish('hair', sphere_mesh(M, hfn, 5, keep))]
    if HAIR in ('long', 'bob'):                            # hair behind and beside the face: shoulder length, or a bob to the chin
        e = 0 if HAIR == 'long' else .05
        bm = bmesh.new()
        for s in (-1, 1):
            capsule(bm, (s * .080, .000, .05), (s * .098, .005, -.14 + e), .030, .022, M, .9)
            capsule(bm, (s * .055, .050, .02), (s * .070, .055, -.17 + e), .048, .030, M, .8)
        capsule(bm, (0, .070, .05), (0, .075, -.15 + e), .075, .048, M, .65)
        parts.append(finish('locks', bm, .007, 2))
    if HAIR == 'ponytail':                                 # tied back, hanging behind the skull
        bm = bmesh.new()
        capsule(bm, (0, .088, .045), (0, .128, -.020), .030, .026, M, .9)
        capsule(bm, (0, .128, -.020), (0, .140, -.165), .026, .012, M, .9)
        parts.append(finish('tail', bm, .006, 2))
    for o in parts:
        paint(o, lambda q, n1, n2, n3: np.array(T['hairc']) * (.4 + 1.4 * fbm(q * np.array((1, 1, .12)), 140, 5))[:, None], M)
    if HAIR == 'hood':                                     # hood up: a fabric shell with an opening for the face
        def hkeep(d): return not (d.y < -.26 and abs(d.x) < .62 and -.80 < d.z < .66) and d.z > -.70
        def hood(d):
            k = noise.noise(d * 5 + V(1, 4, 2))
            p = head_shape(d, 1.17 + .05 * k)
            if d.y > 0 and d.z < 0.2: p.z -= .02 * d.y; p.y += .016 * d.y
            return p
        ho = finish('hood', sphere_mesh(M, hood, 5, hkeep))
        paint(ho, lambda q, n1, n2, n3: np.array(T['shirt']) * (.62 + .7 * n1)[:, None] * (1 - .3 * np.clip(np.sin(q[:, 2] * 70 + 6 * n2), 0, 1) ** 3)[:, None], M)
        parts.append(ho)
    eyes = []
    for s in (-1, 1):
        bm = bmesh.new(); bmesh.ops.create_icosphere(bm, subdivisions=3, radius=.0105, matrix=M @ tr(V(s * EX, EY + (.017 if CLOSE else 0), EZ)))
        o = finish('eye', bm); o.data.materials.append(eye_mat); eyes.append(o)
        if CLOSE:                                          # pin-prick pupils
            bm = bmesh.new(); bmesh.ops.create_icosphere(bm, subdivisions=2, radius=.0028, matrix=M @ tr(V(s * EX, EY + .0072, EZ)))
            o = finish('pupil', bm); o.data.materials.append(pupil_mat); eyes.append(o)
    return [ob] + parts + eyes


# torso
def torso_rings(S):
    P, sp, ch = S['pelvis'], S['spine'], S['chest']
    if WOMAN:
        h = HIPK
        return [(P, .02, .140 * h, .098 * h, 0), (sp, .12, .112, .084, 0), (sp, .23, .128, .096, -.004),
                (ch, .06, .152, .118, -.012), (ch, .14, .168, .100, .0), (ch, .205, .170, .082, .006), (ch, .25, .070, .055, .006)]
    j = .008 if SUIT else 0
    return [(P, .00, .148 * W + j, .102 + j, 0), (sp, .12, .135 * W + j, .095 + j, 0), (sp, .23, .150 * W + j, .106 + j, 0),
            (ch, .08, .180 * W + j, .120 + j, -.004), (ch, .165, .205 * W + j, .108 + j, .002),
            (ch, .225, .185 * W + j, .082, .008), (ch, .265, .072, .060, .006)]


def shirtcol(q, n1, n2, n3):
    """Torso colours in chest coordinates."""
    x, y, z = q.T
    front = y < -.02
    c = np.array(T['shirt']) * (.66 + .7 * n1)[:, None]
    c *= (1 - .28 * np.clip(np.sin(z * 90 + 7 * n2 + x * 18), 0, 1) ** 3)[:, None]        # creases
    c *= np.where(n3 > .66, .6, 1.0)[:, None]
    skin = skincol(q, n1, n2, n3)
    if SUIT:
        vw = np.clip((z + .09) * .30, 0, .098)
        vee = front & (np.abs(x) < vw)
        lapel = front & ~vee & (np.abs(x) < vw + .034) & (z > -.07)
        c[lapel] = np.array((.040, .038, .044)) * (.7 + .6 * n1[lapel])[:, None]
        c[front & ~vee & (np.abs(np.abs(x) - vw - .036) < .006) & (z > -.07)] *= .25
        c[vee] = np.array((.42, .40, .34)) * (.6 + .7 * n1[vee])[:, None]
        tie = front & (np.abs(x - .006 * np.sin(z * 14)) < .022 + .030 * np.clip(.10 - z, 0, .2) * .5) & (z < .21) & (z > -.16)
        c[tie] = np.array((.16, .012, .012)) * (.6 + .8 * n1[tie])[:, None]
        for bz in (-.11, -.19):
            c[front & (x ** 2 + (z - bz) ** 2 < .010 ** 2)] = (.09, .08, .07)
    elif KIND in ('shirt', 'blouse'):
        neck = front & (np.abs(x) < np.clip((z - (.075 if WOMAN else .085)) * .50, 0, .07))
        c[neck] = skin[neck]
        c[front & ~neck & (np.abs(x) < .005)] *= .35                                       # button line
        for bz in (.04, -.035, -.11, -.185):
            c[front & ((x - .010) ** 2 + (z - bz) ** 2 < .0065 ** 2)] = (.05, .04, .03)
    elif KIND == 'hoodie':
        pocket = front & (z < -.06) & (z > -.20) & (np.abs(x) < .105)
        c[pocket] *= .70
        c[front & (np.abs(z + .06) < .004) & (np.abs(x) < .105)] *= .35                    # pocket seam
        for sx in (-.024, .024):                                                           # drawstrings
            c[front & (np.abs(x - sx - .004 * np.sin(z * 25)) < .0045) & (z > -.04) & (z < .17)] = (.30, .30, .28)
    elif KIND == 'tank':
        strap = (np.abs(x) > .125) & (z > .02)
        scoop = (z > .09) & (np.abs(x) < .105) & front
        back = ~front & (z > .13) & (np.abs(x) < .095)
        bare = strap | scoop | back | (z < -.12 + .10 * (n1 - .5))                          # straps, wide neckline, ragged hem
        c[bare] = skin[bare]
    elif KIND == 'dress':
        scoop = front & (z > .105) & (np.abs(x) < np.clip((z - .105) * 1.5 + .035, 0, .13))
        c[scoop] = skin[scoop]
        c[np.abs(z + .115) < .008] *= .45                                                  # waist seam
        c[np.sin(x * 95 + n1 * 6) * np.sin(z * 95 + n2 * 6) > .82] *= 1.9                  # faded print
    elif KIND == 'jacket':
        tee = front & (np.abs(x) < .045 + .006 * np.sin(z * 22))
        c[tee] = np.array((.28, .28, .30)) * (.6 + .8 * n1[tee])[:, None]
        c[front & (np.abs(np.abs(x) - .049) < .004)] *= .30                                # zip edges
        neck = front & (z > .16) & (np.abs(x) < np.clip((z - .14) * .6, 0, .06))
        c[neck] = skin[neck]
        c[front & (z < -.02) & (z > -.07) & (np.abs(np.abs(x) - .115) < .045)] *= .55     # pocket flaps
    elif KIND == 'cardigan':
        blouse = front & (np.abs(x) < .052 + .005 * np.sin(z * 18))
        c[blouse] = np.array((.40, .38, .34)) * (.6 + .8 * n1[blouse])[:, None]
        neck = front & (z > .17) & (np.abs(x) < np.clip((z - .15) * .5, 0, .05))
        c[neck] = skin[neck]
        for bz in (.07, .00, -.07, -.14):
            c[front & ((x - .058) ** 2 + (z - bz) ** 2 < .0075 ** 2)] = (.10, .08, .07)
        c *= (1 - .20 * np.clip(np.sin(z * 150) * np.sin(x * 150), 0, 1))[:, None]         # knit
    torn = (n2 > T['tear']) & (z < .10) & (z > -.22)
    c[torn] = skin[torn] * .55
    c[(n2 > T['tear'] - .025) & (n2 <= T['tear'])] *= .45
    # blood soaked down from the chin, with runs and spatter
    wid = np.clip(.012 + (z + .20) * .24, .012, .095) * (.45 if SUIT else 1.0) + .10 * (n2 - .5) + .05 * (n1 - .5)
    soak = front & (np.abs(x - (.015 if ZT else -.015)) < wid) & (z > -.14 + .35 * (n1 - .5))
    runs = front & (np.sin(x * 150 + 9 * n2) > (.95 if SUIT else .83)) & (np.abs(x) < .085) & (z > -.33 + .5 * (n1 - .45))
    spat = (n1 > .63) & (n3 > .55) | (n2 < .30) & (n1 > .55)
    m = soak | runs | spat | (torn & (n3 > .5))
    if SUIT: m &= ~(tie & (n1 < .58)) & ~(vee & (np.abs(x) > .030) & (n1 < .60))
    bloody(c, m, n3 * .6 + n1 * .4)
    if not SUIT:
        belt = z < -.245
        c[belt & (z < -.26)] = np.array(T['pants']) * 1.2
    return c


def build_body(S):
    ch = S['chest']
    obs = []
    bm = bmesh.new()
    loft(bm, torso_rings(S))
    for s, sh, el, wr in S['arms']:                        # shoulders and sleeves
        capsule(bm, ch @ V(s * .10 * W, .006, .19), sh, .068 * W, .066 * W)
        sl = T['sleeve']
        if sl > 0: capsule(bm, sh, sh.lerp(el, sl), .063 * W, .063 * W + (.046 * W - .063 * W) * sl)
        f = T['fore'][0 if s > 0 else 1]
        if f > 0:
            if SUIT: capsule(bm, el, el.lerp(wr, f), .047, .038)
            elif f > .5: capsule(bm, el, el.lerp(wr, f), .045, .033)                 # long sleeve (the shirt man has one torn off)
            else: capsule(bm, el, el.lerp(wr, f), .045, .040)
    top = finish('top', bm, .0075, 4); paint(top, shirtcol, ch); obs.append(top)
    if KIND in ('shirt', 'suit', 'blouse', 'jacket', 'cardigan'):
        # collar flaps
        bm = bmesh.new()
        for s in (-1, 1):
            pts = [(s * .016, -.080, .222), (s * .050, -.066, .262), (s * .078, -.082, .218), (s * .052, -.106, .188)]
            vs = [bm.verts.new(ch @ V(*p)) for p in pts]
            bm.faces.new(vs if s > 0 else vs[::-1])
        col = finish('collar', bm); obs.append(col)
        base = np.array((.45, .43, .36) if SUIT else T['shirt']) * .72
        def ccol(q, n1, n2, n3):
            c = base * (.8 + .5 * n1)[:, None]
            bloody(c, (n2 > .55) & (q[:, 0] > -.04), n3)
            return c
        bmx = bmesh.new(); bmx.from_mesh(col.data); bmesh.ops.subdivide_edges(bmx, edges=bmx.edges[:], cuts=8, use_grid_fill=True)
        bmx.to_mesh(col.data); bmx.free(); paint(col, ccol, ch)
    # neck, bare arms and hands
    bm = bmesh.new()
    capsule(bm, ch @ V(0, .006, .17), S['head'] @ V(0, .012, -.055), .058, .047)
    for s, sh, el, wr in S['arms']:
        if T['sleeve'] < 1: capsule(bm, sh.lerp(el, T['sleeve'] * .9), el, .054 * W, .041)      # bare upper arm
        capsule(bm, el, wr, .040, .026)
        ax = (wr - el).normalized()
        side = ax.cross(V(0, 0, 1)); side = (side if side.x * s > 0 else -side).normalized()     # thumb-to-little-finger axis, outward
        down = ax.cross(side); down = down if down.z < 0 else -down
        palm = wr + ax * .065 + down * .012
        for o in (-.022, 0, .022):
            capsule(bm, wr, palm + side * o, .024, .019)
        for f in range(4):
            o = (f - 1.5)
            a = palm + side * (o * .023)
            b = a + (ax * .80 + side * (o * .22) + down * .22).normalized() * .056
            c = b + (ax * .30 + side * (o * .18) + down * .90).normalized() * (.050 - .004 * abs(o))
            capsule(bm, a, b, .0125, .0105); capsule(bm, b, c, .0105, .0075)
        a = wr + ax * .02 - side * .025
        b = a + (ax * .6 - side * .7 + down * .25).normalized() * .048
        capsule(bm, a, b, .017, .013); capsule(bm, b, b + (ax * .7 + down * .6).normalized() * .034, .013, .009)
    sk = finish('skin', bm, .0055, 2); obs.append(sk)
    wrists = np.array([S['fall'] @ a[3] for a in S['arms']])
    def armcol(q, n1, n2, n3):
        qq = (np.c_[q, np.ones(len(q))] @ np.array(ch).T)[:, :3]
        c = skincol(q, n1, n2, n3)
        near = np.min([np.linalg.norm(qq - np.array(a[3]), axis=1) for a in S['arms']], axis=0)
        bloody(c, (near < .17) & (n1 * .6 + n2 * .4 > .49) | (n2 > .64) | ((q[:, 2] > .2) & (q[:, 1] < -.01) & (n1 > .42)), n3)
        return c
    paint(sk, armcol, ch)
    # trousers and shoes
    bm = bmesh.new()
    loft(bm, [(S['pelvis'], -.085, .125 * W, .082, 0), (S['pelvis'], .0, .150 * W, .104, 0), (S['pelvis'], .06, .136 * W, .094, 0)])
    for s, hip, knee, foot, turn, z in S['legs']:
        capsule(bm, hip, knee, .088 * W, .057 * W)
        capsule(bm, knee, knee.lerp(foot, .93), .058, .044)
    pants = finish('pants', bm, .0085, 3); obs.append(pants)
    def pcol(q, n1, n2, n3):
        c = np.array(T['pants']) * (.6 + .85 * n1)[:, None]
        c *= np.where(n3 > .66, .65, 1.0)[:, None]
        c *= (1 - .35 * np.clip(np.sin(q[:, 2] * 55 + 9 * n2 + q[:, 0] * 30), 0, 1) ** 3)[:, None]
        c[(np.abs(q[:, 2] - .03) < .014)] *= .3                                           # waistband
        c[n2 > T['tear'] + .06] = np.array(T['skin']) * .3
        bloody(c, (n2 > .60) & (n1 > .54) & (q[:, 2] > -.55), n3 * .7)
        return c
    paint(pants, pcol, S['pelvis'])
    if 'skirt' in T:
        hem, scol = T['skirt']
        bm = bmesh.new()
        loft(bm, [(S['pelvis'], .06, .134 * HIPK, .098 * HIPK, 0), (S['pelvis'], -.05, .185, .138, 0),
                  (S['pelvis'], hem * .5, .215, .160, 0), (S['pelvis'], hem, .245, .182, 0)], 32)
        sk_ = finish('skirt', bm, .009, 3); obs.append(sk_)
        def scolf(q, n1, n2, n3):
            c = np.array(scol) * (.6 + .85 * n1)[:, None]
            c *= (1 - .30 * np.clip(np.sin(np.arctan2(q[:, 1], q[:, 0]) * 15 + 5 * n2), 0, 1) ** 2)[:, None]
            if KIND == 'dress': c[np.sin(q[:, 0] * 80 + n1 * 6) * np.sin(q[:, 2] * 80 + n2 * 6) > .82] *= 1.9
            c[(q[:, 2] < hem + .07 + .06 * (n1 - .5))] *= .55                              # grimy, ragged hem
            bloody(c, (n2 > .62) & (n1 > .52) & (q[:, 2] < -.10), n3)
            return c
        paint(sk_, scolf, S['pelvis'])
    bm = bmesh.new()
    for s, hip, knee, foot, turn, z in S['legs']:
        ft = tr(foot) @ rz(s * turn) @ rx(0 if z < .02 else .3)
        capsule(bm, (0, .03, -.015), (0, -.13, -.038), .055, .042, ft)
    shoes = finish('shoes', bm, .007, 2); obs.append(shoes)
    if T.get('barefoot'):
        def feetcol(q, n1, n2, n3):
            c = np.array(T['skin']) * (.55 + .8 * n1)[:, None]
            bloody(c, (n2 > .66) | (n3 > .78), n3)
            return c
        paint(shoes, feetcol, I4)
    else:
        paint(shoes, lambda q, n1, n2, n3: np.array((.020, .015, .012)) * (.5 + n1)[:, None], I4)
    return obs


def build(S):
    obs = build_body(S) + build_head(S['head'])
    return obs


# one scale per type, so that the walking zombie stands T['height'] metres tall on average
def top_of(i):
    return (pose(i)['head'] @ V(0, 0, HC * 1.1)).z


SCALE = T['height'] / (sum(top_of(i) for i in range(NWALK)) / NWALK)


def material(name, attr=True, col=(0, 0, 0), emit=0.0):
    m = bpy.data.materials.new(name); m.use_nodes = True
    nt = m.node_tree; b = nt.nodes['Principled BSDF']
    b.inputs['Roughness'].default_value = .78
    if attr:
        a = nt.nodes.new('ShaderNodeAttribute'); a.attribute_name = 'c'
        nt.links.new(a.outputs['Color'], b.inputs['Base Color'])
        tc = nt.nodes.new('ShaderNodeTexCoord'); nz = nt.nodes.new('ShaderNodeTexNoise'); nz.inputs['Scale'].default_value = 28
        bu = nt.nodes.new('ShaderNodeBump'); bu.inputs['Strength'].default_value = .35; bu.inputs['Distance'].default_value = .03
        nt.links.new(tc.outputs['Object'], nz.inputs['Vector']); nt.links.new(nz.outputs['Fac'], bu.inputs['Height'])
        nt.links.new(bu.outputs['Normal'], b.inputs['Normal'])
    else:
        b.inputs['Base Color'].default_value = (*col, 1)
        b.inputs['Emission Color'].default_value = (*col, 1); b.inputs['Emission Strength'].default_value = emit
    return m


bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
col_ = scene.collection
body_mat = material('body'); pupil_mat = material('pupil', False, (.02, 0, 0)); eye_mat = material('eye', False, (.55, .57, .46), .22)
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); col_.objects.link(cam); scene.camera = cam
DIST, EYEH, VH, CZ = 5.2, 1.6, 2.3, .92       # perspective camera at the player's eye height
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
r.resolution_x, r.resolution_y = 450, 690
r.image_settings.file_format = 'PNG'; r.image_settings.color_mode = 'RGBA'
scene.view_settings.view_transform = 'Standard'

os.makedirs(OUT, exist_ok=True)
if CLOSE:
    S = pose(FRAMES[0]); made = build(S)
    for o in made: o.data.transform(Matrix.Scale(SCALE, 4) @ S['fall'])
    h = Matrix.Scale(SCALE, 4) @ S['fall'] @ S['head'] @ V(0, 0, 0)
    d = .85
    nt = body_mat.node_tree; bs = nt.nodes['Principled BSDF']       # blood is wet: redder surfaces are glossier
    at = next(n for n in nt.nodes if n.type == 'ATTRIBUTE'); sep = nt.nodes.new('ShaderNodeSeparateColor')
    sub = nt.nodes.new('ShaderNodeMath'); sub.operation = 'SUBTRACT'; mr = nt.nodes.new('ShaderNodeMapRange')
    nt.links.new(at.outputs['Color'], sep.inputs['Color'])
    nt.links.new(sep.outputs['Red'], sub.inputs[0]); nt.links.new(sep.outputs['Green'], sub.inputs[1])
    nt.links.new(sub.outputs[0], mr.inputs['Value'])
    for k, v in (('From Min', .025), ('From Max', .09), ('To Min', .8), ('To Max', .28)): mr.inputs[k].default_value = v
    nt.links.new(mr.outputs['Result'], bs.inputs['Roughness'])
    for n in body_mat.node_tree.nodes:                      # finer, deeper skin grain
        if n.type == 'TEX_NOISE': n.inputs['Scale'].default_value = 110; n.inputs['Detail'].default_value = 6
        if n.type == 'BUMP': n.inputs['Strength'].default_value = .8; n.inputs['Distance'].default_value = .012
    cam.location = (h.x, h.y - d, h.z - .10); cam.rotation_euler = (radians(96), 0, 0)
    cam.data.sensor_height = 32; cam.data.lens = 32 * d / .56; cam.data.shift_y = -.03
    r.resolution_x = r.resolution_y = 512
    r.filepath = os.path.join(OUT, 'close%d.png' % ZT)
    bpy.ops.render.render(write_still=True)
    sys.exit(0)
print('TYPE', ZT, 'scale %.4f stride %.3f' % (SCALE, T['stride'] * SCALE))
made = []
for i in FRAMES:
    for o in made: bpy.data.objects.remove(o)
    S = pose(i)
    made = build(S)
    M = Matrix.Scale(SCALE, 4) @ S['fall']
    for o in made:
        o.data.transform(M)
    eyes = []
    bpy.context.view_layer.update()
    for sd in (-1, 1):
        q = world_to_camera_view(scene, cam, M @ S['head'] @ V(sd * EX, EY - .014, EZ))
        eyes += [int(q.x * 225), int((1 - q.y) * 345)]
    r.filepath = os.path.join(OUT, 't%d_%02d.png' % (ZT, i))
    bpy.ops.render.render(write_still=True)
    json.dump(eyes, open(os.path.join(OUT, 't%d_%02d.json' % (ZT, i)), 'w'))
