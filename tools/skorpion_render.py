#!/usr/bin/env python3
"""First-person Skorpion (vz. 61 style, no markings), stock folded. Same camera, shading, poses and 15 frames as
pistol_render.py, with its own shape. Usage: python3 tools/skorpion_render.py OUT_DIR [SS] [FRAME | --muzzle]"""
import os
SCENE = r'''
def seg(p, a, b, r):
    a = np.array(a); v = np.array(b) - a
    h = np.clip((p - a) @ v / (v @ v), 0, 1)
    return np.linalg.norm(p - a - h[..., None] * v, axis=-1) - r

def scene(p, P):
    q = (p - P['pos']) @ P['R']
    s = q - np.array([0, 0, P['slide'] * .7])
    x, y, z = q[..., 0], q[..., 1], q[..., 2]
    none = np.full(x.shape, 1e9)
    # upper receiver: boxy, raised ribs at the rear, ejection slot; the cocking knobs move with the bolt
    upper = ext(q, [(-.004, -.002), (.198, -.002), (.198, .028), (.190, .032), (-.004, .032)], .0135, .003)
    for rz in (.020, .034):
        upper = np.minimum(upper, ext(q, [(rz, .000), (rz + .005, .000), (rz + .005, .0335), (rz, .0335)], .0148, .0008))
    upper = np.maximum(upper, -rbox(q, (.0135, .020, .100), (.004, .0045, .040), .001))
    knobs = np.minimum(seg(s, (-.019, .017, .150), (.019, .017, .150), .0052), rbox(s, (.0105, .020, .100), (.002, .0035, .030), .001))
    barrel = np.maximum(cylz(q, 0, .0145, .224, .0062, .030), -cylz(q, 0, .0145, .257, .0033, .012))
    lower = ext(q, [(-.004, .000), (.150, .000), (.150, -.016), (.128, -.026), (.080, -.026), (.050, -.018), (.0, -.018)], .0125, .002)
    guard = np.maximum(ext(q, [(.044, -.016), (.090, -.022), (.088, -.048), (.076, -.056), (.052, -.054), (.040, -.040)], .0045, .0018),
                       -poly(q[..., 2], q[..., 1], [(.048, -.022), (.083, -.027), (.081, -.045), (.073, -.050), (.055, -.049), (.047, -.038)]))
    trig = ext(q, [(.058, -.018), (.066, -.018), (.062, -.032), (.065, -.043), (.060, -.043), (.055, -.031)], .0033, .001)
    wood = ext(q, [(-.006, -.016), (.046, -.016), (.040, -.045), (.030, -.108), (-.028, -.104), (-.018, -.060), (-.008, -.036)], .0155, .005)
    # wire stock folded forward over the top: hinge at the back, two rods, butt loop hanging ahead of the muzzle
    # wire stock after the reference photo: posts at the rear, round elbows, two rods, a leg down behind the muzzle,
    # and the long narrow butt-plate loop ahead of it. Points are (z, y) of the side profile.
    def arc(cz, cy, r, a0, a1):
        return [(cz + r * np.cos(t), cy + r * np.sin(t)) for t in np.radians(np.linspace(a0, a1, 6))]
    # 1.38: rods just above the body, then ONE open U at the front (down, round the bottom, part of the way up)
    rod = ([(-.012, .006)] + arc(.000, .0285, .010, 180, 90) + arc(.228, .0285, .010, 90, 0)
           + arc(.252, -.022, .014, 180, 360) + [(.266, .022)])
    st = none
    for sx in (-.0145, .0145):
        for (z0, y0), (z1, y1) in zip(rod, rod[1:]):
            st = np.minimum(st, seg(q, (sx, y0, z0), (sx, y1, z1), .0033))
        st = np.minimum(st, seg(q, (sx, .012, -.012), (sx, .020, -.012), .0050))      # knurled collars at the elbow
        st = np.minimum(st, seg(q, (sx, .0385, .004), (sx, .0385, .016), .0045))
    st = np.minimum(st, seg(q, (-.0145, -.036, .252), (.0145, -.036, .252), .0032))      # the two sides are joined at the bottom
    st = np.minimum(st, seg(q, (-.021, .006, -.012), (.021, .006, -.012), .0068))        # hinge
    sight = ext(q, [(.178, .030), (.188, .030), (.185, .041), (.181, .041)], .002, .0005)
    pins = np.minimum(seg(q, (-.0155, -.008, .030), (.0155, -.008, .030), .0036), seg(q, (-.0165, -.006, .068), (-.011, -.006, .068), .005))
    lever = seg(q, (-.0165, -.006, .068), (-.0165, -.018, .056), .0022)
    # curved box magazine ahead of the trigger guard
    m = q - np.array([0, P['mag'], 0])
    mag = ext(m, [(.096, -.012), (.126, -.012), (.128, -.050), (.137, -.088), (.148, -.110), (.120, -.120), (.108, -.096), (.099, -.055)], .0078, .0022)
    mag = np.maximum(mag, -np.maximum(np.abs(m[..., 2] - .113 - 2.6 * (m[..., 1] + .045) ** 2) - .003, .0068 - np.abs(m[..., 0])))
    brass = copper = none
    if P.get('loaded'):
        brass = seg(m, (0, -.008, .100), (0, -.008, .117), .0047); copper = seg(m, (0, -.008, .118), (0, -.008, .123), .0038)
    body = np.minimum.reduce([upper, lower, guard])
    steel = np.minimum.reduce([trig, pins, lever, knobs])
    frame = np.minimum.reduce([st, sight])
    if P.get('part') == 'gun': mag = brass = copper = none
    elif P.get('part') == 'mag': body = frame = steel = wood = barrel = none
    ds = np.stack([body, frame, none, mag, wood, np.minimum(steel, barrel), none, brass, copper], -1)
    return ds.min(-1), ds.argmin(-1), q
'''
here = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(here, 'pistol_render.py')).read()
def sub(a, b):
    global src
    assert a in src, a
    src = src.replace(a, b)
