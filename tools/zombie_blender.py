# Renders zombie frames (original procedural model, no outside assets).
#   blender -b -P tools/zombie_blender.py -- TYPE FRAMES OUTDIR [SAMPLES]
# TYPE 0 man in shirt, 1 man in suit (slow), 2 woman in blouse (runner), 3 man in hoodie (runner), 4 balding man in torn undershirt (stubble round the sides),
# 5 woman in dress (slow, barefoot), 6 woman in jacket and jeans (ponytail), 7 older woman in cardigan and skirt (slow). FRAMES like 0,1,2: 0-15 walk cycle, 16-19 fall,
# 20-22 reaching with the arm on the right of the screen (arm coming up, hand open, hand clawing), 23-25 the same with the other arm (0.96).
# Skin, clothes, sculpted head and hair are separate surfaces rebuilt for each pose; all types share one
# build and are scaled to the same height (0.98). Colours are computed in bone space so they stay put between frames. Legs use IK with a fixed stride
# (STRIDE below), so the game can advance the animation by distance and the feet do not slide.
import bpy, bmesh, sys, os, json
import numpy as np
import math
from math import sin, cos, pi, radians, sqrt, acos, atan2
from mathutils import Vector, Matrix, noise
from bpy_extras.object_utils import world_to_camera_view

argv = sys.argv[sys.argv.index('--') + 1:]
CLOSE = os.environ.get('CLOSE')                              # death close-up: one head-and-shoulders render per type
PIN = os.environ.get('PIN')                                 # 0.51: the zombie bent over the camera (the player lies under it), body without the head
ZT = int(argv[0]); FRAMES = [int(x) for x in argv[1].split(',')]
OUT = argv[2]; SAMPLES = int(argv[3]) if len(argv) > 3 else 24
NWALK, NDIE = 16, 4

T = [  # 0.98: one height for all; women have their own build (see SLIM, torso_rings). 0.42: all stand upright (lean .02, drop .015, tilt 0), no hunch. arm: (upper dir, fore dir) per side, x = outward, -y = forward
    dict(name='man in shirt', height=1.90, w=1.0, stride=.90, duty=.62, lean=.02, drop=.015, lift=(.11, .035), sway=.045, roll=.09,
         arm=(((.34, -.62, -.70), (.10, -.95, -.10)), ((.42, -.30, -.86), (.12, -.80, -.55))), tilt=.0,
         skin=(.36, .34, .27), shirt=(.060, .105, .150), pants=(.035, .032, .030), hairc=(.022, .014, .008), tear=.66,
         kind='shirt', hair='short', fore=(.80, .22), sleeve=1.0),
    dict(name='man in suit', height=1.90, w=1.03, stride=.72, duty=.66, lean=.02, drop=.015, lift=(.07, .045), sway=.065, roll=.07,
         arm=(((.40, -.20, -.90), (.20, -.62, -.72)), ((.30, -.82, -.45), (-.02, -.98, .14))), tilt=.0,
         skin=(.38, .31, .24), shirt=(.020, .019, .022), pants=(.018, .017, .020), hairc=(.012, .008, .006), tear=.70,
         kind='suit', hair='side', fore=(.84, .84), sleeve=1.0),
    dict(name='woman in blouse', height=1.90, w=.94, stride=1.50, duty=.45, lean=.02, drop=.015, lift=(.24, .17), sway=.03, roll=.08,
         arm=(((.42, -.72, -.52), (.02, -.99, .02)), ((.40, -.76, -.48), (.00, -.99, -.10))), tilt=.0,
         skin=(.40, .39, .33), shirt=(.12, .20, .16), pants=(.022, .020, .024), hairc=(.016, .009, .005), tear=.68,
         kind='blouse', hair='long', fore=(.22, .22), sleeve=1.0, fem=True),
    # 3 man in hoodie, hood down, short cropped hair, jogging
    dict(name='man in hoodie', height=1.90, w=1.0, stride=1.45, duty=.48, lean=.02, drop=.015, lift=(.22, .18), sway=.03, roll=.08,
         arm=(((.40, -.62, -.62), (.06, -.98, -.10)), ((.34, -.40, -.84), (.06, -.60, -.80))), tilt=.0,
         skin=(.30, .23, .17), shirt=(.085, .095, .115), pants=(.030, .030, .036), hairc=(.02, .012, .008), tear=.72,
         kind='hoodie', hair='crop', fore=(.97, .97), sleeve=1.0),
    # 4 bald man, torn undershirt, jeans
    dict(name='bald man in undershirt', height=1.90, w=1.02, stride=1.12, duty=.58, lean=.02, drop=.015, lift=(.13, .05), sway=.07, roll=.10,
         arm=(((.30, -.78, -.55), (.04, -.99, .08)), ((.34, -.72, -.62), (.08, -.98, -.10))), tilt=.0,
         skin=(.37, .28, .22), shirt=(.30, .29, .25), pants=(.030, .055, .110), hairc=(.02, .012, .008), tear=.60,
         kind='tank', hair='stubble', fore=(0, 0), sleeve=0.0),
    # 5 woman in torn dress, barefoot, drags a leg
    dict(name='woman in dress', height=1.90, w=.90, stride=.62, duty=.68, lean=.02, drop=.015, lift=(.11, .0), sway=.06, roll=.07,
         arm=(((.38, -.10, -.92), (.12, -.40, -.90)), ((.30, -.50, -.80), (.02, -.70, -.70))), tilt=.0,
         skin=(.34, .27, .21), shirt=(.050, .068, .125), pants=(.34, .27, .21), hairc=(.050, .028, .014), tear=.62,
         kind='dress', hair='long', fore=(0, 0), sleeve=.40, fem=True, hipk=1.07, skirt=(-.42, (.050, .068, .125)), barefoot=True),
    # 6 woman in jacket and jeans, ponytail
    dict(name='woman in jacket', height=1.90, w=.92, stride=1.05, duty=.60, lean=.02, drop=.015, lift=(.12, .08), sway=.04, roll=.08,
         arm=(((.40, -.55, -.72), (.08, -.97, -.20)), ((.36, -.60, -.70), (.10, -.96, -.28))), tilt=.0,
         skin=(.27, .20, .15), shirt=(.150, .085, .050), pants=(.030, .055, .110), hairc=(.014, .008, .004), tear=.70,
         kind='jacket', hair='ponytail', fore=(.98, .98), sleeve=1.0, fem=True, hipk=1.05),
    # 7 older woman, cardigan and long skirt, slow
    dict(name='older woman in cardigan', height=1.90, w=.92, stride=.55, duty=.70, lean=.02, drop=.015, lift=(.05, .04), sway=.05, roll=.06,
         arm=(((.34, -.40, -.85), (.10, -.85, -.52)), ((.38, -.30, -.88), (.08, -.78, -.60))), tilt=.0,
         skin=(.38, .35, .30), shirt=(.160, .070, .090), pants=(.022, .021, .024), hairc=(.17, .165, .16), tear=.72,
         kind='cardigan', hair='bob', fore=(.92, .92), sleeve=1.0, fem=True, hipk=1.07, skirt=(-.52, (.050, .050, .060))),
][ZT]
W = T['w']
KIND = T['kind']
WOMAN, SUIT = bool(T.get('fem')), KIND == 'suit'
HIPK = T.get('hipk', 1.0)
SLIM = .82 if WOMAN else 1.0                  # 0.98: thinner arms, neck and calves
HANDS = .72 if WOMAN else .80                 # 0.98: size of the hanging hands
HAIR = T['hair']


PA = [float(x) for x in os.environ.get('PINA', '1.12,.36,.05,.08,.12,.22,.14,0,-.12,.18').split(',')]   # spine, chest, head pitch; upper arm out, back, down; forearm back; extra neck; forearm out, down
def V(*a): return Vector(a)
def rx(a): return Matrix.Rotation(a, 4, 'X')
def ry(a): return Matrix.Rotation(a, 4, 'Y')
def rz(a): return Matrix.Rotation(a, 4, 'Z')
def tr(v): return Matrix.Translation(v)
I4 = Matrix.Identity(4)


# 0.96: the reach. Per stage (coming up, open, clawing): direction of the whole arm (x outward, -y toward the camera), direction of the
# fingers and how far they are curled. 1.13: the arm is straight from the shoulder (one direction for upper arm and forearm) and angled
# far enough out that its full length shows instead of foreshortening into the shoulder.
REACH = [((.48, -.62, -.62), (.45, -.72, -.53), .38),
         ((.54, -.84, .03), (.40, -.55, .73), .22),
         ((.52, -.85, -.07), (.42, -.78, .46), .52)]
HANDK = 1.0      # 0.98: life size (was 1.45)
# 0.97: while reaching, the body turns and leans toward the player (who is on the reaching side). Radians at full strength: turn about
# the vertical, lean forward (toward the player), tip sideways. LEAN_STAGE: share of it per stage, so the body goes over with the arm.
TURN, FWD, TIP = radians(22), radians(14), radians(7)
LEAN_STAGE = (.55, 1.0, 1.0)
SHIFT = .19 if ZT == 4 else .16      # 1.13: the reaching frames move this far (m) away from the arm, so the hand stays inside the sprite


def reach_pose(i):
    """Frames 20-25: from the standing pose of walk frame 0: feet planted, the body turned and leaning to the player, one arm out."""
    k, stage = divmod(i - NWALK - NDIE, 3)
    s = 1 if k == 0 else -1
    S = pose(0)
    d = V(s * REACH[stage][0][0], REACH[stage][0][1], REACH[stage][0][2]).normalized()
    w = LEAN_STAGE[stage]
    pivot = S['pelvis'] @ V(0, 0, 0)
    def about(M): return tr(pivot) @ M @ tr(-pivot)
    body = about(rz(s * TURN * w) @ ry(s * TIP * w) @ rx(FWD * w))     # everything above the hips
    hips = about(rz(s * TURN * w * .45))                              # the hips follow only part of the way
    for n in ('spine', 'chest', 'neck'): S[n] = body @ S[n]
    S['head'] = body @ S['head'] @ rx(-FWD * w * .6) @ ry(-s * TIP * w * .5)   # the face stays up, on the player
    S['pelvis'] = hips @ S['pelvis']
    S['arms'] = [(a[0], body @ a[1], a[2], a[3]) for a in S['arms']]
    S['legs'] = [(a[0], hips @ a[1]) + tuple(a[2:]) for a in S['legs']]
    S['footyaw'] = s * TURN * w * .45
    arms = []
    for s_, sh, el, wr in S['arms']:
        if s_ == s:
            sh = sh + V(0, -.07, .012)                                   # the shoulder goes forward with the arm
            el = sh + d * .31                                            # 1.13: elbow locked straight
            wr = el + d * .29
        else:
            el = sh + V(s_ * .18, -.05, -1).normalized() * .31
            wr = el + V(s_ * .02, -.22, -1).normalized() * .28
        arms.append((s_, sh, el, wr))
    legs = []
    for s_, hip, knee, foot, turn, z in S['legs']:
        foot = hips @ V(s_ * .14, -.15 if s_ == s else .13, .07)         # braced, the leg of the reaching side in front
        a, b = .45, .44
        d = foot - hip
        dl = min(max(d.length, abs(a - b) + .01), a + b - .001)
        n = d.normalized()
        foot = hip + n * dl
        x = (a * a - b * b + dl * dl) / (2 * dl)
        fw = V(s_ * .12, -1, 0); fw = (fw - n * fw.dot(n)).normalized()
        legs.append((s_, hip, hip + n * x + fw * sqrt(max(a * a - x * x, 0)), foot, turn, 0.0))
    S.update(arms=arms, legs=legs, reach=s, stage=stage, shift=-s * SHIFT * w)
    return S


# 1.15: profile frames, for a zombie that has not noticed the player, and for its turn toward him. They follow the reach frames:
# 26-33 shuffle in profile (arms hanging), 34-35 standing (looking ahead / head hung), 36-38 the turn (90, 60, 30 degrees: the head
# comes round first, then the body, and the arms rise). Unmirrored, the figure faces the right of the screen.
SIDE0, NSIDE, NSIDEW = 26, 13, 8
SIDE_STRIDE = .9                        # metres per shuffle cycle after scaling (walk() in main.c uses the same cap)
TURNS = [(90, 42, 0.0), (60, 24, .40), (30, 6, .75)]   # body yaw, how far the head leads it, how far the arms are up


