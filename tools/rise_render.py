# Poses and renders of zombies getting up. Run through zombie_blender.py:
#   RISE=1 blender -b -P tools/zombie_blender.py -- TYPE 0 OUTDIR
# Output per type: g00..g17 (out of the ground), a00..a13 and b00..b13 (out of the casket seen at yaw 35 and 65), png + json.
# Executed inside zombie_blender.py, so its skeleton, meshes and materials are in scope.
import coffin_model as CM
from rise_stage import camera, ground_holdout, shoot, PPM, CW, CH

def U(v): return V(*v).normalized()

def ik(root, target, a, b, pole):
    """Directions of the two bones from root so that the end lies on target (or as near as the lengths allow)."""
    d = V(*target) - root
    L = min(max(d.length, abs(a - b) + .01), a + b - .001)
    n = d.normalized()
    x = (a * a - b * b + L * L) / (2 * L)
    p = V(*pole); p = (p - n * p.dot(n)).normalized()
    mid = root + n * x + p * sqrt(max(a * a - x * x, 0))
    return (mid - root).normalized(), (root + n * L - mid).normalized()

def torso(k):
    pel = tr(k['p']) @ rz(radians(k['yaw'])) @ rx(radians(k['pitch']))
    sp = pel @ rx(radians(k['bend'] * .45))
    ch = sp @ tr(V(0, 0, .25)) @ rx(radians(k['bend'] * .55))
    nk = ch @ tr(V(0, 0, .25))
    hd = nk @ rx(radians(k['head'])) @ ry(radians(k.get('loll', 6))) @ tr(V(0, -.028, .145))
    return pel, sp, ch, nk, hd

def key(p, pitch, arms, legs, yaw=0, bend=0, head=0, tilt=0.0, hand=None, loll=6):
    """A keyframe: arm and leg targets turned into bone directions, so that the poses between keys keep their lengths.
    arms, legs: for side +1 and -1, ('ik', target, pole) in the sequence's space, or ('fk', d1, d2) in the space of the body yaw."""
    k = dict(p=V(*p), pitch=pitch, yaw=yaw, bend=bend, head=head, tilt=tilt, loll=loll)
    pel, sp, ch, nk, hd = torso(k)
    Y = rz(radians(yaw))
    k['arm'], k['leg'] = [], []
    for s, a in zip((1, -1), arms):
        sh = ch @ V(s * (.180 if WOMAN else .208 * W), 0, .175)
        k['arm'].append(ik(sh, a[1], .31, .28, a[2]) if a[0] == 'ik' else ((Y @ U(a[1])).normalized(), (Y @ U(a[2])).normalized()))
    for s, l in zip((1, -1), legs):
        hip = pel @ V(s * .09 * W, 0, -.03)
        k['leg'].append(ik(hip, l[1], .45, .44, l[2]) if l[0] == 'ik' else ((Y @ U(l[1])).normalized(), (Y @ U(l[2])).normalized()))
    k['hand'] = [None if not hand or h is None else (Y @ U(h)).normalized() for h in (hand or (None, None))]
    return k

def mix(a, b, f):
    g = lambda x, y: x + (y - x) * f
    nv = lambda x, y: x.lerp(y, f).normalized()
    k = {n: g(a[n], b[n]) for n in ('pitch', 'yaw', 'bend', 'head', 'tilt', 'loll')}
    k['p'] = a['p'].lerp(b['p'], f)
    for n in ('arm', 'leg'): k[n] = [(nv(x[0], y[0]), nv(x[1], y[1])) for x, y in zip(a[n], b[n])]
    k['hand'] = []
    for i in range(2):
        x, y = a['hand'][i], b['hand'][i]
        x = x if x is not None else a['arm'][i][1]
        y = y if y is not None else b['arm'][i][1]
        k['hand'].append(nv(x, y))
    return k