sub('def normal(p, P):', SCENE + '\ndef normal(p, P):')
sub('MUZZLE_Z = .2035', 'MUZZLE_Z = .258')
sub('.0145, .212])', '.0145, .262])')
sub('sx=488, sy=402', 'sx=488, sy=408')
sub('col[wd] *= (grain * check)[wd][:, None]', 'groove = np.where((np.abs(np.sin(zz * 420)) < .30) & (yy < -.055) & (yy > -.098), .55, 1.06)\n    col[wd] *= (grain * groove * 1.12)[wd][:, None]')
sub("f'pistol_{i:02d}.png'", "f'sk_{i:02d}.png'")
sub("only = [int", "if '--side' in sys.argv:\n    Image.fromarray((render(pose(yaw=90, pitch=0, roll=0, sx=625, sy=330, z=.52, slide=0, mag=0, flash=0), 0) * 255).astype(np.uint8), 'RGBA').save(os.path.join(OUT, 'side.png')); sys.exit()\nonly = [int")
# 1.49: its own reload cant, further to the right than the pistol's (-55), and lower so the stock stays in the picture
sub("RL = dict(flash=0, slide=-.040, roll=-55, pitch=35, yaw=5, z=.42, sx=535, sy=372)",
    "RL = dict(flash=0, slide=-.040, roll=-75, pitch=35, yaw=5, z=.42, sx=535, sy=398)")
sub("roll=-28, pitch=18, yaw=8, z=.34, sx=500, sy=385", "roll=-40, pitch=18, yaw=8, z=.34, sx=500, sy=398")
sub("np.array([0, y, .02])", "np.array([0, y, .112])")          # --axis measured at the magazine well, ahead of the guard
exec(compile(src, 'skorpion', 'exec'))