def side_pose(i):
    k = i - SIDE0
    walking, turning = k < NSIDEW, k >= NSIDEW + 2
    yaw, lead, up = TURNS[k - NSIDEW - 2] if turning else (90, 0, 0.0)
    L = min(T['stride'], SIDE_STRIDE / SCALE)
    D = max(T['duty'], .62)
    p = k / NSIDEW if walking else 0.0
    ph = 2 * pi * p
    droop = .12 if walking else (.30 if k == NSIDEW + 1 else .10) if not turning else .08 * (1 - up)
    lean = .05 * (1 - up)
    hipz = .93 - T['drop'] - (.014 * cos(2 * ph) if walking else 0) + .035 * (1 - up)     # straighter knees: they show in profile
    pelvis = tr(V(0, 0, hipz)) @ rz(.07 * sin(ph) if walking else 0) @ ry(T['roll'] * .5 * sin(ph + .6) if walking else 0)
    spine = pelvis @ rx(lean * .6)
    chest = spine @ tr(V(0, 0, .25)) @ rx(lean)
    neck = chest @ tr(V(0, 0, .25))
    head = neck @ tr(V(0, -.028, .145)) @ rx(droop + (.04 * sin(2 * ph) if walking else 0)) @ ry(.07 if k == NSIDEW + 1 else 0)
    pivot = neck @ V(0, 0, 0)
    head = tr(pivot) @ rz(-radians(lead)) @ tr(-pivot) @ head          # the face comes round before the shoulders
    arms = []
    for n, s in enumerate((1, -1)):
        sh = chest @ V(s * (.180 if WOMAN else .208 * W), 0, .175)
        swing = .16 * sin(ph + pi * n) if walking else 0.0
        hang1, hang2 = V(s * .13, -.04 + swing, -1).normalized(), V(s * .02, -.20 + swing * 1.3, -1).normalized()
        d1, d2 = T['arm'][n]
        u = hang1.lerp(V(s * d1[0], d1[1], d1[2]).normalized(), up).normalized()
        f = hang2.lerp(V(s * d2[0], d2[1], d2[2]).normalized(), up).normalized()
        el = sh + u * .31
        arms.append((s, sh, el, el + f * .28))
    legs = []
    for n, s in enumerate((1, -1)):
        if walking:
            q = (p + .5 * n) % 1.0
            if q < D:
                y, z = -L * D / 2 + L * q, 0.0
            else:
                v = (q - D) / (1 - D)
                y, z = L * D / 2 - L * D * v * v * (3 - 2 * v), min(T['lift'][n], .06) * sin(pi * v)
        elif turning:                                           # it steps round: one foot, then the other
            j = k - NSIDEW - 2
            y, z = ((-.04, .07), (.0, .0), (.0, .0))[j] if n == 0 else ((.06, .0), (-.02, .08), (.03, .0))[j]
        else:
            y, z = (-.07 if n else .08), 0.0
        foot = V(s * .11, y, .07 + z)
        hip = pelvis @ V(s * .09 * W, 0, -.03)
        a, b = .45, .44
        d = foot - hip
        dl = min(max(d.length, abs(a - b) + .01), a + b - .001)
        m = d.normalized()
        foot = hip + m * dl
        x = (a * a - b * b + dl * dl) / (2 * dl)
        fw = V(s * .12, -1, 0); fw = (fw - m * fw.dot(m)).normalized()
        legs.append((s, hip, hip + m * x + fw * sqrt(max(a * a - x * x, 0)), foot, .12, z))
    return dict(pelvis=pelvis, spine=spine, chest=chest, neck=neck, head=head, arms=arms, legs=legs, fall=I4, ph=ph, yaw=radians(yaw))


def pose(i):
    """Skeleton of one frame: dict with the torso frames, head frame, limbs and feet (before height scaling)."""
    if i >= SIDE0: return side_pose(i)
    if i >= NWALK + NDIE: return reach_pose(i)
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
        sh = chest @ V(s * (.180 if WOMAN else .208 * W), .0, .175)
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


def paint(ob, col, M, limbs=False):
    """col(local coords, noise a, b, c) -> colours; local = relative to M, so patterns move with the bone.
    0.57: set_fields() gives the colour functions the world coordinates of the vertices (CURCO) and, with limbs=True, the arm and leg coordinates (ARMF, LEGF)."""
    me = ob.data
    co = np.array([v.co for v in me.vertices])
    q = (np.c_[co, np.ones(len(co))] @ np.array(M.inverted()).T)[:, :3]
    set_fields(co, limbs)
    global HEADC
    if col is headcol and HEADC is not None and len(HEADC) == len(co):          # 0.58: head colours are in head space, the same in every frame
        c = HEADC
    else:
        c = np.clip(col(q, fbm(q, 8, ZT * 7), fbm(q, 4, 11 + ZT), fbm(q, 34, 23)), 0, 1)
        if col is headcol: HEADC = c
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


# 0.58: the gore and rot that only the close-up had is now on every head, scaled up (GS) so it reads at 30 px tall
GS = 1.0 if CLOSE else 1.5
SGN = -1 if ZT % 2 else 1                                          # which side the wounds are on
EYE_OUT = {1: 1, 4: -1, 6: 1}.get(ZT)                              # looks with one eye gone (side)
HEADC = None
# head: a sculpted sphere. Coordinates relative to the head centre, -Y is the face.
HA, HB, HC = .082, .100, .124
EX, EY, EZ = .033, -.072, .016