def skeleton(k):
    pel, sp, ch, nk, hd = torso(k)
    arms, legs, hax = [], [], {}
    for i, s in enumerate((1, -1)):
        sh = ch @ V(s * (.180 if WOMAN else .208 * W), 0, .175)
        el = sh + k['arm'][i][0] * .31
        arms.append((s, sh, el, el + k['arm'][i][1] * .28)); hax[s] = k['hand'][i]
        hip = pel @ V(s * .09 * W, 0, -.03)
        kn = hip + k['leg'][i][0] * .45
        ft = kn + k['leg'][i][1] * .44
        legs.append((s, hip, kn, ft, .12, 0.0))
    thigh = (k['leg'][0][0] + k['leg'][1][0]).normalized()
    down = (pel.to_3x3() @ V(0, 0, -1)).lerp(thigh, .8).normalized()        # the skirt follows the thighs
    q = V(0, 0, -1).rotation_difference(down)
    skirt = tr(pel @ V(0, 0, 0)) @ q.to_matrix().to_4x4() @ rz(radians(k['yaw']))
    return dict(pelvis=pel, spine=sp, chest=ch, neck=nk, head=hd, arms=arms, legs=legs, fall=I4, ph=0.0, handax=hax,
                skirtM=skirt, footyaw=radians(k['yaw']))

def sample(keys, spans, n):
    """n poses along the keys; spans: relative time of each step between keys. Ends exactly on the first and last key."""
    total, out = sum(spans), []
    for i in range(n):
        t, j = total * i / (n - 1), 0
        while j < len(spans) - 1 and t > spans[j]: t -= spans[j]; j += 1
        f = min(t / spans[j], 1.0)
        out.append(mix(keys[j], keys[j + 1], f * .5 + .5 * f * f * (3 - 2 * f)))
    return out

def S_(v): return tuple(c / SCALE for c in v)          # metres to body units

def stand(x, y, yaw):
    d = T['arm']
    arm = [('fk', (s * d[n][0][0] * .5, d[n][0][1] * .5, -1), (s * d[n][1][0] * .5, d[n][1][1] * .5, -.8)) for n, s in enumerate((1, -1))]
    Y = rz(radians(yaw)); c = V(x, y, 0) / SCALE
    feet = [c + Y @ V(.11, -.10, .07), c + Y @ V(-.11, .10, .07)]
    pole = Y @ V(0, -1, 0)
    return key((x / SCALE, y / SCALE, .915), 3, arm, [('ik', f, pole) for f in feet], yaw=yaw, head=-4)

def ground_keys():
    YAW = 34
    Y = rz(radians(YAW))
    def w(x, y, z): return Y @ V(x, y, z)
    def hands(x, y, z=.045, out=.9): return [('ik', w(s * x, y, z), w(s * out, .3, .5)) for s in (1, -1)]
    flat = ((.12, -1, -.08), (-.12, -1, -.08))
    hole = [('fk', (.1, -.2, -1), (0, .5, -1)), ('fk', (-.1, .1, -1), (0, .6, -1))]
    def K(p, pitch, arms, legs, **kw): return key(tuple(w(*p)), pitch, arms, legs, yaw=YAW, **kw)
    up = [('fk', (.30, -.30, .9), (.05, -.55, .8)), ('fk', (-.20, -.05, 1), (-.02, -.35, .9))]
    fwd = [('fk', (.55, -.55, .60), (-.10, -.95, .10)), ('fk', (-.45, -.30, .85), (.10, -.85, .50))]
    knee_fwd = [('fk', (.10, -.10, -1), (0, .75, -.65)), ('fk', (-.25, -.80, -.55), (0, 1, -.12))]
    crawlA = [('ik', w(.24, -.86, .045), w(1, .5, .2)), ('ik', w(-.25, -.42, .045), w(-1, .7, .2))]
    crawlB = [('ik', w(.25, -.42, .045), w(1, .7, .2)), ('ik', w(-.24, -.86, .045), w(-1, .5, .2))]
    legsA = [('fk', (.05, .06, -1), (0, 1, -.04)), ('fk', (-.08, -.58, -.80), (0, 1, -.10))]
    legsB = [('fk', (.08, -.58, -.80), (0, 1, -.10)), ('fk', (-.05, .06, -1), (0, 1, -.04))]
    keys = [
        K((0, .05, -.98), 4, up, hole, head=18),                                   # only the hands are out
        K((0, .05, -.82), 14, fwd, hole, head=12),                                  # arms reach over the edge
        K((0, .02, -.68), 34, hands(.33, -.58), hole, head=-20, bend=10, hand=flat),      # hands slap down
        K((0, .02, -.40), 56, hands(.34, -.56, out=1.2), hole, head=-48, bend=14, hand=flat, loll=16),   # head and shoulders heave out
        K((0, .05, .00), 40, hands(.29, -.52), hole, head=-36, bend=6, hand=flat, loll=-8),             # arms press, hips clear
        K((0, .05, .32), 68, hands(.27, -.66), knee_fwd, head=-55, bend=8, hand=flat),                  # one knee up
        K((0, .02, .47), 80, crawlA, legsA, head=-62, bend=10, hand=flat, loll=14),                     # crawl
        K((0, -.02, .45), 84, crawlB, legsB, head=-58, bend=12, hand=flat, loll=-10),
        K((0, .00, .52), 36, [('ik', w(.17, -.46, .56), w(1, .4, .3)), ('ik', w(-.34, -.42, .12), w(-1, .5, .3))],
          [('fk', (.14, -.98, -.06), (0, .06, -1)), ('fk', (-.04, .05, -1), (0, 1, -.03))], bend=22, head=-26, hand=((.1, -1, -.5), (0, -1, -.3))),
        K((0, .00, .70), 58, [('ik', w(.17, -.34, .55), w(1, .5, .2)), ('fk', (-.12, -.25, -1), (0, -.45, -1))],
          [('ik', w(.14, -.24, .07), w(0, -1, 0)), ('ik', w(-.15, .20, .07), w(0, -1, 0))], bend=28, head=-48),
        K((0, .00, .82), 34, [('fk', (.16, -.30, -1), (.05, -.55, -1)), ('fk', (-.12, -.25, -1), (0, -.45, -1))],
          [('ik', w(.13, -.18, .07), w(0, -1, 0)), ('ik', w(-.13, .14, .07), w(0, -1, 0))], bend=22, head=-30, loll=-12),
        stand(0, 0, 0)]
    return sample(keys, [1.0, 1.0, 1.2, 1.3, 1.1, 1.1, 1.1, 1.2, 1.2, 1.0, 1.2], 18)

def casket_keys(yaw):
    z = .11 + .115                                      # casket floor plus half the body's depth
    T_ = CM.tilt(CM.CASKET_TILT)
    def t(x, y, zz): return V(x, y, zz) / SCALE         # targets in casket space (metres)
    flatleg = [('fk', (s * .02, -1, -.01), (-s * .02, -1, -.02)) for s in (1, -1)]
    cross = [('fk', (s * .16, -1, .06), (-s * .93, .30, .22)) for s in (1, -1)]
    def rim(y, x=.45): return [('ik', t(s * x, y, .39), (s * 1, .4, .5)) for s in (1, -1)]
    def K(p, pitch, arms, legs, **kw): return key(S_(p), pitch, arms, legs, **kw)
    keys = [
        K((0, .11, z), -90, cross, flatleg, head=4, tilt=1),                                                # lying flat
        K((0, .11, z), -89, cross, flatleg, head=36, bend=6, tilt=1, loll=22),                              # the head comes up
        K((0, .11, z), -72, [('ik', t(s * .33, .22, .15), (s, .2, .6)) for s in (1, -1)], flatleg, head=26, bend=30, tilt=1),   # chest curls up
        K((0, .11, z), -42, rim(.12), flatleg, head=14, bend=26, tilt=1, loll=-14),                         # hands on the rim
        K((0, .10, z + .01), -4, rim(-.22), flatleg, head=4, bend=20, tilt=1, loll=10),                     # sitting up
        K((-.02, .08, z + .03), 16, rim(-.30), [('fk', (.08, -1, .05), (0, -1, -.1)), ('fk', (-.45, -.55, .72), (.05, -.35, -1))],
          yaw=-30, head=-8, bend=18, tilt=1),                                                                # turns, draws a knee up
        K((-.10, -.04, .52), 46, [('ik', t(-.46, .22, .42), (0, 1, .4)), ('ik', t(-.46, -.34, .42), (0, -1, .4))],
          [('ik', t(-.06, .14, .15), (-1, 0, .5)), ('ik', t(-.20, -.20, .16), (-1, 0, .5))], yaw=-68, head=-34, bend=18, tilt=.8),   # gathers itself on its feet
        K((-.40, -.04, .72), 40, [('ik', t(-.46, .30, .45), (.3, 1, .4)), ('fk', (-.3, -.7, -.5), (0, -.9, -.2))],
          [('ik', t(-.04, .12, .18), (-1, 0, .6)), ('ik', t(-.80, -.16, .07), (-1, 0, 0))], yaw=-86, head=-30, bend=16, tilt=.3),    # one leg over the side
        K((-.72, -.02, .72), 42, [('ik', t(-.50, .30, .45), (.4, 1, .4)), ('fk', (-.15, -.3, -1), (0, -.5, -1))],
          [('ik', t(-.62, .16, .09), (-1, 0, 0)), ('ik', t(-.86, -.16, .07), (-1, 0, 0))], yaw=-80, head=-36, bend=22),               # both feet down, bent
        K((-.80, -.01, .85), 20, [('fk', (.16, -.3, -1), (.05, -.55, -1)), ('fk', (-.12, -.25, -1), (0, -.45, -1))],
          [('ik', t(-.86, .09, .07), (-1, 0, 0)), ('ik', t(-.88, -.14, .07), (-1, 0, 0))], yaw=-(yaw + 90) / 2, head=-20, bend=16),
        stand(-.82, 0, -yaw)]
    return sample(keys, [.8, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, .9, .9], 14)