def head_shape(d, grow=1.0):
    x, y, z = d
    low = max(0.0, -z)
    p = V(x * HA * (.95 if WOMAN else 1.0) * (1 - (.52 if WOMAN else .38) * low ** 1.7), y * HB * (1 - .10 * low), z * HC) * grow
    if y < 0 and grow == 1.0:
        def g(cx, cz, sx, sz): return math.exp(-((p.x - cx) / sx) ** 2 - ((p.z - cz) / sz) ** 2)
        front = min(1.0, -y * 1.6)
        dy = .019 * (g(EX, EZ, .019, .014) + g(-EX, EZ, .019, .014))      # eye sockets
        dy -= (.004 if WOMAN else .011) * (g(EX, .042, .030, .009) + g(-EX, .042, .030, .009))  # brow
        dy -= .022 * g(0, -.016, .011, .017) + .008 * g(0, .008, .008, .022)  # nose
        dy -= .007 * (g(.050, -.012, .018, .012) + g(-.050, -.012, .018, .012))
        dy += .009 * (g(.046, -.045, .016, .022) + g(-.046, -.045, .016, .022))  # hollow cheeks
        dy += (.046 if CLOSE else .030) * min(1.0, 1.6 * g(0, -.056, .022, .017))                  # open mouth
        dy -= .008 * g(0, -.092, .022, .014)                                  # chin
        if True:                                                               # sunken: deep sockets and cheeks, wasted temples, torn flesh (0.58: on every head)
            dy += .020 * (g(EX, EZ, .020, .016) + g(-EX, EZ, .020, .016))
            dy -= .006 * (g(EX, .042, .032, .008) + g(-EX, .042, .032, .008))
            dy += .017 * (g(.047, -.035, .017, .026) + g(-.047, -.035, .017, .026))
            dy -= .006 * (g(.055, -.006, .016, .009) + g(-.055, -.006, .016, .009))   # cheekbones stand out
            sg, lift = (-1 if ZT % 2 else 1), .012 * (ZT // 2 % 3 - 1)                # wounds differ between types
            dy += .013 * GS * g(-.048 * sg, -.040, .013 * GS, .019 * GS) + .010 * GS * g(.026 * sg, .060 - abs(lift), .011 * GS, .014 * GS)
            dy += .011 * GS * g(.046 * sg, -.078, .014 * GS, .011 * GS)                  # 0.58: jaw torn open, flesh gone from the chin side
            dy += .008 * GS * g(.052 * sg, .012, .008 * GS, .018 * GS)                   # 0.58: the long gouge beside the eye
            dy -= .004 * g(0, -.056, .030, .012)                                          # lips rotted back from the teeth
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
    # 0.58: rotting skin all over the face: sallow green-grey, purple-black necrotic patches, lividity under the eyes, flaking pale skin
    gr_ = (.80 * sstep(.46, .64, .55 * n1 + .45 * n3))[:, None]
    c = c * (1 - gr_) + gr_ * np.array((.15, .21, .095)) * (.55 + .9 * n3)[:, None]
    nec = (sstep(.62, .72, n2) * sstep(.42, .54, n1))[:, None]
    c = c * (1 - .85 * nec) + .85 * nec * np.array((.050, .030, .034))
    for s_ in (-1, 1):
        bag = np.clip(1.5 - np.sqrt(((x - s_ * EX) / .030) ** 2 + ((z - EZ + .020) / .014) ** 2), 0, 1)[:, None] * front[:, None]
        c = c * (1 - .75 * bag) + .75 * bag * np.array((.060, .030, .060))
    flake = (front & (sstep(.66, .70, n3) > .5) & (n1 > .45))
    c[flake] = np.array((.52, .47, .38)) * (.7 + .5 * n2[flake])[:, None]
    mr = (x / .030) ** 2 + ((z + .056) / .021) ** 2
    blood = front & (z < -.030) & (((x / (.046 + .03 * (n2 - .5))) ** 2 + ((z + .070) / (.052 + .06 * (n1 - .5))) ** 2) < 1)
    blood |= (n2 > (.70 if CLOSE else .78)) & (n1 > .52)
    bloody(c, blood, n3)
    if WOMAN:                                             # 0.98: full, dark lips round the open mouth
        c[front & (mr >= 1) & ((x / .030) ** 2 + ((z + .056) / .029) ** 2 < 1)] = (.13, .012, .022)
    mouth = front & (mr < 1)
    c[mouth] = (.008, .001, .001)
    teeth = mouth & (mr > .45) & (np.abs(np.abs(z + .056) - .013) < (.0045 if CLOSE else .0075)) & (np.sin(x * 620) > -.55)
    c[teeth] = (.40, .32, .17)
    if True:                                             # wounds (0.58: every head); the fine skin detail below only in the close-up
        vein = front & ~mouth & (np.abs(np.sin(x * 210 + 9 * n1 + z * 60) * np.sin(z * 170 + 8 * n2)) < .07) & (n3 > .42)
        c[vein] *= np.array((.55, .42, .60))
        if CLOSE: c[~mouth] *= (.72 + .56 * fbm(q, 160, 3))[~mouth][:, None]
        gash = front & (np.abs((x - .034) * .8 + (z - .052) + .006 * (n2 - .5)) < .0028) & (np.abs(x - .034) < .026)
        c[gash] = (.09, .004, .004)
        drip = front & (z < -.02) & (np.sin(x * 520 + 6 * n1) > .86) & (np.abs(x) < .05)
        c[drip] = (.07, .002, .002)
        F90 = fbm(q, 90, 3)
        FIB = fbm(q * np.array((1, 1, .3)), 260, 3)
        sg = SGN
        def d2(cx, cz, sx, sz): return np.sqrt(((x - cx) / (sx * GS)) ** 2 + ((z - cz) / (sz * GS)) ** 2) + 1.1 * (F90 - .5)
        for s in (-1, 1):                                   # bruised hollows
            k = np.clip(1.6 - d2(s * EX, EZ - .004, .027, .023), 0, 1)[:, None] * front[:, None]
            c = c * (1 - k) + np.array((.028, .003, .010)) * k
            c *= 1 - .6 * (np.clip(1.4 - d2(s * .047, -.030, .018, .030), 0, 1) * front)[:, None]
        for cx, cz, sx, sz in ((-.048, -.040, .017, .024), (.026, .060, .014, .017), (.052, .012, .007, .020)):
            sg, lift = (-1 if ZT % 2 else 1), .012 * (ZT // 2 % 3 - 1)
            d = d2(cx * sg, cz - abs(lift) if cz > 0 else cz + lift * (cx > 0), sx, sz)
            c[front & (d < 1.35)] = (.050, .001, .001)        # ragged bloody rim
            raw = front & (d < .95)
            c[raw] = np.array((.30, .018, .012)) * (.35 + 1.3 * FIB)[raw][:, None]
        bone = front & (d2(.027 * (-1 if ZT % 2 else 1), .062 - abs(.012 * (ZT // 2 % 3 - 1)), .005, .007) < 1); c[bone] = (.45, .36, .22)
        # 0.58: more gore: jaw torn open (raw flesh, bone and teeth showing), a gouge beside the eye, exposed skull on the brow, dark-red rim
        for cx, cz, sx, sz in ((.046 * sg, -.078, .014, .011),):
            d = d2(cx, cz, sx, sz)
            c[front & (d < 1.35)] = (.050, .001, .001)
            raw = front & (d < .95)
            c[raw] = np.array((.30, .018, .012)) * (.35 + 1.3 * FIB)[raw][:, None]
            core = front & (d < .45); c[core] = (.030, .002, .002)
        jb = front & (d2(.046 * sg, -.078, .014, .011) < .50) & (np.sin(x * 700) > -.35) & (np.abs(np.abs(z + .078) - .004) < .0035); c[jb] = (.40, .31, .15)   # lower teeth in the torn jaw
        sk_ = front & (d2(.026 * sg, .060 - abs(.012 * (ZT // 2 % 3 - 1)), .020, .026) < .75)                                                                       # bare skull on the brow
        c[sk_] = np.array((.45, .38, .26)) * (.65 + .6 * n3[sk_])[:, None]
        c[sk_ & (np.abs(np.sin((x - .026 * sg) * 520 + 9 * n2)) < .06)] = (.05, .02, .015)                                                                          # cracks
        tooth = front & (d2(-.048 * (-1 if ZT % 2 else 1), -.042, .012, .013) < 1) & (np.sin(x * 700) > -.2) & (np.abs(np.abs(z + .043) - .005 * GS) < .004 * GS)
        c[tooth] = (.38, .29, .14)
        run = np.zeros(len(x), bool)                        # blood running from eyes, nose, wounds and scalp
        for cx, top, ln, w in ((EX, EZ - .012, .075, .0035), (-EX - .006, EZ - .012, .050, .0028), (.004, -.026, .030, .004),
                               (.026, .048, .060, .0032), (-.020, .095, .050, .0045), (-.048, -.055, .050, .005)):
            run |= (np.abs(x - cx - .004 * np.sin(z * 160 + cx * 900)) < w * (.6 + n2)) & (z < top) & (z > top - ln)
        run &= front & ~mouth
        c[run] = (.11, .002, .001)
        smear = front & ~mouth & (z < -.015 + .05 * (n1 - .5)) & (fbm(q, 55, 4) > (.46 if CLOSE else .66))
        smear |= front & ~mouth & (fbm(q + 3.1, 48, 4) > (.62 if CLOSE else .76))
        c[smear] = c[smear] * .2 + np.array((.10, .002, .001))
    return c


# ---------- hair: real strands grown from the scalp (0.47) ----------
# Guide strands are grown over the skull and fall under gravity (they slide along the head and shoulders instead of passing through),
# then every guide gets children that clump together, wave, and sometimes fly away. Everything is in head space (-Y is the face),
# built once per type (seeded), then moved with the head for each pose, so the hair is the same in every frame.
# hs keys: kind, L path length (m), K points per strand, G guides, C children per guide, n0 first push out of the scalp (1 = straight up),
# wf follow the combing direction, wg gravity per step, thick how far the strand sits off the skull, wave/wfreq waviness,
# frizz share of fly-aways, clump tip width, matted share of blood and dirt clumps, grey share of grey strands, rad radius, base brightness
HS = {
    0: dict(kind='short', L=.040, K=8, G=1500, C=4, n0=.14, wf=.45, wg=.060, thick=(.001, .0035), wave=.0014, wfreq=3, frizz=.03,
            clump=.0034, matted=.08, grey=.04, rad=.0024, base=2.6, px=.020, part=0),
    1: dict(kind='side', L=.072, K=12, G=1500, C=4, n0=.10, wf=.50, wg=.070, thick=(.001, .0030), wave=.0012, wfreq=2, frizz=.015,
            clump=.0030, matted=.07, grey=.03, rad=.0022, base=3.4, px=.032, part=1),
    2: dict(kind='long', L=.36, K=24, G=2600, C=6, n0=.04, wf=.30, wg=.40, thick=(.0015, .0035), wave=.0014, wfreq=1.2, frizz=.004,
            clump=.0018, matted=.03, grey=.02, rad=.0014, base=2.5, px=.012, part=1, wr=.0016, lenj=(.92, 1.02), noise=.004, taper=.40, tone=.06,
            xmax=(.092, .122), xpull=.85),
    3: dict(kind='crop', L=.026, K=7, G=1700, C=4, n0=.22, wf=.30, wg=.040, thick=(.001, .0028), wave=.0018, wfreq=5, frizz=.05,
            clump=.0030, matted=.06, grey=.02, rad=.0023, base=2.6, px=0, part=0),
    4: dict(kind='stubble', L=.016, K=5, G=1100, C=3, n0=.95, wf=.05, wg=.010, thick=(.002, .004), wave=.0008, wfreq=3, frizz=.02,
            clump=.0020, matted=.04, grey=.30, rad=.0011, base=2.4, px=0, part=0),
    5: dict(kind='long', L=.44, K=26, G=2600, C=6, n0=.04, wf=.30, wg=.38, thick=(.0015, .0035), wave=.0026, wfreq=1.5, frizz=.005,
            clump=.0020, matted=.03, grey=.02, rad=.0014, base=1.45, px=0.0, part=1, wr=.0016, lenj=(.92, 1.02), noise=.004, taper=.40, tone=.06,
            xmax=(.092, .122), xpull=.85),
    6: dict(kind='ponytail', L=.34, K=48, G=2300, C=6, n0=.05, wf=2.4, wg=.16, thick=(.0015, .0035), wave=.0010, wfreq=1.6, frizz=.004,
            clump=.0022, matted=.05, grey=.02, rad=.0015, base=2.9, px=0, part=0, wr=.0018, noise=.006, taper=.5, tone=.07, hug=1),
    7: dict(kind='bob', L=.30, K=20, G=2400, C=6, n0=.05, wf=.30, wg=.40, thick=(.0015, .0035), wave=.0018, wfreq=1.3, frizz=.005,
            clump=.0020, matted=.03, grey=.0, rad=.0014, base=.62, px=.010, part=1, wr=.0016, lenj=(.94, 1.03), noise=.004, taper=.40, tone=.06,
            xmax=(.090, .104), xpull=.9),}[ZT]
if CLOSE: HS['rad'] *= .66
HAIR = HS['kind']

TIE = np.array((.060, .070, -.010))                                  # where the ponytail is tied
SH_C, SH_R = np.array((0, .035, -.385)), np.array((.225, .135, .205))   # shoulders as seen from the head (for hair to rest on)
CROWN = np.array((0, .030, .115))


def _hline(y):
    if WOMAN:
        return np.interp(y, [-.10, -.06, -.03, 0, .03, .05], [.078, .076, .040, -.010, -.070, -.090])
    return np.interp(y, [-.10, -.06, -.03, -.005, .02, .045], [.084, .082, .060, .030, -.020, -.060])


def _scalp(P):
    """Radii of the head (as used by head_shape) at points P: returns (ax, ay, az)."""
    low = np.clip(-P[..., 2] / HC, 0, 1)
    return HA * (1 - .38 * low ** 1.7), HB * (1 - .10 * low), HC + 0 * low


def _collide(P, thick, avoid=None):
    """Push points out of the head (grown by thick), the neck and the shoulders. Returns P and the contact normal (0 where free)."""
    N = np.zeros_like(P)
    ax, ay, az = _scalp(P)
    q = np.stack([P[..., 0] / (ax + thick), P[..., 1] / (ay + thick), P[..., 2] / (az + thick)], -1)
    r = np.linalg.norm(q, axis=-1)
    hit = r < 1
    nrm = np.stack([P[..., 0] / (ax + thick) ** 2, P[..., 1] / (ay + thick) ** 2, P[..., 2] / (az + thick) ** 2], -1)
    nrm /= np.linalg.norm(nrm, axis=-1, keepdims=True) + 1e-9
    P = np.where(hit[..., None], P / np.maximum(r, 1e-6)[..., None], P); N = np.where(hit[..., None], nrm, N)
    if avoid is not None:                          # keep most strands off the face: they pass beside it, not across it
        fx = (np.abs(P[..., 0]) < .072 + thick) & (P[..., 1] < -.030) & (P[..., 2] < .080) & (P[..., 2] > -.140) & avoid
        sx = np.where(P[..., 0] >= 0, 1.0, -1.0)
        P = np.where(fx[..., None], np.stack([sx * (.072 + thick), P[..., 1], P[..., 2]], -1), P)
        N = np.where(fx[..., None], np.stack([sx, 0 * sx, 0 * sx], -1), N)
    # neck: a cylinder round the spine below the skull
    dx, dy = P[..., 0], P[..., 1] - .03
    rr = np.sqrt(dx * dx + dy * dy)
    hit = (rr < .058 + thick * .5) & (P[..., 2] < -.09) & (P[..., 2] > -.45)
    k = (.058 + thick * .5) / np.maximum(rr, 1e-6)
    P = np.where(hit[..., None], np.stack([dx * k, dy * k + .03, P[..., 2]], -1), P)
    N = np.where(hit[..., None], np.stack([dx / np.maximum(rr, 1e-6), dy / np.maximum(rr, 1e-6), 0 * dx], -1), N)
    # shoulders
    t = (np.asarray(thick) * .6)[..., None]
    q = (P - SH_C) / (SH_R + t)
    r = np.linalg.norm(q, axis=-1)
    hit = r < 1
    nrm = (P - SH_C) / (SH_R + t) ** 2; nrm /= np.linalg.norm(nrm, axis=-1, keepdims=True) + 1e-9
    P = np.where(hit[..., None], SH_C + (P - SH_C) / np.maximum(r, 1e-6)[..., None], P); N = np.where(hit[..., None], nrm, N)
    return P, N


def _unit(a): return a / (np.linalg.norm(a, axis=-1, keepdims=True) + 1e-9)


def _surface_normal(P):
    ax, ay, az = _scalp(P)
    return _unit(np.stack([P[..., 0] / ax ** 2, P[..., 1] / ay ** 2, P[..., 2] / az ** 2], -1))


def _tangent(f, n): return _unit(f - n * (f * n).sum(-1, keepdims=True))


def make_hair():
    rng = np.random.default_rng(31 * ZT + 5)
    hs = HS; K, G, C = hs['K'], hs['G'], hs['C']
    kind = hs['kind']
    # ---- roots, thicker in the middle than at the hairline ----
    roots = []
    while len(roots) < G:
        d = rng.normal(size=(4000, 3)); d /= np.linalg.norm(d, axis=1, keepdims=True)
        x, y, z = d[:, 0] * HA, d[:, 1] * HB, d[:, 2] * HC
        if kind == 'stubble':                           # a horseshoe round the sides and back, thin on top
            ok = (z < .035 - .02 * (np.abs(d[:, 0])) + .006 * np.sin(55 * x + 20 * y)) & (z > -.075) & (y > -.015) & (np.abs(d[:, 0]) > .35 - .35 * (y > .02))
            p = ok * (.35 + .65 * (z < .01))
        else:
            line = _hline(y) + .004 * np.sin(38 * d[:, 0] + 15 * d[:, 1]) + .003 * np.sin(95 * x + 7)
            if kind == 'ponytail': line = line + .02 * (y < -.04)       # pulled back: a clean high hairline
            p = np.clip((z - line) / .014, 0, 1) ** 1.3
        keep = rng.random(len(d)) < p
        roots.extend(d[keep].tolist())
    roots = np.array(roots[:G])
    P = np.array([list(head_shape(Vector(tuple(d)))) for d in roots])
    n = _surface_normal(P)
    P = P - n * .002
    # ---- combing direction per root ----
    x = P[:, 0]; y = P[:, 1]
    rad = _tangent(P - CROWN, n)
    fw = np.clip((-y + .02) / .08, 0, 1)[:, None]             # 0.48: weight of the front hair, which is swept back over the crown, not down the forehead
    bk = np.zeros_like(P); bk[:, 1] = 1.0
    if kind == 'short': f = _tangent(rad + bk * fw * 1.3 + rng.normal(size=P.shape) * .25, n)
    elif kind == 'crop': f = _tangent(rad + bk * fw * 1.0 + rng.normal(size=P.shape) * .5, n)
    elif kind == 'stubble': f = rad
    elif kind == 'side':                                  # side parting, combed across and back, greasy
        sg = np.sign(x - hs['px'])[:, None]
        f = _tangent(np.concatenate([sg * .8, .5 + 0 * sg, 0 * sg], 1) + rad * .25 + bk * fw * .9, n)
    elif kind in ('long', 'bob'):                         # parted, falls to both sides
        sg = np.sign(x - hs['px'] + .002 * np.sin(90 * y))[:, None]
        side = np.concatenate([sg, 0 * sg, 0 * sg], 1)
        w = np.clip((-y + .06) / .10, .15, 1)[:, None]    # front hair goes sideways, back hair just falls
        back = np.concatenate([0 * sg, np.ones_like(sg), 0 * sg], 1)
        f = _tangent(side * (.9 * w) + back * (.55 * w ** 2 + .75 * fw[:, 0:1] * w) + rad * (.35 + .6 * (1 - w)), n)
    else:                                                 # ponytail: everything is brushed to the tie
        f = _tangent(TIE - P, n)
    v = _unit(n * hs['n0'] + f * (1 - hs['n0']))
    ds = hs['L'] / (K - 1)
    thick = rng.uniform(*hs['thick'], size=G)
    avoid = rng.random(G) < (.0 if kind in ('stubble', 'crop') else (.995 if kind in ('long', 'bob') else .93))
    if kind == 'ponytail': ds = .0085
    Lcap = hs['L'] * rng.uniform(.82, 1.12, G)
    if kind == 'long': Lcap = hs['L'] * rng.uniform(*hs.get('lenj', (.62, 1.12)), G)
    tail_len = hs['L'] * rng.uniform(.80, 1.10, G)
    zcut = np.full(G, -9.0)
    if kind == 'bob': Lcap = hs['L'] * rng.uniform(*hs['lenj'], G)
    if kind == 'bob': zcut = -.112 + rng.normal(size=G) * .007
    pts = np.zeros((G, K, 3)); pts[:, 0] = P
    pos = P.copy(); alive = np.ones(G, bool); path = np.zeros(G); nal = np.full(G, K)
    down = np.array((0, 0, -1.0))
    gathered = np.zeros(G, bool)
    tail_start = np.zeros(G)
    for k in range(1, K):
        s = k / (K - 1)
        nn = _surface_normal(pos)
        ft = _tangent(f if kind != 'ponytail' else (TIE - pos), nn)
        wf = hs['wf'] * (1 - s * .6)
        wg = hs['wg'] * ((.40 + .9 * s) if kind in ('long', 'bob') else (.12 + 1.1 * s))
        if kind == 'ponytail':
            wg = np.where(gathered, .10 + .05 * s, 0.0)[:, None]
            wf = np.where(gathered, 0, hs['wf'])[:, None]
        else:
            wg = wg + 0 * path[:, None]; wf = wf + 0 * path[:, None]
        near = ((np.abs(pos[:, 0]) < .105) & (pos[:, 1] < -.01) & (pos[:, 2] < .10) & (pos[:, 2] > -.15) & avoid)[:, None]
        sx = np.where(pos[:, 0:1] >= 0, 1.0, -1.0)
        outv = np.concatenate([sx, 0 * sx, 0.0 * np.ones_like(sx)], 1) * np.clip((.105 - np.abs(pos[:, 0:1])) / .05, 0, 1)
        v = _unit(v + ft * wf + down * wg + near * outv * .22 + rng.normal(size=v.shape) * hs.get('noise', .014))
        pos = np.where(alive[:, None], pos + v * ds, pos)
        if 'xmax' in hs:                                  # 0.50: long hair hangs in a narrow band beside the neck, not in a wide tent
            lim = hs['xmax'][0] + (hs['xmax'][1] - hs['xmax'][0]) * np.clip((-.05 - pos[:, 2]) / .30, 0, 1)
            over = np.clip(np.abs(pos[:, 0]) - lim, 0, None)
            sgx = np.sign(pos[:, 0])
            pos[:, 0] -= sgx * over * hs.get('xpull', .85) * (pos[:, 2] < -.03)
            v[:, 0] -= sgx * over * 4.0
        if 'xmax' in hs or hs.get('hug'):                 # 0.50: above the ears the hair lies on the skull (no brim round the forehead)
            ax_, ay_, az_ = _scalp(pos)
            rr = np.sqrt((pos[:, 0] / ax_) ** 2 + (pos[:, 1] / ay_) ** 2 + (pos[:, 2] / az_) ** 2)
            rmax = 1 + (thick + .0035 + .009 * np.clip((pos[:, 2] - .03) / .08, 0, 1)) / .095
            hug = (pos[:, 2] > -.035) & (rr > rmax) & (pos[:, 1] > -.09)
            pos = np.where(hug[:, None], pos * (rmax / np.maximum(rr, 1e-6))[:, None], pos)
        pos, nc = _collide(pos, thick, avoid)
        dn = (v * nc).sum(-1, keepdims=True)
        v = np.where((np.abs(nc).sum(-1) > 0)[:, None], _unit(v - nc * np.minimum(dn, 0) * 1.0 + nc * .02), v)
        if kind == 'ponytail':
            near = np.linalg.norm(pos - TIE, axis=1) < .024
            new = near & ~gathered
            v = np.where(new[:, None], _unit(np.array((.12, -.32, -.93)) + rng.normal(size=v.shape) * .07), v)
            tail_start = np.where(new, path, tail_start)
            gathered |= near
            pos = np.where(new[:, None], TIE + rng.normal(size=pos.shape) * np.array((.012, .008, .004)), pos)
        pts[:, k] = pos
        path = path + np.where(alive, ds, 0)
        if kind == 'ponytail':
            end = (gathered & (path - tail_start > tail_len)) | (path > .95)
        else:
            end = (path > Lcap) | (pos[:, 2] < zcut)
        newly = alive & end
        nal = np.where(newly, k + 1, nal)
        alive &= ~end
    nal = np.where(alive, K, nal)
    jump = np.linalg.norm(np.diff(pts, axis=1), axis=2) > 2.6 * ds + .004          # a snap through the face keep-out: cut the strand there
    first = np.where(jump.any(1), jump.argmax(1) + 1, K)
    nal = np.minimum(nal, np.maximum(first, 4))
    if kind == 'ponytail':                       # strands that never reached the tie are cut at the scalp (stay short)
        nal = np.where(gathered, nal, np.minimum(nal, 6))
    # ---- children ----
    S = G * C
    gi = np.repeat(np.arange(G), C)
    cp = pts[gi].copy(); cn = nal[gi]
    ss = np.linspace(0, 1, K)[None, :, None]
    # tangent frame along the guide
    t = np.gradient(cp, axis=1); t = _unit(t + 1e-9 * np.array((0, 0, -1)))
    ref = np.where((np.abs(t[..., 2]) < .9)[..., None], np.array((0, 0, 1.0)), np.array((1.0, 0, 0)))
    b1 = _unit(np.cross(t, ref)); b2 = np.cross(t, b1)
    a1 = rng.normal(size=(S, 1, 1)); a2 = rng.normal(size=(S, 1, 1))
    wr, wt = hs.get('wr', .0035), hs['clump'] * rng.uniform(.5, 1.5, (S, 1, 1))
    amp = wr * (1 - ss) + wt * ss
    off = (b1 * a1 + b2 * a2) * amp
    # waves: the whole lock waves together, with some difference between strands
    ph = rng.uniform(0, 2 * pi, G)[gi][:, None, None] + rng.normal(size=(S, 1, 1)) * .5
    wv = hs['wave'] * ss ** .8 * np.sin(2 * pi * hs['wfreq'] * ss + ph)
    wv2 = hs['wave'] * ss ** .8 * np.cos(2 * pi * hs['wfreq'] * .83 * ss + ph * 1.3)
    off = off + b1 * wv + b2 * wv2 * .6
    fr = (rng.random(S) < hs['frizz'])[:, None, None]                  # fly-aways
    fv = _unit(rng.normal(size=(S, 1, 3))) * rng.uniform(.010, .028, (S, 1, 1)) * ss ** 2
    off = off + fr * fv
    cp = cp + off
    thick_c = thick[gi] + rng.uniform(-.002, .003, S)
    shp = cp.shape
    cp, _ = _collide(cp.reshape(-1, 3), np.repeat(thick_c, K), np.repeat(avoid[gi] | (rng.random(S) < .0), K))
    cp = cp.reshape(shp)
    dev = np.linalg.norm(cp - pts[gi], axis=2).max(1)                  # 0.48: a child that strays far from its lock is a spike, not hair
    rise = (cp[:, :, 2].max(1) - cp[:, 0, 2])
    bad = (dev > .045) | (rise > (.035 if kind in ('long', 'bob', 'ponytail') else hs['L'] * .6 + .012))
    cn = np.where(bad, 2, cn)
    # ---- colour ----
    hc = np.array(T['hairc']) * hs['base']
    tone = np.exp(rng.normal(size=G) * hs.get('tone', .15))[gi] * np.exp(rng.normal(size=S) * hs.get('tone', .15) * 1.1)
    tone = tone[:, None, None]
    grad = (.55 + .45 * np.clip(ss / .45, 0, 1) ** .8)
    col = hc * tone * grad
    if hs['grey'] > 0:
        gr = (rng.random(S) < hs['grey'])[:, None, None]
        col = np.where(gr, np.array((.20, .19, .18)) * tone * grad * (1.0 if kind != 'stubble' else .8), col)
    if kind == 'bob':                                                   # grey with some darker, yellowed strands
        dk = (rng.random(S) < .22)[:, None, None]
        col = np.where(dk, np.array((.090, .076, .060)) * tone * grad, col * np.array((1.0, .95, .84)) * (1 + .35 * (rng.random((S, 1, 1)) - .5)))
    mt = (rng.random(G) < hs['matted'])[gi][:, None, None]              # clumps stuck together with blood and grime
    bl = np.array((.080, .006, .004)) * (.5 + rng.random((S, 1, 1)) * 1.1) * (.35 + .65 * np.clip(ss / .4, 0, 1))
    col = np.where(mt & (rng.random((S, 1, 1)) < .85), col * .30 + bl * .85, col)
    return dict(pts=cp, nal=cn, col=np.clip(col, 0, 1), S=S, K=K)


_HAIR = {}


def hair_mat_make():
    m = bpy.data.materials.new('hair'); m.use_nodes = True
    nt = m.node_tree; b = nt.nodes['Principled BSDF']
    a = nt.nodes.new('ShaderNodeAttribute'); a.attribute_name = 'c'
    nt.links.new(a.outputs['Color'], b.inputs['Base Color'])
    b.inputs['Roughness'].default_value = .50
    for k, v in (('Specular IOR Level', .30), ('Sheen Weight', .08), ('Sheen Roughness', .6)):
        if k in b.inputs: b.inputs[k].default_value = v
    return m


def strand_object(name, M, H, sway=None):
    pts = H['pts']; S, K = H['S'], H['K']; nal = H['nal']
    Mn = np.array(M)
    P = (pts.reshape(-1, 3) @ Mn[:3, :3].T + Mn[:3, 3]).reshape(S, K, 3)
    t = np.zeros_like(P)
    t[:, 1:-1] = P[:, 2:] - P[:, :-2]; t[:, 0] = P[:, 1] - P[:, 0]; t[:, -1] = P[:, -1] - P[:, -2]
    for k in range(K):
        bad = np.linalg.norm(t[:, k], axis=1) < 1e-7
        t[bad, k] = t[bad, k - 1] if k else np.array((0, 0, -1.0))
    t = _unit(t)
    ref = np.where((np.abs(t[..., 2]) < .9)[..., None], np.array((0, 0, 1.0)), np.array((1.0, 0, 0)))
    b1 = _unit(np.cross(t, ref)); b2 = np.cross(t, b1)
    kk = np.arange(K)[None, :]
    rel = np.clip(kk / np.maximum(nal[:, None] - 1, 1), 0, 1)
    r = HS['rad'] * (1 - HS.get('taper', .72) * rel ** 1.3)
    ang = np.array((0, 2 * pi / 3, 4 * pi / 3))[None, None, :] + np.random.default_rng(3).uniform(0, 2 * pi, (S, 1, 1))
    V3 = P[:, :, None, :] + r[:, :, None, None] * (np.cos(ang)[..., None] * b1[:, :, None, :] + np.sin(ang)[..., None] * b2[:, :, None, :])
    verts = V3.reshape(-1, 3)
    base = ((np.arange(S)[:, None, None] * K + np.arange(K - 1)[None, :, None]) * 3 + np.arange(3)[None, None, :])
    j2 = (np.arange(3)[None, None, :] + 1) % 3
    base2 = base - np.arange(3)[None, None, :] + j2
    quads = np.stack([base, base2, base2 + 3, base + 3], -1)
    use = (np.arange(K - 1)[None, :] < (nal[:, None] - 1))
    quads = quads[np.broadcast_to(use[:, :, None], quads.shape[:3])].reshape(-1, 4)
    me = bpy.data.meshes.new(name)
    me.vertices.add(len(verts)); me.vertices.foreach_set('co', verts.astype(np.float32).ravel())
    nf = len(quads)
    me.loops.add(nf * 4); me.polygons.add(nf)
    me.loops.foreach_set('vertex_index', quads.astype(np.int32).ravel())
    me.polygons.foreach_set('loop_start', (np.arange(nf) * 4).astype(np.int32))
    me.polygons.foreach_set('loop_total', np.full(nf, 4, np.int32))
    me.polygons.foreach_set('use_smooth', np.ones(nf, bool))
    me.update(calc_edges=True)
    cv = np.repeat(H['col'].reshape(-1, 3), 3, axis=0)
    ca = me.color_attributes.new('c', 'FLOAT_COLOR', 'POINT')
    ca.data.foreach_set('color', np.c_[cv, np.ones(len(cv))].ravel().astype(np.float32))
    me.materials.append(hair_mat)
    ob = bpy.data.objects.new(name, me); bpy.context.scene.collection.objects.link(ob)
    return ob


def build_hair(M, S=None):
    if 'h' not in _HAIR: _HAIR['h'] = make_hair()
    parts = []
    if HAIR != 'stubble':                                   # thin dark scalp under the strands, so no skin shows through gaps
        def keep(d):
            z = d.z * HC; y = d.y * HB
            line = float(_hline(y)) + .010 + .005 * sin(40 * d.x + 23 * d.y)
            if HAIR == 'ponytail': line += .02 * (y < -.04)
            return z > line
        def hfn(d):
            p = head_shape(d, 1.012)
            return p
        sc = finish('scalp', sphere_mesh(M, hfn, 5, keep))
        paint(sc, lambda q, n1, n2, n3: np.array(T['hairc']) * .8 * (.5 + .8 * n1)[:, None], M)
        sc.data.materials.clear(); sc.data.materials.append(hair_mat)
        parts.append(sc)
    parts.append(strand_object('strands', M, _HAIR['h']))
    if HAIR == 'ponytail':                                  # hair tie
        bm = bmesh.new()
        bmesh.ops.create_icosphere(bm, subdivisions=2, radius=.016, matrix=M @ tr(V(*(TIE + np.array((0, .006, -.006))))))
        for v in bm.verts: v.co.z = (v.co - (M @ V(*TIE))).z * .55 + (M @ V(*TIE)).z
        o = finish('tie', bm); o.data.materials.append(tie_mat); parts.append(o)
    return parts


def build_head(M, S=None):
    ob = finish('head', sphere_mesh(M, head_shape, 6))
    paint(ob, headcol, M)
    parts = build_hair(M, S)
    eyes = []
    for s in (-1, 1):
        if s == EYE_OUT: continue                          # 0.58: one eye torn out (looks 1, 4, 6), only the dark socket is left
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
        h = HIPK                                  # 0.98: hourglass: wide hips, narrow waist, small shoulders
        return [(P, .00, .158 * h, .102 * h, 0), (sp, .06, .122, .088, 0), (sp, .14, .092, .074, 0), (sp, .23, .110, .086, -.004),
                (ch, .06, .134, .112, -.014), (ch, .14, .148, .094, .0), (ch, .205, .146, .074, .006), (ch, .25, .060, .050, .006)]
    j = .008 if SUIT else 0
    return [(P, .00, .148 * W + j, .102 + j, 0), (sp, .12, .135 * W + j, .095 + j, 0), (sp, .23, .150 * W + j, .106 + j, 0),
            (ch, .08, .180 * W + j, .120 + j, -.004), (ch, .165, .205 * W + j, .108 + j, .002),
            (ch, .225, .185 * W + j, .082, .008), (ch, .265, .072, .060, .006)]


# ---------- 0.57: realistic clothes, tears and rot ----------
# Cloth is now a real shell with real holes (faces cut out, edge thickness from a Solidify), the flesh under the holes is a separate
# skin body (torso, arms, legs) with rot, veins, sores and deep wounds (displaced inwards, ribs showing), the collar is a band with two
# folded flaps that lie on the shoulders, and blood is ONE soft field shared by the shirt, the collar and the skin below it, so it
# soaks into the weave and carries on over a torn edge instead of being a flat patch painted on one surface.
def sstep(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def adist(a, b):
    return np.abs((a - b + pi) % (2 * pi) - pi)


SS = None; CURCO = None; ARMF = []; LEGF = []; SEND = []


def limb_coords(co, a, b, c):
    """Arc length s from a, distance r from the axis and angle round the axis (0 = forward) of the points co, for the limb a-b-c."""
    P = [np.array(a, float), np.array(b, float), np.array(c, float)]
    bs = br = ba = None
    s0 = 0.0
    for p0, p1 in zip(P, P[1:]):
        d = p1 - p0; L = np.linalg.norm(d); d = d / L
        v = co - p0
        t = np.clip(v @ d, 0, L)
        rv = v - np.outer(t, d)
        r = np.linalg.norm(rv, axis=1)
        fw = np.array((0., -1., 0.)); fw = fw - d * (fw @ d); fw /= np.linalg.norm(fw)
        sd = np.cross(d, fw)
        ang = np.arctan2(rv @ sd, rv @ fw)
        s = s0 + t
        if bs is None: bs, br, ba = s, r, ang
        else:
            m = r < br
            bs, br, ba = np.where(m, s, bs), np.where(m, r, br), np.where(m, ang, ba)
        s0 += L
    return bs, br, ba


def set_fields(co, limbs=False):
    global CURCO, ARMF, LEGF
    CURCO = co
    if limbs and SS is not None:
        ARMF = [limb_coords(co, a[1], a[2], a[3]) for a in SS['arms']]
        LEGF = [limb_coords(co, l[1], l[2], l[3]) for l in SS['legs']]


def noises(q):
    return fbm(q, 8, ZT * 7), fbm(q, 4, 11 + ZT), fbm(q, 34, 23)


# Damage per look. rips: claw slashes ('s', cx, cz, angle, half length, half width) and bites ('c', cx, cz, radius, 1) in the chest frame (front of the shirt);
# wounds: flesh wounds with a hole in the cloth over them: 't' (cx, cz, rx, rz) on the chest front, 'a' (arm, s, angle, rs, ra) on an arm (arm 0 is the +x side),
# 'l' (leg, s, angle, rs, ra) on a leg; a trailing 'rib' shows the ribs. s is the arc length from the shoulder or the hip in metres, angle 0 = the front of the limb.
DMG = [
    dict(rips=[('s', -.03, .06, -1.0, .15, .024), ('s', .05, .03, -1.05, .12, .019), ('s', -.11, .01, -.95, .10, .015), ('c', .165, .205, .050, 1)],
         wounds=[('t', -.01, .045, .075, .095, 'rib'), ('a', 1, .50, .3, .09, 1.3), ('a', 0, .22, 2.0, .07, 1.0), ('l', 0, .30, -.2, .10, .9)]),
    dict(rips=[('c', -.15, -.04, .060, 1), ('s', .09, -.05, -1.1, .10, .016)],
         wounds=[('t', -.13, -.03, .055, .085, 'rib'), ('a', 0, .45, .8, .07, 1.1), ('l', 1, .62, .3, .08, .9)]),
    dict(rips=[('c', .15, .19, .070, 1), ('s', .02, -.06, -.9, .12, .020), ('s', -.05, -.10, -1.1, .10, .015)],
         wounds=[('t', .02, -.05, .06, .085, 'rib'), ('a', 0, .15, 2.4, .08, 1.2), ('a', 1, .50, .0, .08, 1.0)]),
    dict(rips=[('s', .00, -.05, -1.1, .13, .020), ('s', .07, -.08, -1.0, .10, .016), ('c', -.12, .05, .045, 1)],
         wounds=[('t', .02, -.06, .065, .085, 'rib'), ('a', 1, .55, 1.0, .08, 1.2), ('l', 1, .30, .0, .08, .9)]),
    dict(rips=[('s', .0, .0, -.9, .15, .030), ('c', .09, -.02, .07, 1), ('c', -.14, .12, .05, 1)],
         wounds=[('t', .07, -.02, .09, .12, 'rib'), ('a', 0, .35, .0, .10, 1.3), ('l', 1, .32, .0, .09, .8), ('l', 0, .50, .0, .05, .8)]),
    dict(rips=[('s', -.02, .08, -.8, .10, .020), ('c', .12, .14, .05, 1)],
         wounds=[('t', -.02, .06, .06, .08, 'rib'), ('a', 1, .45, .5, .08, 1.1), ('l', 0, .35, .2, .12, .9), ('l', 1, .65, -.2, .07, .8)]),
    dict(rips=[('s', -.06, .0, -1.2, .12, .018), ('c', -.16, -.03, .06, 1)],
         wounds=[('t', -.06, .0, .06, .09, 'rib'), ('a', 0, .40, .5, .07, 1.1), ('l', 0, .46, .0, .05, .8)]),
    dict(rips=[('c', .10, .02, .07, 1), ('s', -.06, .02, -.8, .10, .018)],
         wounds=[('t', .10, .02, .06, .08, 'rib'), ('a', 1, .30, 1.0, .08, 1.0), ('l', 0, .60, .0, .06, .8)]),
][ZT]


if WOMAN:
    DMG['wounds'] = [(w[0], w[1], w[2], w[3] * .72, w[4] * .72) + w[5:] if w[0] == 't' else w for w in DMG['wounds']]


def dmg_g(sp, q, co, n2, n3):
    """Shape of one wound: about 1 in the middle, 0 at the edge, negative outside (ragged edge from the noise)."""
    if sp[0] == 't':
        cx, cz, rx, rz = [v * (1.3 if k_ < 3 else 1.0) for k_, v in enumerate(sp[1:5], 1)]
        g = 1 - np.sqrt(((q[:, 0] - cx) / rx) ** 2 + ((q[:, 2] - cz) / rz) ** 2)
        g = np.where(q[:, 1] < -.03, g, -1)
    else:
        i, s0, a0, rs, ra = sp[1:6]
        if sp[0] == 'l': rs, ra = rs * 1.25, ra * .8                      # 0.58: a long tear down the leg, not a round patch
        s, r, ang = (ARMF if sp[0] == 'a' else LEGF)[i]
        g = 1 - np.sqrt(((s - s0) / rs) ** 2 + (adist(ang, a0) / ra) ** 2)
        g = np.where(r < (.10 if sp[0] == 'a' else .12), g, -1)
    return g + (.95 if sp[0] == 'l' else .55) * (n2 - .5) + (.60 if sp[0] == 'l' else .32) * (n3 - .5)


def wound_field(q, co, n2, n3, halo=False):
    W = np.zeros(len(q)); RIB = np.zeros(len(q)); H = np.zeros(len(q))
    for sp in DMG['wounds']:
        g = dmg_g(sp, q, co, n2, n3)
        w = sstep(.02, .50, g)
        W = np.maximum(W, w); H = np.maximum(H, sstep(-.36, .05, g))
        if isinstance(sp[-1], str): RIB = np.maximum(RIB, w)
    return (W, RIB, H) if halo else (W, RIB)


# ---- blood: one soft field for cloth and skin ----
FRESH = np.array((.095, .005, .004)); DRY = np.array((.050, .016, .009))


def stain(c, a, n1, n2, n3, keep=.10):
    """Soak colour c with blood by amount a (0..1): dark red-brown, the weave and creases of the cloth still show through a little."""
    a = np.clip(a, 0, 1)[:, None]
    dry = sstep(.42, .66, n2)[:, None]
    dark = (FRESH * (1 - dry) + DRY * dry) * (.55 + .9 * n3)[:, None]
    return c * (1 - a) + (dark + c * keep) * a


def blood_amt(q, n1, n2, n3, f=None):
    x, y, z = q.T
    front = sstep(-.02, -.06, y)
    wid = np.clip(.020 + (z + .20) * .30, .020, .125) * (.5 if SUIT else 1.0) * (1 + 1.1 * (n2 - .5)) + .03 * (n1 - .5)
    xo = .015 if ZT else -.015
    top = sstep(-.30, -.05, z + .30 * (n1 - .5))
    a = sstep(-.004, .012, wid - np.abs(x - xo)) * front * top * (.55 + .45 * sstep(-.05, .20, z))
    runs = sstep(.72, .90, np.sin(x * 140 + 9 * n2)) * front * (np.abs(x) < .12) * sstep(-.34, -.12, z + .4 * (n1 - .45)) * .9
    spat = np.maximum(sstep(.56, .64, n1) * sstep(.46, .56, n3), sstep(.34, .26, n2) * sstep(.52, .60, n1)) * .9
    a = np.maximum(np.maximum(a, runs), spat)
    if SUIT: a *= .6
    if f is not None:                                                          # blood wicks into the cloth along a torn edge
        a = np.maximum(a, .85 * sstep(-1.2, .2, f) * sstep(.28, .52, n1))
    return a


# ---- rotting skin and wounds ----
def flesh(q, n1, n2, n3, bleed=True):
    co = CURCO
    x, y, z = q.T
    W, RIB, H = wound_field(q, co, n2, n3, True)
    c = np.array(T['skin']) * (.62 + .75 * n1)[:, None]
    liv = (.70 * sstep(.52, .66, n2))[:, None]                                  # lividity: purple-grey blotches
    c = c * (1 - liv) + liv * np.array((.17, .13, .16)) * (.6 + .9 * n1)[:, None]
    gr = (.80 * sstep(.56, .70, .5 * n1 + .5 * n3))[:, None]                    # green-grey rot
    c = c * (1 - gr) + gr * np.array((.15, .20, .09)) * (.6 + .9 * n3)[:, None]
    blk = (.8 * sstep(.74, .82, .4 * n1 + .6 * n3 + .1) * sstep(.55, .70, n2))[:, None]    # dried black patches
    c = c * (1 - blk) + blk * np.array((.045, .030, .022))
    vein = np.maximum(sstep(.026, .004, np.abs(n2 - .5)), .6 * sstep(.018, .003, np.abs(n1 - .55))) * sstep(.30, .46, n3)
    c = c * (1 - .75 * vein[:, None]) + .75 * vein[:, None] * np.array((.06, .07, .12))
    sore = sstep(.70, .74, n3) * sstep(.46, .52, n1)
    ring = sstep(.64, .68, n3) * (1 - sstep(.70, .72, n3)) * sstep(.46, .52, n1)
    c = c * (1 - .6 * ring[:, None]) + .6 * ring[:, None] * np.array((.30, .24, .08))
    c = c * (1 - .85 * sore[:, None]) + .85 * sore[:, None] * np.array((.11, .010, .008)) * (.6 + n1)[:, None]
    if bleed:
        c = stain(c, blood_amt(q, n1, n2, n3) * .9, n1, n2, n3, .25)
        for dz in (.07, .14, .21):                                              # runs below the chest wounds
            for sp in DMG['wounds']:
                if sp[0] != 't': continue
                qq = q + np.array((0, 0, dz))
                w = sstep(.05, .40, dmg_g(sp, qq, co, n2, n3))
                c = stain(c, w * sstep(.72, .92, np.sin(x * 140 + 8 * n2)) * (z < sp[2]) * .8, n1, n2, n3, .25)
    hh = (.65 * H * (1 - sstep(.05, .25, W)))[:, None]                          # bruised, inflamed skin round a wound
    c = c * (1 - hh) + hh * np.array((.20, .045, .05)) * (.6 + .8 * n1)[:, None]
    rim = (sstep(.0, .22, W) * (1 - sstep(.22, .38, W)))[:, None]               # swollen dark ring round a wound
    c = c * (1 - .55 * rim) + .55 * rim * np.array((.10, .010, .008)) * (.6 + n1)[:, None]
    raw = sstep(.22, .40, W)[:, None]                                           # raw muscle, fibres running up and down
    fib = .5 + .5 * np.sin(z * 240 + 7 * n2)
    c = c * (1 - raw) + raw * np.array((.24, .018, .014)) * (.45 + 1.1 * fib + .4 * (n1 - .5))[:, None]
    core = (.85 * sstep(.62, .85, W))[:, None]
    c = c * (1 - core) + core * np.array((.035, .003, .003))
    bone = (sstep(.69, .75, .5 * n1 + .5 * n3 + .10 * W) * sstep(.60, .85, W))[:, None]
    c = c * (1 - bone) + bone * np.array((.42, .36, .25)) * (.7 + .5 * n3)[:, None]
    rb = sstep(.35, .62, np.sin((z + 1.4 * x * x) * 2 * pi / .034 + 1.2 * (n2 - .5))) * sstep(.30, .45, RIB) * sstep(.26, .40, n1 + .1 * (n3 - .5))      # ribs: curved bone arcs over dark gaps, some hidden by torn flesh
    c = c * (1 - .75 * (sstep(.30, .45, RIB) * (1 - rb))[:, None]) + .75 * (sstep(.30, .45, RIB) * (1 - rb))[:, None] * np.array((.075, .006, .005)) * (.6 + n1)[:, None]
    c = c * (1 - rb[:, None]) + rb[:, None] * np.array((.42, .35, .24)) * (.65 + .5 * n3)[:, None]
    return c


def wound_dig(ob, M):
    """Push the skin in where there is a wound (inwards along the normal), ribs stand out of the cavity."""
    me = ob.data
    co = np.array([v.co for v in me.vertices])
    q = (np.c_[co, np.ones(len(co))] @ np.array(M.inverted()).T)[:, :3]
    set_fields(co, True)
    n1, n2, n3 = noises(q)
    W, RIB = wound_field(q, co, n2, n3)
    if W.max() <= 0: return
    nm = np.empty(len(co) * 3, np.float32); me.vertices.foreach_get('normal', nm); nm = nm.reshape(-1, 3)
    rb = sstep(.35, .62, np.sin((q[:, 2] + 1.4 * q[:, 0] ** 2) * 2 * pi / .034 + 1.2 * (n2 - .5))) * sstep(.30, .45, RIB) * sstep(.26, .40, n1 + .1 * (n3 - .5))
    dep = (.003 + .011 * sstep(.15, .70, W)) * sstep(.05, .30, W) - .006 * rb
    me.vertices.foreach_set('co', (co - nm * dep[:, None]).ravel().astype(np.float32)); me.update()


# ---- holes in cloth ----
def cut(ob, holefn, M, thick=.0035):
    """Delete the faces where holefn > 0 (cm inside the hole), then give the torn edge a thickness.
    The faces the edge runs through are split first (about 2.5 mm), so the torn edge is not a staircase of voxels."""
    def field(me):
        co = np.array([v.co for v in me.vertices])
        q = (np.c_[co, np.ones(len(co))] @ np.array(M.inverted()).T)[:, :3]
        set_fields(co, True)
        n1, n2, n3 = noises(q)
        return holefn(q, n1, n2, n3, co)
    me = ob.data
    f = field(me)
    bm = bmesh.new(); bm.from_mesh(me); bm.edges.ensure_lookup_table()
    ed = [e for e in bm.edges if (f[e.verts[0].index] > 0) != (f[e.verts[1].index] > 0)]
    if ed:
        bmesh.ops.subdivide_edges(bm, edges=ed, cuts=2, use_grid_fill=True)
        bm.to_mesh(me); bm.free()
        f = field(me)
        bm = bmesh.new(); bm.from_mesh(me)
    bm.verts.ensure_lookup_table(); bm.faces.ensure_lookup_table()
    dead = [fc for fc in bm.faces if sum(f[v.index] > 0 for v in fc.verts) * 2 >= len(fc.verts)]
    bmesh.ops.delete(bm, geom=dead, context='FACES_ONLY')
    bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context='VERTS')
    bm.to_mesh(me); bm.free()
    solid(ob, thick, -1)


def solid(ob, thick, off):
    md = ob.modifiers.new('sol', 'SOLIDIFY'); md.thickness = thick; md.offset = off; md.use_rim = True
    me2 = bpy.data.meshes.new_from_object(ob.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    ob.modifiers.clear(); ob.data = me2


def neck_f(q):
    """The opening of the shirt at the neck (cm inside)."""
    x, y, z = q.T
    ax = np.abs(x); fr = y < -.02
    if KIND in ('shirt', 'blouse'):
        z0 = .075 if WOMAN else .085
        f = (np.clip((z - z0) * .50, 0, .07) - ax) * 100
    elif KIND == 'jacket':
        f = np.where(z > .16, (np.clip((z - .14) * .6, 0, .06) - ax) * 100, -1)
    elif KIND == 'cardigan':
        f = np.where(z > .17, (np.clip((z - .15) * .5, 0, .05) - ax) * 100, -1)
    elif KIND == 'dress':
        f = np.where(z > .105, (np.clip((z - .105) * 1.5 + .035, 0, .13) - ax) * 100, -1)
    elif KIND == 'tank':
        strap = np.minimum(ax - .125, z - .02) * 100
        scoop = np.where(fr, np.minimum(.105 - ax, z - .09) * 100, -1)
        back = np.where(y > .0, np.minimum(.095 - ax, z - .13) * 100, -1)
        return np.maximum(np.maximum(strap, scoop), back)
    else:
        return np.full(len(q), -1.0)
    return np.where(fr, f, -1)


def top_hole(q, n1, n2, n3, co):
    x, y, z = q.T
    f = neck_f(q)
    cl = z > -.235
    if KIND == 'tank': f = np.where(cl, np.maximum(f, (-.12 + .10 * (n1 - .5) - z) * 100), -1)   # ragged hem
    for sp in DMG['rips']:
        if sp[0] == 's':
            cx, cz, ang, L, Wd = sp[1:6]
            ca, sa = cos(ang), sin(ang)
            u = (x - cx) * ca + (z - cz) * sa
            v = -(x - cx) * sa + (z - cz) * ca + .016 * (n3 - .5) + .018 * (n2 - .5)
            fi = (Wd * np.clip(1 - (u / L) ** 2, 0, 1) ** .7 - np.abs(v)) * 100
        else:
            cx, cz, R = sp[1:4]
            fi = R * (1 - np.hypot(x - cx, z - cz) / R + .55 * (n2 - .5) + .35 * (n3 - .5)) * 100
        f = np.maximum(f, np.where(cl & (y < -.03), fi, -1))
    for sp in DMG['wounds']:
        if sp[0] == 'l': continue
        R = (sp[3] + sp[4]) / 2 if sp[0] == 't' else sp[4]
        f = np.maximum(f, np.where(cl | (sp[0] == 'a'), (dmg_g(sp, q, co, n2, n3) + .20) * R * 100, -1))
    for k, (s, r, ang) in enumerate(ARMF):
        if SEND[k] is not None:                                                  # ragged cuffs
            jag = .022 * np.abs(np.sin(ang * 3.5 + 6 * n2)) + .020 * (n3 - .3)
            f = np.maximum(f, np.where(r < .10, (s - (SEND[k] - .012 - jag)) * 100, -1))
    return f


def pants_hole(q, n1, n2, n3, co):
    f = np.full(len(q), -1.0)
    for sp in DMG['wounds']:
        if sp[0] == 'l': f = np.maximum(f, (dmg_g(sp, q, co, n2, n3) + .30) * sp[4] * 100)
    if KIND != 'dress':
        for k, (s, r, ang) in enumerate(LEGF):
            jag = .022 * np.abs(np.sin(ang * 3 + 7 * n2)) + .020 * (n3 - .3)
            f = np.maximum(f, np.where(r < .12, (s - (LEGEND[k] - .015 - jag)) * 100, -1))
    return f


def skirt_hole(q, n1, n2, n3, co):
    hem = T['skirt'][0]
    ang = np.arctan2(q[:, 1], q[:, 0])
    top = hem + .015 + .045 * np.abs(np.sin(ang * 9 + 3 * n2)) + .03 * (n3 - .3)
    f = (top - q[:, 2]) * 100
    u = (q[:, 2] - hem) / .24
    for a0 in (-1.1, 2.0):                                                      # long rips up the skirt
        wa = .13 * np.clip(1 - u, 0, 1) ** .8
        f = np.maximum(f, np.where((u > 0) & (u < 1), (wa - adist(ang, a0 + .1 * (n2 - .5))) * 20, -1))
    return f


# ---- cloth colours ----
def rimshade(c, f, n3, base):
    rimv = (sstep(-1.1, 0, f) * (f <= 0))
    fray = sstep(.38, .62, n3)
    return c * (1 - .12 * rimv)[:, None] + (.30 * rimv * fray)[:, None] * (np.array(base) * 1.5 + .02)[None]


def grime(c, n1, n2, n3):
    c = c * (1 - .50 * sstep(.52, .72, .6 * n3 + .4 * n2))[:, None]                      # dirt
    damp = (.55 * sstep(.58, .70, n1))[:, None]                                          # old brown stains
    c = c * (1 - damp) + damp * c * np.array((.78, .62, .42))
    wet = (.35 * sstep(.62, .72, n2) * sstep(.45, .55, n3))[:, None]                     # damp dark patches
    c = c * (1 - wet) + wet * c * .45
    mould = (sstep(.74, .79, n3) * sstep(.48, .58, n1) * .6)[:, None]
    return c * (1 - mould) + mould * np.array((.040, .055, .035))


def shirtcol(q, n1, n2, n3):
    """Torso and sleeves colours in chest coordinates."""
    x, y, z = q.T
    front = y < -.02
    f = top_hole(q, n1, n2, n3, CURCO)
    c = np.array(T['shirt']) * (.66 + .7 * n1)[:, None]
    c *= (1 - .28 * np.clip(np.sin(z * 90 + 7 * n2 + x * 18), 0, 1) ** 3)[:, None]        # creases
    c *= np.where(n3 > .66, .6, 1.0)[:, None]
    # 0.58: cloth reads as cloth: drag folds running from the shoulder and armpit, a darker tuck round the waist, creased elbows
    fo = np.sin(z * 55 + x * 70 + 5 * n2)
    c *= (1 + .16 * np.clip(fo, -1, 1) * sstep(.20, .60, n1))[:, None]
    c *= (1 - .30 * np.clip(np.sin(z * 120 - x * 45 + 8 * n1) - .55, 0, 1))[:, None]
    c *= (1 - .35 * sstep(-.20, -.27, z))[:, None]
    if KIND == 'shirt' and ZT == 0:                                                      # faded flannel check
        pl = np.maximum(sstep(.78, .92, np.abs(np.sin(x * 62 + 3 * n2))), sstep(.78, .92, np.abs(np.sin(z * 62 + 3 * n1))))
        c = c * (1 - .50 * pl)[:, None] + (.5 * pl * .5)[:, None] * np.array((.15, .03, .03))
    tie = vee = None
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
        c[front & (np.abs(x) < .005)] *= .35                                       # button line
        for bz in (.04, -.035, -.11, -.185):
            c[front & ((x - .010) ** 2 + (z - bz) ** 2 < .0065 ** 2)] = (.05, .04, .03)
    elif KIND == 'hoodie':
        pocket = front & (z < -.06) & (z > -.20) & (np.abs(x) < .105)
        c[pocket] *= .70
        c[front & (np.abs(z + .06) < .004) & (np.abs(x) < .105)] *= .35                    # pocket seam
        for sx in (-.024, .024):                                                           # drawstrings
            c[front & (np.abs(x - sx - .004 * np.sin(z * 25)) < .0045) & (z > -.04) & (z < .17)] = (.30, .30, .28)
    elif KIND == 'dress':
        c[np.abs(z + .115) < .008] *= .45                                                  # waist seam
        c[np.sin(x * 95 + n1 * 6) * np.sin(z * 95 + n2 * 6) > .82] *= 1.9                  # faded print
    elif KIND == 'jacket':
        tee = front & (np.abs(x) < .045 + .006 * np.sin(z * 22))
        c[tee] = np.array((.28, .28, .30)) * (.6 + .8 * n1[tee])[:, None]
        c[front & (np.abs(np.abs(x) - .049) < .004)] *= .30                                # zip edges
        c[front & (z < -.02) & (z > -.07) & (np.abs(np.abs(x) - .115) < .045)] *= .55     # pocket flaps
    elif KIND == 'cardigan':
        blouse = front & (np.abs(x) < .052 + .005 * np.sin(z * 18))
        c[blouse] = np.array((.40, .38, .34)) * (.6 + .8 * n1[blouse])[:, None]
        for bz in (.07, .00, -.07, -.14):
            c[front & ((x - .058) ** 2 + (z - bz) ** 2 < .0075 ** 2)] = (.10, .08, .07)
        c *= (1 - .20 * np.clip(np.sin(z * 150) * np.sin(x * 150), 0, 1))[:, None]         # knit
    c = grime(c, n1, n2, n3)
    c = rimshade(c, f, n3, T['shirt'])
    a_ = blood_amt(q, n1, n2, n3, f)
    for k_, (s_, r_, ang_) in enumerate(ARMF):                                     # sleeves soaked towards the hands
        if SEND[k_] is not None: a_ = np.maximum(a_, sstep(SEND[k_] - .22, SEND[k_] - .04, s_) * (r_ < .10) * sstep(.36, .50, .6 * n1 + .4 * n2) * .95)
    c = stain(c, a_, n1, n2, n3)
    if not SUIT:
        belt = z < -.245 + .025 * (n2 - .5) + .010 * np.sin(x * 70)                         # ragged hem
        c[belt & (z < -.26)] = np.array(T['pants']) * 1.2
    return c


def bust(bm, ch, grow=0.0):
    for s in (-1, 1):
        capsule(bm, ch @ V(s * .058, -.068, .072), ch @ V(s * .066, -.076, .052), .040 + grow, .054 + grow)


def collar_rows(ch, S, n=56):
    rings = torso_rings(S)
    return [r for r in rings if r[0] is ch][-2:]


def build_collar(S, ch):
    """A band round the neck and (for shirts, jackets, cardigans) two folded flaps that lie on the shoulders. Returns objects."""
    obs = []
    (z1, a1, b1, y1), (z2, a2, b2, y2) = [r[1:] for r in collar_rows(ch, S)]
    zt = z2
    n = 56
    bm = bmesh.new()
    prof = [(zt - .030, .074, .064, -.004), (zt - .016, .067, .059, -.005), (zt + .004, .0605, .0545, -.007), (zt + .027, .0545, .0505, -.010)]
    rows = []
    for k in range(len(prof) - 1):
        for i in range(4):
            t = i / 4
            rows.append(tuple(prof[k][m] + (prof[k + 1][m] - prof[k][m]) * t for m in range(4)))
    rows.append(prof[-1])
    vs = [[bm.verts.new(ch @ V(a * cos(2 * pi * j / n), y + b * sin(2 * pi * j / n), z)) for j in range(n)] for z, a, b, y in rows]
    for r0, r1 in zip(vs, vs[1:]):
        for j in range(n): bm.faces.new((r0[j], r0[(j + 1) % n], r1[(j + 1) % n], r1[j]))
    band = finish('collar_band', bm); solid(band, .003, 0)
    obs.append(band)
    flaps = None
    if KIND in ('shirt', 'suit', 'blouse', 'jacket', 'cardigan'):
        bm = bmesh.new()
        zf = zt + .024
        def surf(th, z, s):                                           # a point of the shirt surface under the collar, at angle th (0 = front) and height z
            t = (z - z1) / (z2 - z1)
            a, b, yy = a1 + (a2 - a1) * t, b1 + (b2 - b1) * t, y1 + (y2 - y1) * t
            return V(s * a * sin(th), yy - b * cos(th), z)
        for s in (-1, 1):
            nu, nv = 40, 9
            th0, th1 = .30, 3.10
            g = []
            for i in range(nu + 1):
                th = th0 + (th1 - th0) * i / nu
                F = V(s * .0575 * sin(th), -.010 - .0535 * cos(th), zf)
                ze = z2 - (z2 - z1) * (.92 - .38 * sstep(0, pi, th))
                E = surf(th, ze, s)
                E = V(E.x * 1.045, (E.y - y2) * 1.05 + y2, E.z) + V(0, 0, .002)
                row = []
                for j in range(nv + 1):
                    t = j / nv
                    P = F.lerp(E, t)
                    P = V(P.x * (1 + .06 * sin(pi * t) * .6), P.y, P.z + .0035 * sin(pi * min(1.0, t * 3) / 2) - .0015 * np.sin(th * 7 + t * 4))
                    row.append(bm.verts.new(ch @ P))
                g.append(row)
            for i in range(nu):
                for j in range(nv):
                    bm.faces.new((g[i][j], g[i + 1][j], g[i + 1][j + 1], g[i][j + 1]))
        flaps = finish('collar_flaps', bm); solid(flaps, .0035, 0)
        obs.append(flaps)
    base = np.array((.45, .43, .36) if SUIT else T['shirt']) * (.85 if SUIT else .78)
    def ccol(q, n1, n2, n3):
        c = base * (.8 + .5 * n1)[:, None]
        c = grime(c, n1, n2, n3)
        return stain(c, blood_amt(q, n1, n2, n3), n1, n2, n3)
    for o in obs: paint(o, ccol, ch)
    return obs


def build_shreds(S, ch):
    """Torn strips of cloth hanging from the hem and from the torn sleeve ends (same shapes in every frame, they sway a little)."""
    bm = bmesh.new()
    ph = S['ph']
    rnd = np.random.RandomState(ZT * 13 + 5)
    def strip(p, L, w, dirv, k):
        sway = V(.020 * sin(ph + k * 1.7), .014 * cos(2 * ph + k), 0)
        side = V(-dirv.y, dirv.x, 0)
        rows = []
        for j in range(6):
            t = j / 5
            c = p + V(0, 0, -L * t) + dirv * (.010 * t) + sway * t * t
            ww = w * (1 - .80 * t ** 1.4)
            rows.append((bm.verts.new(c + side * ww), bm.verts.new(c - side * ww)))
        for a, b in zip(rows, rows[1:]): bm.faces.new((a[0], b[0], b[1], a[1]))
    if False and 'skirt' not in T and KIND != 'dress':       # 0.58: the waist strips looked like pale paper teeth stuck on the trousers
        a_h, b_h = .14 * W, .098
        for k, x in enumerate((-.125, -.085, -.04, .01, .06, .10, .135)):
            if rnd.rand() < .25: continue
            y = -b_h * sqrt(max(1 - (x / a_h) ** 2, .01)) * 1.07
            n_ = (ch.to_3x3() @ V(x / a_h ** 2, y / b_h ** 2, 0)); n_.z = 0; n_.normalize()
            strip(ch @ V(x, y, -.246), .05 + .08 * rnd.rand(), .020 + .016 * rnd.rand(), n_, k)
        for k, (x, y) in enumerate(((-.138, .01), (.138, .01), (-.07, .09), (.06, .09))):      # sides and back
            if rnd.rand() < .35: continue
            n_ = (ch.to_3x3() @ V(x, y, 0)); n_.z = 0; n_.normalize()
            strip(ch @ V(x, y, -.246), .06 + .08 * rnd.rand(), .014 + .012 * rnd.rand(), n_, k + 9)
    for k, (s_, sh, el, wr) in enumerate(S['arms']):
        if SEND[k] is None: continue
        Lu = (el - sh).length
        ax = (el - sh).normalized() if SEND[k] <= Lu else (wr - el).normalized()
        p0 = sh + (el - sh).normalized() * SEND[k] if SEND[k] <= Lu else el + (wr - el).normalized() * (SEND[k] - Lu)
        rr = .055 if SEND[k] <= Lu else .043
        hz = ax.cross(V(0, 0, 1)); hz = hz.normalized() if hz.length > .01 else V(1, 0, 0)
        for m, (ang, L) in enumerate(((0.0, .05 + .07 * rnd.rand()), (2.1, .04 + .07 * rnd.rand()), (4.2, .05 + .08 * rnd.rand()))):
            d_ = hz * cos(ang) + hz.cross(ax).normalized() * sin(ang); d_.z = 0
            d_ = d_.normalized() if d_.length > .05 else hz
            strip(p0 + d_ * rr - ax * .02, L, .012 + .010 * rnd.rand(), d_, 20 + 3 * k + m)
    if not bm.faces:
        bm.free(); return []
    ob = finish('shreds', bm); solid(ob, .002, 0)
    def col(q, n1, n2, n3):
        c = np.array(T['shirt']) * (.38 + .5 * n1)[:, None]
        c = grime(c, n1, n2, n3)
        return stain(c, np.maximum(sstep(.36, .52, n2) * .9, sstep(-.3, .3, q[:, 2] - .0) * 0), n1, n2, n3)
    paint(ob, col, ch)
    return [ob]


def build_body(S):
    global SS, SEND, LEGEND
    SS = S
    ch = S['chest']
    obs = []
    SEND = []
    for s_, sh, el, wr in S['arms']:
        f_ = T['fore'][0 if s_ > 0 else 1]; sl = T['sleeve']
        Lu, Lf = (el - sh).length, (wr - el).length
        SEND.append(Lu + f_ * Lf if f_ > 0 else (sl * Lu if sl > 0 else None))
    LEGEND = [(hip - knee).length + .93 * (knee - foot).length for s, hip, knee, foot, turn, z in S['legs']]
    # cloth: torso and sleeves
    bm = bmesh.new()
    loft(bm, torso_rings(S))
    if WOMAN: bust(bm, ch)
    for s, sh, el, wr in S['arms']:                        # shoulders and sleeves
        capsule(bm, ch @ V(s * .09 * W, .006, .19), sh, .068 * W * SLIM, .066 * W * SLIM)
        sl = T['sleeve']
        if sl > 0: capsule(bm, sh, sh.lerp(el, sl), .063 * W * SLIM, (.063 * W + (.046 * W - .063 * W) * sl) * SLIM)
        f = T['fore'][0 if s > 0 else 1]
        if f > 0:
            if SUIT: capsule(bm, el, el.lerp(wr, f), .047, .038)
            elif f > .5: capsule(bm, el, el.lerp(wr, f), .045 * SLIM, .033 * SLIM)                 # long sleeve (the shirt man has one torn off)
            else: capsule(bm, el, el.lerp(wr, f), .045 * SLIM, .040 * SLIM)
    top = finish('top', bm, .0075, 4); set_fields(np.array([v.co for v in top.data.vertices]), True)
    cut(top, top_hole, ch); paint(top, shirtcol, ch, True); obs.append(top)
    if KIND in ('shirt', 'suit', 'blouse', 'jacket', 'cardigan', 'hoodie'):
        obs += build_collar(S, ch)
    obs += build_shreds(S, ch)
    # skin: the body under the cloth (shows through every tear), neck, arms and hands, legs
    bm = bmesh.new()
    rings = [(M_, z_, a_ - .010, b_ - .010, y_) for M_, z_, a_, b_, y_ in torso_rings(S)]
    loft(bm, rings)
    if WOMAN: bust(bm, ch, -.010)
    capsule(bm, ch @ V(0, .006, .17), S['head'] @ V(0, .012, -.055), .058 * SLIM, .047 * SLIM)
    for s, sh, el, wr in S['arms']:
        capsule(bm, ch @ V(s * .10 * W, .006, .19), sh, .056 * W * SLIM, .054 * W * SLIM)         # shoulder
        capsule(bm, sh, el, .053 * W * SLIM, .041 * SLIM)                                         # upper arm
        capsule(bm, el, wr, .040 * SLIM, .026 * SLIM)
        ax = (wr - el).normalized()
        side = ax.cross(V(0, 0, 1)); side = (side if side.x * s > 0 else -side).normalized()     # thumb-to-little-finger axis, outward
        down = ax.cross(side); down = down if down.z < 0 else -down
        if S.get('handax', {}).get(s) is not None:               # 1.32: a hand laid flat on the ground
            ax = S['handax'][s]; side = ax.cross(V(0, 0, 1)); side = (side if side.x * s > 0 else -side).normalized()
            down = ax.cross(side); down = down if down.z < 0 else -down
        if S.get('reach') == s: continue                       # the reaching hand is its own, finer mesh (build_hand)
        h = HANDS
        def hc(p, q, r0, r1): capsule(bm, wr + (p - wr) * h, wr + (q - wr) * h, r0 * h, r1 * h)
        palm = wr + ax * .070 + down * .010
        for o in (-.018, 0, .018):
            hc(wr, palm + side * o, .024, .017)
        for f in range(4):
            o = (f - 1.5)
            a = palm + side * (o * .021)
            b = a + (ax * .85 + side * (o * .08) + down * .22).normalized() * .050
            c = b + (ax * .55 + side * (o * .05) + down * .65).normalized() * (.044 - .004 * abs(o))
            hc(a, b, .0122, .0105); hc(b, c, .0105, .0088)                                  # rounded tips, no claws
        a = wr + ax * .02 - side * .022
        b = a + (ax * .75 - side * .50 + down * .25).normalized() * .042
        hc(a, b, .016, .013); hc(b, b + (ax * .8 + down * .45).normalized() * .030, .013, .010)
    for s, hip, knee, foot, turn, z in S['legs']:                                   # legs under the trousers (show through knee holes and frayed cuffs)
        capsule(bm, hip, knee, .084 * W, .046 * W)
        capsule(bm, knee, foot, .050 * SLIM, .034 * SLIM)
    sk = finish('skin', bm, .0055, 2); obs.append(sk)
    wound_dig(sk, ch)
    if S.get('reach'): obs += build_hand(S)
    wrists = np.array([S['fall'] @ a[3] for a in S['arms']])
    def armcol(q, n1, n2, n3):
        qq = (np.c_[q, np.ones(len(q))] @ np.array(ch).T)[:, :3]
        c = flesh(q, n1, n2, n3)
        near = np.min([np.linalg.norm(qq - np.array(a[3]), axis=1) for a in S['arms']], axis=0)
        a = sstep(.20, .12, near) * sstep(.40, .55, n1 * .6 + n2 * .4)                         # blood on the hands and wrists
        a = np.maximum(a, .9 * sstep(.64, .70, n2))
        return stain(c, a, n1, n2, n3, .25)
    paint(sk, armcol, ch, True)
    # trousers and shoes
    bm = bmesh.new()
    loft(bm, [(S['pelvis'], -.085, .125 * W, .082, 0), (S['pelvis'], .0, .150 * W * HIPK ** 2, .104, 0), (S['pelvis'], .06, (.115 if WOMAN else .136 * W), .090, 0)])
    for s, hip, knee, foot, turn, z in S['legs']:
        capsule(bm, hip, knee, .094 * W, .050 * W)
        capsule(bm, knee, knee.lerp(foot, .93), .058 * SLIM, .044 * SLIM)
    pants = finish('pants', bm, .0085, 3); obs.append(pants)
    if KIND == 'dress':                                                             # the legs of the woman in the dress are bare
        wound_dig(pants, S['pelvis'])
        paint(pants, lambda q, n1, n2, n3: flesh(q, n1, n2, n3, False), S['pelvis'], True)
    else:
        cut(pants, pants_hole, S['pelvis'])
        def pcol(q, n1, n2, n3):
            f = pants_hole(q, n1, n2, n3, CURCO)
            c = np.array(T['pants']) * (.6 + .85 * n1)[:, None]
            c *= np.where(n3 > .66, .65, 1.0)[:, None]
            c *= (1 - .35 * np.clip(np.sin(q[:, 2] * 55 + 9 * n2 + q[:, 0] * 30), 0, 1) ** 3)[:, None]
            c[(np.abs(q[:, 2] - .03) < .014)] *= .3                                           # waistband
            c = grime(c, n1, n2, n3)
            c = rimshade(c, f, n3, T['pants'])
            a = sstep(.60, .68, n2) * sstep(.54, .60, n1) * (q[:, 2] > -.55) * .9
            return stain(c, np.maximum(a, blood_amt(q, n1, n2, n3, f) * (q[:, 2] > -.30)), n1, n2, n3)
        paint(pants, pcol, S['pelvis'], True)
    if 'skirt' in T:
        hem, scol = T['skirt']
        bm = bmesh.new()
        sm = S.get('skirtM', S['pelvis'])
        loft(bm, [(S['pelvis'], .06, .116 * HIPK, .092 * HIPK, 0), (sm, -.05, .188, .138, 0),
                  (sm, hem * .5, .215, .160, 0), (sm, hem, .245, .182, 0)], 32)
        sk_ = finish('skirt', bm, .009, 3); obs.append(sk_)
        cut(sk_, skirt_hole, sm)
        def scolf(q, n1, n2, n3):
            f = skirt_hole(q, n1, n2, n3, CURCO)
            c = np.array(scol) * (.6 + .85 * n1)[:, None]
            c *= (1 - .30 * np.clip(np.sin(np.arctan2(q[:, 1], q[:, 0]) * 15 + 5 * n2), 0, 1) ** 2)[:, None]
            if KIND == 'dress': c[np.sin(q[:, 0] * 80 + n1 * 6) * np.sin(q[:, 2] * 80 + n2 * 6) > .82] *= 1.9
            c = grime(c, n1, n2, n3)
            c[(q[:, 2] < hem + .07 + .06 * (n1 - .5))] *= .55                              # grimy hem
            c = rimshade(c, f, n3, scol)
            a = sstep(.60, .68, n2) * sstep(.50, .56, n1) * (q[:, 2] < -.10) * .9
            return stain(c, np.maximum(a, .85 * sstep(-1.2, .2, f) * sstep(.28, .52, n1)), n1, n2, n3)
        paint(sk_, scolf, sm, True)
    bm = bmesh.new()
    for s, hip, knee, foot, turn, z in S['legs']:
        ft = tr(foot) @ rz(s * turn + S.get('footyaw', 0)) @ rx(0 if z < .02 else .3)
        capsule(bm, (0, .03, -.015), (0, -.13 * SLIM, -.038), .055 * SLIM, .042 * SLIM, ft)
    shoes = finish('shoes', bm, .007, 2); obs.append(shoes)
    if T.get('barefoot'):
        def feetcol(q, n1, n2, n3):
            c = flesh(q, n1, n2, n3, False)
            return stain(c, np.maximum(sstep(.66, .70, n2), sstep(.78, .82, n3)) * .9, n1, n2, n3, .25)
        paint(shoes, feetcol, I4, True)
    else:
        paint(shoes, lambda q, n1, n2, n3: grime(np.array((.020, .015, .012)) * (.5 + n1)[:, None], n1, n2, n3), I4)
    return obs


def build_hand(S):
    """0.96: the reaching hand, palm toward the player: five fingers with rounded tips, life size (0.98: no nails or claws).
    Modelled about three times finer than the body so the fingers stay apart."""
    s = S['reach']
    _, sh, el, wr = next(a for a in S['arms'] if a[0] == s)
    _, fdir, curl = REACH[S['stage']]
    up = V(s * fdir[0], fdir[1], fdir[2]).normalized()              # wrist to knuckles
    front = V(0, -1, 0); front = (front - up * front.dot(up)).normalized()      # out of the palm
    side = up.cross(front).normalized()
    if side.x * s < 0: side = -side                                 # little finger outward, thumb toward the body
    k = HANDK * (.90 if WOMAN else 1.0)
    def P(u, v, w=0.0): return wr + (up * u + side * v + front * w) * k
    def R(r): return r * k
    bm = bmesh.new()
    capsule(bm, wr - (wr - el).normalized() * .035, P(.012, 0), .027, R(.026))                # wrist, run into the forearm
    for v in (-.027, -.009, .009, .027):                                                        # palm: one bone per finger
        capsule(bm, P(.005, v * .55), P(.082, v, -.002), R(.017), R(.0125))
    capsule(bm, P(.022, -.026, .006), P(.050, -.040, .010), R(.017), R(.012))                 # ball of the thumb
    def digit(base, d, lens, rads, bend):
        p, d = base, d.normalized()
        for j, (ln, r) in enumerate(zip(lens, rads)):
            d = (d + front * bend * (.35 + .55 * j)).normalized()
            q = p + d * R(ln)
            capsule(bm, p, q, R(r), R(r * .78))
            capsule(bm, p, p + d * R(.004), R(r * 1.16), R(r * 1.10))                          # knuckle
            last, ld, p = p, d, q
    for n, (v, ln) in enumerate(((-.027, .93), (-.009, 1.02), (.009, .97), (.027, .80))):
        digit(P(.082, v, -.002), up + side * (v * 3.5), (.040 * ln, .030 * ln, .025 * ln), (.0108, .0094, .0080), curl * (.90 + .08 * n))
    digit(P(.046, -.040, .010), up * .70 - side * .60 + front * .25, (.038, .030), (.0125, .0102), curl * .55)
    hand = finish('hand', bm, .0028, 2)
    tips = np.array(P(.165, 0, .02))
    def handcol(q, n1, n2, n3):                                     # grimy, rotting skin; old blood over the fingertips
        qq = (np.c_[q, np.ones(len(q))] @ np.array(S['chest']).T)[:, :3]
        c = flesh(q, n1, n2, n3, False) * (.62 + .50 * n1)[:, None]
        c *= (1 - .45 * sstep(.56, .66, n3))[:, None]
        a = np.maximum(sstep(.115, .045, np.linalg.norm(qq - tips, axis=1)) * sstep(.36, .56, n2), sstep(.58, .68, n2) * .85)
        return stain(c, a, n1, n2, n3, .25)
    paint(hand, handcol, S['chest'], True)
    return [hand]


def build(S):
    obs = build_body(S) + build_head(S['head'], S)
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
hair_mat = hair_mat_make(); tie_mat = material('tie', False, (.03, .03, .036))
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
if PIN:
    # 0.51: pinned view. The player lies on his back; the camera is his eye, looking straight up at the zombie bent over him at the waist,
    # face down, shoulders either side of its head, upper arms going out and down to his shoulders. The head itself is NOT rendered here:
    # the game draws the head close-up (CLOSE=2, head only) on top, so the jaw can bite. Registered by the json (head origin in pixels).
    S = pose(0)
    pel = tr(V(0, 0, .93 - T['drop']))
    sp = pel @ rx(PA[0]); chs = sp @ tr(V(0, 0, .25)) @ rx(PA[1]); nk = chs @ tr(V(0, 0, .25))
    hd = nk @ tr(V(0, -.028, .145 + PA[7])) @ rx(PA[2]) @ ry(T['tilt'] * .4)
    arms = []
    for s_ in (1, -1):
        sh = chs @ V(s_ * .208 * W, .0, .175)
        el = sh + V(s_ * PA[3], PA[4], -PA[5])
        wr = el + V(s_ * PA[8], PA[6], -PA[9])
        arms.append((s_, sh, el, wr))
    S.update(pelvis=pel, spine=sp, chest=chs, neck=nk, head=hd, arms=arms, fall=I4)
    made = build_body(S)
    made = [o for o in made if o.name not in ('pants', 'shoes', 'skirt') and not o.name.startswith('collar')]
    for o in bpy.data.objects:
        if o.type == 'MESH' and (o.name in ('pants', 'shoes', 'skirt') or o.name.startswith('collar')): bpy.data.objects.remove(o)
    for o in made: o.data.transform(Matrix.Scale(SCALE, 4))
    h = Matrix.Scale(SCALE, 4) @ hd @ V(0, 0, 0)
    Dp, FPX, RX, RY, HX, HY = .75, 914 * .75, 768, 640, 384, 220
    for nm, d in (('key', (.45, .65, .6)), ('rim', (-.7, .45, -.25)), ('rim2', (.8, .3, -.35))):
        bpy.data.objects[nm].rotation_euler = V(*d).to_track_quat('-Z', 'Y').to_euler()
    cam.location = (h.x, h.y, h.z - Dp); cam.rotation_euler = (radians(180), 0, 0)
    cam.data.sensor_fit = 'VERTICAL'; cam.data.sensor_height = 32; cam.data.lens = 32 * FPX / RY
    cam.data.shift_x = (RX / 2 - HX) / RY * -1 * -1 * 0; cam.data.shift_y = -(RY / 2 - HY) / RY
    r.resolution_x, r.resolution_y = RX, RY
    bpy.context.view_layer.update()
    q = world_to_camera_view(scene, cam, h)
    print('HEAD PX', q.x * RX, (1 - q.y) * RY)
    r.filepath = os.path.join(OUT, 'pin%d.png' % ZT)
    bpy.ops.render.render(write_still=True)
    sys.exit(0)
if CLOSE:
    S = pose(FRAMES[0]); made = build(S) if CLOSE != '2' else build_head(pose(FRAMES[0])['head'], S)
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
    if CLOSE == '2':                                         # 0.51: head only, 704 rows tall (long hair hangs below the old 512), same pixels per metre and same rows for the face
        r.resolution_y = 704; cam.data.lens *= 512 / 704.0; cam.data.shift_y = (-.03 * 512 - 96) / 704.0
    r.filepath = os.path.join(OUT, 'close%d.png' % ZT)
    bpy.ops.render.render(write_still=True)
    sys.exit(0)
if os.environ.get('RISE'):                                     # 1.32: getting up out of the ground and out of the casket
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'rise_render.py')).read())
    sys.exit(0)
print('TYPE', ZT, 'scale %.4f stride %.3f' % (SCALE, T['stride'] * SCALE))
made = []
for i in FRAMES:
    for o in made: bpy.data.objects.remove(o)
    S = pose(i)
    made = build(S)
    M = tr(V(S.get('shift', 0), 0, 0)) @ Matrix.Scale(SCALE, 4) @ rz(S.get('yaw', 0)) @ S['fall']
    for o in made:
        o.data.transform(M)
    eyes = []
    bpy.context.view_layer.update()
    pts = [M @ S['head'] @ V(sd * EX, EY - .014, EZ) for sd in (-1, 1)]
    if i >= SIDE0:                                        # in profile the far eye is hidden behind the nose: store the near one twice
        a, b = sorted(pts, key=lambda v: v.y)
        if b.y - a.y > .045: pts = [a, a]
    for v in pts:
        q = world_to_camera_view(scene, cam, v)
        eyes += [int(q.x * 225), int((1 - q.y) * 345)]
    if NWALK <= i < NWALK + NDIE:
        q = world_to_camera_view(scene, cam, M @ S['head'] @ V(0, 0, .01))
        print('HEADPX', ZT, i - NWALK, int(q.x * 225), int((1 - q.y) * 345))
    r.filepath = os.path.join(OUT, 't%d_%02d.png' % (ZT, i))
    bpy.ops.render.render(write_still=True)
    json.dump(eyes, open(os.path.join(OUT, 't%d_%02d.json' % (ZT, i)), 'w'))