def render_rise():
    cam.hide_render = True
    camera(scene)
    def one(name, k, extra):
        if os.path.exists(os.path.join(OUT, name + '.png')) and os.path.exists(os.path.join(OUT, name + '.json')): return
        nonlocal_made = [o for o in bpy.data.objects if o.type not in ('CAMERA', 'LIGHT') and not o.name.startswith(('coffin', 'gnd'))]
        for o in nonlocal_made: bpy.data.objects.remove(o)
        for coll in (bpy.data.meshes, bpy.data.curves, getattr(bpy.data, 'hair_curves', [])):
            for d in [d for d in coll if d.users == 0]: coll.remove(d)
        S = skeleton(k)
        obs = build(S)
        M = extra @ Matrix.Scale(SCALE, 4)
        for o in obs: o.data.transform(M)
        bpy.context.view_layer.update()
        def px(v):
            q = world_to_camera_view(scene, scene.camera, M @ v)
            return [int(round(q.x * CW * PPM / 2)), int(round((1 - q.y) * CH * PPM / 2))]
        eyes = [px(S['head'] @ V(sd * EX, EY - .014, EZ)) for sd in (-1, 1)]
        face = (M.to_3x3() @ (S['head'].to_3x3() @ V(0, -1, 0))).normalized()
        seen = face.dot((V(0, -5.2, 1.6) - M @ (S['head'] @ V(0, 0, 0))).normalized()) > .25
        json.dump(dict(head=px(S['head'] @ V(0, 0, .01)), eyes=eyes if seen else [[0, 0], [0, 0]]), open(os.path.join(OUT, name + '.json'), 'w'))
        shoot(os.path.join(OUT, name), SAMPLES if SAMPLES < 24 else 12)
    gnd = ground_holdout(scene)
    only = os.environ.get('ONLY')
    if not only or 'g' in only:
        for i, k in enumerate(ground_keys()): one('g%02d' % i, k, I4)
    for letter, yaw in (('a', 35), ('b', 65)):
        if only and letter not in only: continue
        for o in [o for o in bpy.data.objects if o.name.startswith('coffin')]: bpy.data.objects.remove(o)
        CM.casket(yaw)
        for o in bpy.data.objects:
            if o.name.startswith('coffin'): o.is_holdout = True
        for i, k in enumerate(casket_keys(yaw)):
            tl = tr(V(0, -1.12, 0)) @ rx(radians(CM.CASKET_TILT * k['tilt'])) @ tr(V(0, 1.12, 0))
            one('%s%02d' % (letter, i), k, rz(radians(yaw)) @ tl)

render_rise()
