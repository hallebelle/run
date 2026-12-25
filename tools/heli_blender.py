#!/usr/bin/env python3
"""Original crashed helicopter for the wake-up intro, modelled and rendered in Blender (Cycles, CPU).
Run: blender -b -P tools/heli_blender.py -- OUTDIR SAMPLES SCALE PASS
  PASS  fire = lit by the fire, cold = moon light only, both = the two renders
  SCALE 1 = 640x320 (the sprite canvas), 2 = 1280x640 (packed down to 640x320 by heli_gen.py)
Writes OUTDIR/heli_fire.png, OUTDIR/heli_cold.png and OUTDIR/emit.txt (ground row and the
pixel positions of the fire sources at SCALE 1; copy them into HELI_* in main.c if they change)."""
import bpy, bmesh, math, sys, os, random
from mathutils import Vector, Matrix, Euler, noise
from bpy_extras.object_utils import world_to_camera_view

args = sys.argv[sys.argv.index("--") + 1:]
OUT, SAMP, SCALE = args[0], int(args[1]), float(args[2])
WHICH = args[3] if len(args) > 3 else "both"
os.makedirs(OUT, exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
sc = bpy.context.scene
R = random.Random(31)
BIG = 1.35                                # 1.21: apparent size (camera closer and lower by this: same ground row, a bigger machine)
YAW, GX = math.radians(-22), 1.3          # the wreck's heading and where it stands (world)
CW, CH, GROUND_ROW = 640, 320, 240        # sprite canvas, row of the wreck's ground line

def ss(x):
    x = max(0.0, min(1.0, x)); return x * x * (3 - 2 * x)
def lerp(a, b, t): return a + (b - a) * t
def fbm(p, s, octs=3):
    v = a = tot = 0.0; f = s
    a = 1.0
    for i in range(octs):
        v += a * noise.noise(Vector((p[0] * f + 17.3 * i, p[1] * f - 9.1 * i, p[2] * f + 3.7 * i))); tot += a; a *= 0.5; f *= 2.03
    return v / tot

# ---------------------------------------------------------------- materials
def mnodes(name):
    m = bpy.data.materials.new(name); m.use_nodes = True
    nt = m.node_tree
    for n in list(nt.nodes): nt.nodes.remove(n)
    return m, nt.nodes, nt.links
def nd(nodes, kind, **kw):
    n = nodes.new(kind)
    for k, v in kw.items(): setattr(n, k, v)
    return n
def mrange(nodes, links, src, a, b, c=0.0, d=1.0):
    n = nd(nodes, "ShaderNodeMapRange"); n.clamp = True
    n.inputs["From Min"].default_value = a; n.inputs["From Max"].default_value = b
    n.inputs["To Min"].default_value = c; n.inputs["To Max"].default_value = d
    if src is not None: links.new(src, n.inputs["Value"])
    return n
def mathn(nodes, links, op, a, b, clamp=False):
    n = nd(nodes, "ShaderNodeMath"); n.operation = op; n.use_clamp = clamp
    for i, x in enumerate((a, b)):
        if isinstance(x, (int, float)): n.inputs[i].default_value = x
        else: links.new(x, n.inputs[i])
    return n.outputs[0]
def noisen(nodes, links, coord, scale, detail=6, rough=0.6):
    n = nd(nodes, "ShaderNodeTexNoise")
    n.inputs["Scale"].default_value = scale; n.inputs["Detail"].default_value = detail; n.inputs["Roughness"].default_value = rough
    links.new(coord, n.inputs["Vector"]); return n.outputs["Fac"]
def mix(nodes, links, fac, c1, c2):
    n = nd(nodes, "ShaderNodeMixRGB")
    for i, x in ((1, c1), (2, c2)):
        if isinstance(x, tuple): n.inputs[i].default_value = x + (1.0,)
        else: links.new(x, n.inputs[i])
    if isinstance(fac, (int, float)): n.inputs[0].default_value = fac
    else: links.new(fac, n.inputs[0])
    return n.outputs[0]

def paint_mat(name, base=(0.060, 0.078, 0.045), soot=0.7):
    m, n, l = mnodes(name)
    out = nd(n, "ShaderNodeOutputMaterial"); bs = nd(n, "ShaderNodeBsdfPrincipled")
    co = nd(n, "ShaderNodeTexCoord").outputs["Object"]
    z = nd(n, "ShaderNodeSeparateXYZ"); l.new(co, z.inputs[0])
    big = noisen(n, l, co, 2.1, 7, 0.65); mid = noisen(n, l, co, 11, 9); fine = noisen(n, l, co, 75, 4)
    sootm = mrange(n, l, big, 0.36, 0.64).outputs[0]
    top = mrange(n, l, z.outputs["Z"], 1.0, 2.7, 0.0, 0.55).outputs[0]
    sf = mathn(n, l, 'ADD', mathn(n, l, 'MULTIPLY', sootm, soot), top, True)
    for hp in ((0.05, -0.7, 1.12), (-0.7, 0.0, 2.1), (1.7, -0.5, 0.7), (-0.3, 0.0, 2.4)):
        dv = nd(n, "ShaderNodeVectorMath"); dv.operation = 'DISTANCE'; l.new(co, dv.inputs[0]); dv.inputs[1].default_value = hp
        sf = mathn(n, l, 'ADD', sf, mrange(n, l, mathn(n, l, 'ADD', dv.outputs["Value"], mathn(n, l, 'MULTIPLY', mid, 0.6)), 1.5, 0.35, 0.0, 0.75).outputs[0], True)
    wear = mrange(n, l, mid, 0.66, 0.74).outputs[0]
    c1 = mix(n, l, sf, base, (0.012, 0.011, 0.010))
    c2 = mix(n, l, wear, c1, (0.20, 0.20, 0.21))
    def band(src, lo, hi):
        return mathn(n, l, 'MULTIPLY', mathn(n, l, 'GREATER_THAN', src, lo), mathn(n, l, 'LESS_THAN', src, hi))
    def lines(src, step, w):
        return mathn(n, l, 'LESS_THAN', mathn(n, l, 'FRACT', mathn(n, l, 'ADD', mathn(n, l, 'DIVIDE', src, step), 10.0), 0.0), w)
    X, Z = z.outputs["X"], z.outputs["Z"]
    seam = mathn(n, l, 'MAXIMUM', lines(X, 0.46, 0.035), lines(Z, 0.44, 0.035))
    rivet = mathn(n, l, 'MULTIPLY', mathn(n, l, 'MAXIMUM', lines(mathn(n, l, 'ADD', X, 0.05), 0.46, 0.06), lines(mathn(n, l, 'ADD', Z, 0.05), 0.44, 0.06)),
                  mathn(n, l, 'MULTIPLY', lines(X, 0.085, 0.3), lines(Z, 0.085, 0.3)))
    chip = mathn(n, l, 'SUBTRACT', 1.0, mrange(n, l, mid, 0.52, 0.66).outputs[0])
    clean = mathn(n, l, 'MULTIPLY', chip, mathn(n, l, 'SUBTRACT', 1.0, mathn(n, l, 'MULTIPLY', sf, 0.7)))
    stripe = mathn(n, l, 'MULTIPLY', band(Z, 0.66, 0.80), clean)
    ring = mathn(n, l, 'MULTIPLY', mathn(n, l, 'MAXIMUM', band(X, -2.55, -2.25), band(X, -3.05, -2.90)), clean)
    c2 = mix(n, l, stripe, c2, (0.42, 0.10, 0.025))
    c2 = mix(n, l, ring, c2, (0.45, 0.43, 0.36))
    c2 = mix(n, l, mathn(n, l, 'MULTIPLY', seam, 0.75), c2, (0.004, 0.004, 0.004))
    c2 = mix(n, l, rivet, c2, (0.22, 0.22, 0.22))
    l.new(c2, bs.inputs["Base Color"]); l.new(wear, bs.inputs["Metallic"])
    bs.inputs["Roughness"].default_value = 0.55
    bump = nd(n, "ShaderNodeBump"); bump.inputs["Strength"].default_value = 0.12
    l.new(fine, bump.inputs["Height"]); l.new(bump.outputs["Normal"], bs.inputs["Normal"])
    l.new(bs.outputs[0], out.inputs[0]); return m

def flat_mat(name, col, rough=0.8, metal=0.0, alpha=1.0):
    m, n, l = mnodes(name)
    out = nd(n, "ShaderNodeOutputMaterial"); bs = nd(n, "ShaderNodeBsdfPrincipled")
    co = nd(n, "ShaderNodeTexCoord").outputs["Object"]
    var = mrange(n, l, noisen(n, l, co, 6, 5), 0.3, 0.7, 0.6, 1.3).outputs[0]
    c = nd(n, "ShaderNodeMixRGB"); c.blend_type = 'MULTIPLY'; c.inputs[0].default_value = 1.0
    c.inputs[1].default_value = col + (1.0,); l.new(var, c.inputs[2])
    l.new(c.outputs[0], bs.inputs["Base Color"])
    bs.inputs["Roughness"].default_value = rough; bs.inputs["Metallic"].default_value = metal; bs.inputs["Alpha"].default_value = alpha
    l.new(bs.outputs[0], out.inputs[0]); return m

EMBER = []                                  # math nodes whose value is the ember glow (0 in the cold pass)
def engine_mat():
    m, n, l = mnodes("engine")
    out = nd(n, "ShaderNodeOutputMaterial"); bs = nd(n, "ShaderNodeBsdfPrincipled")
    co = nd(n, "ShaderNodeTexCoord").outputs["Object"]
    big = noisen(n, l, co, 5, 6)
    rust = mix(n, l, mrange(n, l, big, 0.4, 0.65).outputs[0], (0.11, 0.105, 0.105), (0.16, 0.07, 0.03))
    l.new(rust, bs.inputs["Base Color"]); bs.inputs["Metallic"].default_value = 0.9; bs.inputs["Roughness"].default_value = 0.4
    glow = mrange(n, l, noisen(n, l, co, 9, 5), 0.52, 0.68).outputs[0]
    em = nd(n, "ShaderNodeMath"); em.operation = 'MULTIPLY'; em.inputs[1].default_value = 0.8; l.new(glow, em.inputs[0]); EMBER.append(em)
    bs.inputs["Emission Color"].default_value = (1.0, 0.25, 0.04, 1.0); l.new(em.outputs[0], bs.inputs["Emission Strength"])
    l.new(bs.outputs[0], out.inputs[0]); return m

def dirt_mat():
    m, n, l = mnodes("dirt")
    out = nd(n, "ShaderNodeOutputMaterial"); bs = nd(n, "ShaderNodeBsdfPrincipled")
    co = nd(n, "ShaderNodeTexCoord").outputs["Object"]
    sx = nd(n, "ShaderNodeSeparateXYZ"); l.new(co, sx.inputs[0])
    big = noisen(n, l, co, 0.8, 5); mid = noisen(n, l, co, 7, 6); fine = noisen(n, l, co, 45, 6)
    dust = mrange(n, l, big, 0.35, 0.65).outputs[0]
    c0 = mix(n, l, dust, (0.030, 0.024, 0.020), (0.085, 0.07, 0.058))
    dv = nd(n, "ShaderNodeVectorMath"); dv.operation = 'DISTANCE'; l.new(co, dv.inputs[0]); dv.inputs[1].default_value = (GX + 0.5, -0.3, 0.0)
    dist = mathn(n, l, 'ADD', dv.outputs["Value"], mathn(n, l, 'MULTIPLY', mid, 1.2))
    scorch = mrange(n, l, dist, 1.2, 4.8, 1.0, 0.0).outputs[0]
    c1 = mix(n, l, mathn(n, l, 'MULTIPLY', scorch, 0.85), c0, (0.006, 0.0055, 0.005))
    l.new(c1, bs.inputs["Base Color"]); bs.inputs["Roughness"].default_value = 0.95
    bump = nd(n, "ShaderNodeBump"); bump.inputs["Strength"].default_value = 0.5; l.new(fine, bump.inputs["Height"]); l.new(bump.outputs["Normal"], bs.inputs["Normal"])
    ax = mathn(n, l, 'ABSOLUTE', sx.outputs["X"], 0.0)
    axj = mathn(n, l, 'ADD', ax, mathn(n, l, 'MULTIPLY', mid, 1.6))
    fx = mrange(n, l, axj, 6.3, 3.8).outputs[0]
    fy1 = mrange(n, l, mathn(n, l, 'ADD', sx.outputs["Y"], mathn(n, l, 'MULTIPLY', mid, 0.5)), -1.65, -0.45).outputs[0]
    fy2 = mrange(n, l, sx.outputs["Y"], 5.2, 1.8).outputs[0]
    al = mathn(n, l, 'MULTIPLY', mathn(n, l, 'MULTIPLY', fx, fy1), fy2)
    l.new(al, bs.inputs["Alpha"]); l.new(bs.outputs[0], out.inputs[0]); return m

M_PAINT = paint_mat("paint"); M_PAINT2 = paint_mat("paint2", (0.04, 0.048, 0.03), 0.85)
M_IN = flat_mat("interior", (0.022, 0.02, 0.018), 0.9); M_EDGE = flat_mat("edge", (0.28, 0.27, 0.27), 0.45, 0.9)
M_BLADE = flat_mat("blade", (0.022, 0.022, 0.025), 0.45, 0.2); M_CLOTH = flat_mat("cloth", (0.014, 0.013, 0.013), 0.95)
M_GLASS = flat_mat("glass", (0.05, 0.075, 0.12), 0.05, 0.3, 0.7); M_ENGINE = engine_mat(); M_DIRT = dirt_mat()
M_CABLE = flat_mat("cable", (0.01, 0.01, 0.01), 0.6)

# ---------------------------------------------------------------- geometry helpers
def add_obj(name, bm, mats, parent=None, smooth=True, solid=0.0, loc=(0, 0, 0), rot=(0, 0, 0)):
    me = bpy.data.meshes.new(name)
    bm.normal_update(); bm.to_mesh(me); bm.free()
    if smooth:
        for p in me.polygons: p.use_smooth = True
    for m in mats: me.materials.append(m)
    ob = bpy.data.objects.new(name, me); sc.collection.objects.link(ob)
    ob.location = loc; ob.rotation_euler = rot; ob.parent = parent
    if solid > 0:
        md = ob.modifiers.new("s", 'SOLIDIFY'); md.thickness = solid; md.offset = -1; md.use_even_offset = True
        md.material_offset = 1; md.material_offset_rim = 2
    return ob

def faces_outward(bm, ref=None):
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces[:])

def sweep(pts, prof, cap_start=False, cap_end=False, up=Vector((0, 0, 1)), jag_end=0.0, jag_start=0.0):
    bm = bmesh.new(); rings = []; n = len(pts)
    for i, p in enumerate(pts):
        t = (pts[1] - pts[0]) if i == 0 else (pts[-1] - pts[-2]) if i == n - 1 else (pts[i + 1] - pts[i - 1])
        t = t.normalized(); side = t.cross(up)
        if side.length < 1e-4: side = t.cross(Vector((1, 0, 0)))
        side.normalize(); nrm = side.cross(t).normalized()
        ring = []
        for (u, v) in prof(i, i / (n - 1)):
            q = p + side * u + nrm * v
            if i == n - 1 and jag_end: q += t * R.uniform(-jag_end, jag_end)
            if i == 0 and jag_start: q += t * R.uniform(-jag_start, jag_start)
            ring.append(bm.verts.new(q))
        rings.append(ring)
    m = len(rings[0])
    for i in range(n - 1):
        for j in range(m):
            bm.faces.new((rings[i][j], rings[i][(j + 1) % m], rings[i + 1][(j + 1) % m], rings[i + 1][j]))
    if cap_start: bm.faces.new(rings[0])
    if cap_end: bm.faces.new(rings[-1][::-1])
    faces_outward(bm); return bm

def circ(r, m=14, wob=0.0, seed=0.0):
    def f(i, t):
        rr = r(t) if callable(r) else r
        out = []
        for k in range(m):
            a = 2 * math.pi * k / m
            q = rr * (1 + wob * fbm((math.cos(a), math.sin(a), t * 7 + seed), 1.7, 2))
            out.append((q * math.cos(a), q * math.sin(a)))
        return out
    return f
def rect(c, th):
    def f(i, t):
        cc = c(t) if callable(c) else c; tt = th(t) if callable(th) else th
        return [(-cc / 2, -tt / 2), (cc / 2, -tt / 2), (cc / 2, tt / 2), (-cc / 2, tt / 2)]
    return f

def tube(pts, r, mat, parent=None, m=8, cap=True, name="tube"):
    pts = [Vector(p) for p in pts]
    return add_obj(name, sweep(pts, circ(r, m), cap, cap), [mat], parent)

def box(bm, M, sx, sy, sz):
    vs = [bm.verts.new(M @ Vector((x * sx / 2, y * sy / 2, z * sz / 2))) for x in (-1, 1) for y in (-1, 1) for z in (-1, 1)]
    for q in ((0, 1, 3, 2), (4, 6, 7, 5), (0, 4, 5, 1), (2, 3, 7, 6), (0, 2, 6, 4), (1, 5, 7, 3)): bm.faces.new([vs[i] for i in q])

def poly_plate(pts2, M, mat, parent=None, bend=0.0, name="plate", seed=0.0):
    bm = bmesh.new(); c = Vector((sum(p[0] for p in pts2) / len(pts2), sum(p[1] for p in pts2) / len(pts2), 0))
    cv = bm.verts.new(M @ c); vs = []
    for (u, v) in pts2:
        z = bend * math.sin(u * 3.1 + seed) * math.cos(v * 2.3 + seed * 1.3)
        vs.append(bm.verts.new(M @ Vector((u, v, z))))
    for i in range(len(vs)): bm.faces.new((cv, vs[i], vs[(i + 1) % len(vs)]))
    faces_outward(bm)
    return add_obj(name, bm, [mat, M_IN, M_EDGE], parent, smooth=False, solid=0.012)

def jag_plate(w, h, M, mat, parent=None, bend=0.1, seed=0.0, n=9):
    pts = []
    for k in range(n):
        a = 2 * math.pi * k / n; r = R.uniform(0.55, 1.0)
        pts.append((math.cos(a) * w / 2 * r, math.sin(a) * h / 2 * r))
    return poly_plate(pts, M, mat, parent, bend, "plate", seed)

def rotm(rx=0, ry=0, rz=0): return Euler((rx, ry, rz), "XYZ").to_matrix().to_4x4()
def xf(loc, rot=(0, 0, 0)): return Matrix.Translation(Vector(loc)) @ rotm(*rot)

# ---------------------------------------------------------------- empties and ground shape
GY = bpy.data.objects.new("GY", None); sc.collection.objects.link(GY); GY.location = (GX, 0, 0); GY.rotation_euler = (0, 0, YAW)
ROOT = bpy.data.objects.new("ROOT", None); sc.collection.objects.link(ROOT); ROOT.parent = GY
ROOT.location = (0, 0, 0.16); ROOT.rotation_euler = (0.05, 0.09, 0)

def gz(wx, wy):                              # ground height in wreck coordinates (wreck slid along +x, nose first)
    cy = -0.15 + 0.35 * math.sin(wx * 0.33)
    d = wy - cy
    tr = 0.30 * ss((wx + 8) / 5.5) * (1 - ss((wx - 1.2) / 1.6)) * math.exp(-(d / 0.8) ** 2)
    bm_ = 0.12 * ss((wx + 8) / 4) * (1 - ss((wx - 1.5) / 1.5)) * math.exp(-((abs(d) - 1.35) / 0.55) ** 2)
    pile = 0.34 * math.exp(-(((wx - 3.0) / 1.5) ** 2 + ((wy - 0.2) / 1.8) ** 2)) + 0.22 * math.exp(-(((wx - 0.6) / 1.0) ** 2 + ((wy + 2.0) / 0.9) ** 2))
    return -tr + bm_ + pile + 0.05 * fbm((wx, wy, 0), 0.5, 3) + 0.018 * fbm((wx, wy, 1), 2.8, 2)
def w2g(x, y):                               # world -> wreck coordinates
    dx, dy = x - GX, y; c, s = math.cos(-YAW), math.sin(-YAW)
    return dx * c - dy * s, dx * s + dy * c

bm = bmesh.new(); NX, NY = 250, 140; X0, X1, Y0, Y1 = -9.0, 9.0, -3.0, 6.0
vg = []
for j in range(NY + 1):
    row = []
    for i in range(NX + 1):
        x = lerp(X0, X1, i / NX); y = lerp(Y0, Y1, j / NY); wx, wy = w2g(x, y)
        row.append(bm.verts.new((x, y, gz(wx, wy))))
    vg.append(row)
for j in range(NY):
    for i in range(NX): bm.faces.new((vg[j][i], vg[j][i + 1], vg[j + 1][i + 1], vg[j + 1][i]))
GROUND = add_obj("ground", bm, [M_DIRT])

# ---------------------------------------------------------------- fuselage
def fus_params(x):
    if x > 0.2: hw = 0.82 * math.sqrt(max(0.0, 1 - ((x - 0.2) / 2.3) ** 2))
    elif x > -1.0: hw = 0.82
    else: hw = lerp(0.82, 0.24, ss((-1.0 - x) / 1.0))
    zb = 0.32 + 0.62 * ss((x - 0.4) / 2.1) + 0.49 * ss((-0.8 - x) / 1.2)
    zt = 1.95 + 0.20 * ss((x + 1.6) / 0.4) * (1 - ss((x + 0.1) / 0.4))
    if x > 0.1: zt = lerp(1.95, 0.98, ss((x - 0.1) / 2.4) ** 0.8)
    if x < -1.2: zt = lerp(zt, 1.29, ss((-1.2 - x) / 0.8))
    return max(hw, 0.012), zb, max(zt, zb + 0.05)

NR, NA, EXP = 130, 76, 2.5
bm = bmesh.new(); rings = []
for i in range(NR):
    x = -2.0 + 4.48 * (i / (NR - 1)); hw, zb, zt = fus_params(x); zc, hh = (zb + zt) / 2, (zt - zb) / 2
    ring = []
    for k in range(NA):
        th = 2 * math.pi * k / NA; c, s = math.cos(th), math.sin(th)
        ring.append(bm.verts.new((x, hw * math.copysign(abs(c) ** (2 / EXP), c), zc + hh * math.copysign(abs(s) ** (2 / EXP), s))))
    rings.append(ring)
for i in range(NR - 1):
    for k in range(NA): bm.faces.new((rings[i][k], rings[i][(k + 1) % NA], rings[i + 1][(k + 1) % NA], rings[i + 1][k]))
bm.faces.new(rings[-1][::-1]); faces_outward(bm); bm.normal_update()
for v in bm.verts:                           # crash damage: dents, crushed nose, sagging roof
    p = v.co.copy(); n = v.normal
    v.co += n * (0.06 * fbm(p, 1.8) + 0.018 * fbm(p, 9, 2))
    cr = 0.42 * ss((p.x - 1.3) / 1.2)
    if cr > 0:
        v.co.x -= 0.34 * cr * (0.65 + 0.35 * fbm(p, 2.2)); v.co.z -= 0.25 * cr; v.co.y *= (1 - 0.22 * cr)
    if p.z > 1.8 and -1.1 < p.x < 0.3: v.co.z -= 0.16 * math.exp(-((p.x + 0.4) / 0.6) ** 2) * (1 - (p.y / 0.95) ** 2)
    if p.y < -0.5 and p.z < 1.0: v.co.y += 0.10 * fbm(p, 3.0)
bm.normal_update()
doomed, glass = [], []
for f in bm.faces:
    c = f.calc_center_median(); jag = 0.42 * fbm(c, 5.5, 3)
    door = c.y < -0.3 and (abs((c.x - 0.05) / 0.80) ** 4 + abs((c.z - 1.12) / 0.5) ** 4 + jag) < 1
    roof = c.z > 1.7 and (((c.x + 0.7) / 0.62) ** 2 + (c.y / 0.45) ** 2 + jag) < 1
    nose = c.y < -0.15 and (((c.x - 1.75) / 0.5) ** 2 + ((c.z - 0.62) / 0.28) ** 2 + jag) < 1
    rear = False
    if c.x > 0.85 and c.z > 1.22 and c.x < 2.3:                                   # windscreen and nose windows
        if (abs(((c.y + 10) * 2.7) % 1 - 0.5) > 0.43) or abs(c.z - 1.33) < 0.035: continue           # frames stay
        doomed.append(f)
        if fbm(c, 3.3) < 0.42 and R.random() > 0.08: glass.append(f)
    elif door or roof or nose or rear: doomed.append(f)
gb = bmesh.new()
for f in glass:
    vs = [gb.verts.new(v.co + v.normal * 0.004) for v in f.verts]; gb.faces.new(vs)
bmesh.ops.delete(bm, geom=doomed, context='FACES')
bmesh.ops.delete(bm, geom=[v for v in bm.verts if not v.link_faces], context='VERTS')
FUS = add_obj("fuselage", bm, [M_PAINT, M_IN, M_EDGE], ROOT, solid=0.035)
add_obj("glass", gb, [M_GLASS], ROOT)

# ---------------------------------------------------------------- cabin interior
bm = bmesh.new(); bmx = bmesh.new()
box(bm, xf((0.0, 0, 0.42)), 2.6, 1.3, 0.05)                                             # floor
for sy in (-0.40, 0.40):
    box(bm, xf((0.45, sy, 0.60), (0, 0, 0.08 * sy)), 0.5, 0.5, 0.14)                     # seat cushions
    box(bm, xf((0.18, sy, 0.98), (0, -0.25, 0)), 0.09, 0.5, 0.75)                        # seat backs
box(bm, xf((-0.85, 0, 0.62)), 0.5, 1.2, 0.14); box(bm, xf((-1.05, 0, 1.0), (0, -0.2, 0)), 0.09, 1.2, 0.7)   # rear bench
box(bm, xf((-1.3, 0, 1.0)), 0.05, 0.9, 0.9)                                             # bulkhead
box(bmx, xf((1.35, 0, 1.0), (0, 0.4, 0)), 0.5, 1.5, 0.3); box(bmx, xf((1.1, 0.0, 0.5), (0, 0, 0)), 0.4, 0.3, 0.3)   # dash and pedestal
add_obj("seats", bm, [M_CLOTH], ROOT, smooth=False); add_obj("dash", bmx, [M_IN], ROOT, smooth=False)

# ---------------------------------------------------------------- engine, gearbox, mast, rotor
for t in ((-1.05, 0.0, 1.98), (-0.55, 0.14, 2.0)):
    tp = Vector(t); add_obj("engine", sweep([tp, tp + Vector((0.8, 0.0, 0.0))], circ(0.23, 14), True, True), [M_ENGINE], ROOT)
HUB = Vector((-0.20, 0.06, 2.85))
tube([(-0.30, 0, 2.0), (-0.26, 0.03, 2.6), HUB], lambda t: 0.10 - 0.02 * t, M_ENGINE, ROOT, 12, True, "mast")
tube([(-0.30, 0, 2.0), (-0.30, 0, 2.45)], 0.19, M_ENGINE, ROOT, 16, True, "gearbox")
tube([HUB - Vector((0, 0, 0.1)), HUB + Vector((0, 0, 0.12))], 0.2, M_ENGINE, ROOT, 14, True, "hub")
tube([(-0.2, 0.15, 2.05), (0.05, 0.35, 2.5), (0.3, 0.38, 2.95), (0.0, 0.4, 3.25)], 0.06, M_EDGE, ROOT, 8, True, "exhaust")

def blade(az, length, snap, droop, rise=0.0, c0=0.44, name="blade"):
    pts = [HUB.copy()]; p = HUB.copy(); n = 34; a = math.radians(az)
    for i in range(1, n + 1):
        t = i / n; el = math.radians(rise * t - droop * ss((t - 0.12) / 0.7))
        p = p + Vector((math.cos(a) * math.cos(el), math.sin(a) * math.cos(el), math.sin(el))) * (length * snap / n); pts.append(p)
    bmb = sweep(pts, rect(lambda t: c0 * (1 - 0.15 * t), 0.045), True, True, jag_end=0.10)
    return add_obj(name, bmb, [M_BLADE], ROOT, smooth=False)
blade(24, 4.0, 0.72, 62, 3); blade(205, 4.2, 0.6, 38, 10); blade(-98, 4.2, 0.2, 60); blade(112, 4.2, 0.78, 55, 6)

# ---------------------------------------------------------------- tail boom (front part on the hull, torn off behind)
def boomr(t): return lerp(0.24, 0.14, t)
pa = [Vector(q) for q in ((-1.95, 0, 1.05), (-2.6, 0, 1.08), (-3.3, 0.03, 1.02), (-3.9, 0.06, 0.92), (-4.35, 0.10, 0.78))]
tube(pa, boomr, M_PAINT2, ROOT, 18, False, "boomA")
bmA = sweep(pa, circ(boomr, 18, 0.10), False, False, jag_end=0.10); faces_outward(bmA)
bpy.data.objects.remove(bpy.data.objects["boomA"])
add_obj("boomA", bmA, [M_PAINT2, M_IN, M_EDGE], ROOT, solid=0.025)
BPT = [Vector(q) for q in ((-5.0, 0.55, 0.50), (-5.6, 0.7, 0.34), (-6.3, 0.85, 0.24), (-7.0, 0.95, 0.20))]
bmB = sweep(BPT, circ(lambda t: lerp(0.14, 0.10, t), 18, 0.12, 4.0), False, True, jag_start=0.12)
add_obj("boomB", bmB, [M_PAINT2, M_IN, M_EDGE], GY, solid=0.022)
ex = (BPT[-1] - BPT[-2]).normalized(); ez0 = (Vector((0, 0, 1)) - ex * ex.z).normalized(); ey0 = ez0.cross(ex)
ez = ez0 * math.cos(1.2) + ey0 * math.sin(1.2); ey = ez.cross(ex)               # the fin lies over on its side
FM = Matrix(((ex.x, ez.x, ey.x, BPT[-1].x + 0.05), (ex.y, ez.y, ey.y, BPT[-1].y), (ex.z, ez.z, ey.z, BPT[-1].z + 0.05), (0, 0, 0, 1)))
poly_plate([(-0.9, 0.05), (0.05, 0.05), (0.12, 0.30), (-0.28, 1.15), (-0.66, 1.22), (-0.80, 0.6)], FM, M_PAINT2, GY, 0.05, "fin", 0.7)
RP = BPT[-1] + ez * 0.82 + ey * 0.13 - ex * 0.25
for az, ln in ((0.3, 0.62), (3.4, 0.25)):
    pr = [RP + (ex * math.cos(az) + ez * math.sin(az)) * (ln * i / 4) for i in range(5)]
    add_obj("trotor", sweep(pr, rect(0.1, 0.02), True, True, jag_end=0.03), [M_BLADE], GY, smooth=False)
tube([RP - ey * 0.06, RP + ey * 0.06], 0.045, M_ENGINE, GY, 8, True, "thub")
for c in (((-4.45, 0.10, 0.84), (-4.55, 0.18, 0.55), (-4.8, 0.40, 0.46), (-5.0, 0.55, 0.52)),
          ((-4.40, 0.04, 0.70), (-4.6, 0.02, 0.38), (-4.85, 0.22, 0.30)),
          ((-0.75, 0.2, 1.9), (-0.95, 0.35, 1.45), (-1.15, 0.4, 1.05)), ((-0.6, -0.1, 1.95), (-0.55, -0.3, 1.5), (-0.7, -0.35, 1.1))):
    tube(c, 0.011, M_CABLE, ROOT if c[0][0] > -2 else GY, 6, False, "cable")

# ---------------------------------------------------------------- skids
def skid(pts, mat=M_EDGE):
    tube(pts, 0.045, mat, ROOT, 8, True, "skid")
tube([(-1.5, 0.85, 0.06), (1.6, 0.85, 0.06), (2.0, 0.85, 0.2), (2.15, 0.85, 0.4)], 0.045, M_EDGE, ROOT, 8, True, "skidfar")
for sx_ in (-0.7, 1.0): tube([(sx_, 0.85, 0.06), (sx_ + 0.08, 0.6, 0.5)], 0.035, M_EDGE, ROOT, 8, True, "strut")
tube([(-1.5, -0.85, 0.06), (-0.3, -0.9, 0.0), (0.4, -1.2, -0.06), (1.5, -1.75, -0.08), (2.1, -1.95, 0.08)], 0.045, M_EDGE, ROOT, 8, True, "skidnear")
tube([(-0.7, -0.85, 0.04), (-0.55, -0.6, 0.48)], 0.035, M_EDGE, ROOT, 8, True, "strutn")
tube([(0.9, -1.5, 0.06), (1.35, -2.15, 0.1)], 0.035, M_EDGE, GY, 8, True, "strutb")

# ---------------------------------------------------------------- torn spars, flaps, the door on the ground, debris
for q in (((-0.2, 0.3, 2.0), (0.1, 0.35, 2.4), (0.3, 0.5, 2.6)), ((-1.1, -0.35, 2.0), (-1.2, -0.6, 2.35), (-1.0, -0.8, 2.5)),
          ((0.75, -0.9, 1.7), (0.85, -1.05, 1.95), (1.0, -1.05, 2.15)), ((-1.05, 0.5, 2.0), (-1.35, 0.55, 2.2))):
    tube(q, 0.022, M_EDGE, ROOT, 6, True, "spar")
jag_plate(0.8, 0.55, xf((-1.35, -0.45, 2.15), (0.6, 0.45, 0.3)), M_PAINT, ROOT, 0.06, 1.0)           # peeled roof panel
jag_plate(0.9, 0.6, xf((0.95, 0.3, 2.0), (-0.5, -0.5, 0.2)), M_PAINT, ROOT, 0.05, 2.0)             # cowling flap
jag_plate(0.7, 0.5, xf((3.0, -0.9, gz(3.0, -0.9) + 0.12), (0.35, -0.3, 0.8)), M_PAINT, GY, 0.05, 3.0)
rr = random.Random(5)
for k in range(26):
    wx = rr.uniform(-6.2, 5.0); wy = rr.uniform(-3.0, 2.8)
    if abs(wx - 0.6) < 1.6 and abs(wy) < 1.2: continue
    if wx < -4.5 and abs(wy - 0.8) < 1.0: continue
    g = gz(wx, wy); s = rr.uniform(0.18, 0.7)
    if rr.random() < 0.3:
        a = rr.uniform(0, 6.28); pa_ = Vector((wx, wy, g + 0.03)); dv = Vector((math.cos(a), math.sin(a), 0.0)) * rr.uniform(0.4, 1.0)
        add_obj("frag", sweep([pa_, pa_ + dv], rect(0.3, 0.04), True, True, jag_end=0.08), [M_BLADE], GY, smooth=False)
    else:
        jag_plate(s, s * rr.uniform(0.5, 1.0), xf((wx, wy, g + 0.02), (rr.uniform(-0.25, 0.25), rr.uniform(-0.25, 0.25), rr.uniform(0, 6.28))),
                  M_PAINT if rr.random() < 0.7 else M_EDGE, GY, 0.04, rr.uniform(0, 9))

# ---------------------------------------------------------------- 1.21: more detail
M_TIP = flat_mat("tip", (0.55, 0.36, 0.03), 0.6)
# engine cowling over the rear engines, with intake lips and exhaust ring
cp = [Vector((-1.45, 0.02, 1.93)), Vector((-1.15, 0.03, 2.10)), Vector((-0.75, 0.04, 2.15)), Vector((-0.45, 0.04, 2.08))]
add_obj("cowl", sweep(cp, circ(lambda t: 0.20 + 0.20 * math.sin(math.pi * (0.15 + 0.6 * t)), 24, 0.04, 2.0), True, False, jag_end=0.06),
        [M_PAINT2, M_IN, M_EDGE], ROOT, solid=0.02)
for sy in (-0.27, 0.27):
    tube([(-0.62, sy, 2.14), (-0.36, sy, 2.14)], 0.13, M_EDGE, ROOT, 18, False, "intake")
    tube([(-0.60, sy, 2.14), (-0.50, sy, 2.14)], 0.09, M_CABLE, ROOT, 14, True, "intakein")
tube([(-1.40, 0.0, 1.96), (-1.75, 0.0, 2.02)], 0.14, M_EDGE, ROOT, 18, False, "nozzle")
# horizontal stabilisers on the boom
for sd, ln in ((-1, 0.95), (1, 0.55)):
    poly_plate([(-0.20, 0.0), (0.20, 0.0), (0.10, ln), (-0.14, ln)], xf((-3.35, 0.0, 1.03), (0 if sd > 0 else math.pi, 0, 0)), M_PAINT2, ROOT, 0.02, "stab", sd)
# cabin door frame, and the sliding door torn off its rail, leaning against the hull
for q in (((-0.78, -0.86, 1.66), (0.90, -0.86, 1.66)), ((-0.78, -0.86, 0.56), (0.90, -0.84, 0.56)), ((-0.78, -0.86, 0.56), (-0.78, -0.86, 1.66)), ((0.90, -0.84, 0.56), (0.86, -0.82, 1.62))):
    tube(q, 0.030, M_PAINT2, ROOT, 8, True, "frame")
DM = xf((-1.22, -1.14, 0.70), (math.radians(78), 0, 0.12)) @ rotm(0, 0, 0.16)
for quad in (((-0.45, -0.62), (0.45, -0.62), (0.45, 0.02), (-0.45, 0.02)), ((-0.45, 0.02), (-0.34, 0.02), (-0.34, 0.52), (-0.45, 0.60)),
             ((0.34, 0.02), (0.45, 0.02), (0.45, 0.45), (0.34, 0.52)), ((-0.34, 0.50), (0.34, 0.50), (0.45, 0.62), (-0.45, 0.60))):
    poly_plate(list(quad), DM, M_PAINT, GY, 0.015, "door", 2.0)
# rotor head links and painted blade tips
for a in (24, 114, 204, 294):
    d = Vector((math.cos(math.radians(a)), math.sin(math.radians(a)), 0))
    tube([HUB, HUB + d * 0.55], 0.04, M_EDGE, ROOT, 8, True, "grip")
    tube([HUB + d * 0.35, HUB + d * 0.25 - Vector((0, 0, 0.42))], 0.018, M_EDGE, ROOT, 6, True, "link")
for ob in [o for o in sc.collection.objects if o.name.startswith("blade")]:
    ob.data.materials.append(M_TIP)
    far = max((v.co - HUB).length for v in ob.data.vertices)
    for f in ob.data.polygons:
        if (f.center - HUB).length > far - 0.45: f.material_index = 1
# windscreen posts over the nose, so the cockpit reads as glazing
def noseq(x, a):
    hw, zb_, zt = fus_params(x); zc, hh = (zb_ + zt) / 2, (zt - zb_) / 2
    c, s = math.cos(a), math.sin(a)
    p = Vector((x, hw * math.copysign(abs(c) ** (2 / EXP), c), zc + hh * math.copysign(abs(s) ** (2 / EXP), s)))
    cr = 0.42 * ss((x - 1.3) / 1.2); p.x -= 0.23 * cr; p.z -= 0.25 * cr; p.y *= 1 - 0.22 * cr
    return p
for a in (math.pi * 0.5, math.pi * 0.78, math.pi * 1.0, math.pi * 1.13):
    tube([noseq(0.9 + 0.29 * i, a) for i in range(6)], 0.028, M_PAINT2, ROOT, 8, True, "post")
for x in (0.92, 1.62):
    tube([noseq(x, math.pi * (0.45 + 0.1 * i)) for i in range(9)], 0.028, M_PAINT2, ROOT, 8, True, "bow")

# nose antenna and landing light
tube([(1.55, 0.0, 1.55), (1.75, 0.0, 1.95)], 0.012, M_CABLE, ROOT, 6, True, "antenna")
tube([(1.55, -0.30, 0.52), (1.66, -0.34, 0.47)], 0.09, M_EDGE, ROOT, 14, True, "lamp")

# ---------------------------------------------------------------- lights, camera
def point(name, loc, power, size=0.35, col=(1.0, 0.36, 0.07), parent=ROOT):
    d = bpy.data.lights.new(name, 'POINT'); d.color = col; d.energy = power; d.shadow_soft_size = size
    ob = bpy.data.objects.new(name, d); sc.collection.objects.link(ob); ob.parent = parent; ob.location = loc; return ob
FIRES = [point("cabin", (-0.1, 0.25, 0.6), 260, 0.25), point("engine", (-0.7, 0.0, 2.85), 300, 0.4),
         point("fuel", (1.9, -0.9, 0.25), 520, 0.45, parent=GY), point("tail", (-4.9, 0.5, 0.45), 240, 0.25, parent=GY),
         point("ground", (0.2, -1.7, 0.2), 200, 0.5, parent=GY)]
moon = bpy.data.lights.new("moon", 'SUN'); moon.energy = 2.6; moon.color = (0.52, 0.64, 1.0); moon.angle = 0.04
mo = bpy.data.objects.new("moon", moon); sc.collection.objects.link(mo); mo.rotation_euler = Vector((-0.55, -0.40, -0.70)).to_track_quat('-Z', 'Y').to_euler()
w = bpy.data.worlds.new("w"); w.use_nodes = True; bg = w.node_tree.nodes["Background"]
bg.inputs[0].default_value = (0.035, 0.045, 0.085, 1); bg.inputs[1].default_value = 1.0; sc.world = w

cd = bpy.data.cameras.new("cam"); cd.lens = 24.75; cd.sensor_width = 36; cd.sensor_fit = 'HORIZONTAL'; cd.clip_start = 0.1; cd.clip_end = 200
cam = bpy.data.objects.new("cam", cd); sc.collection.objects.link(cam); cam.location = (0, -9 / BIG, 1.6 / BIG); cam.rotation_euler = (math.radians(90), 0, 0); sc.camera = cam
sc.render.resolution_x = int(CW * SCALE); sc.render.resolution_y = int(CH * SCALE); sc.render.resolution_percentage = 100
def row_of(p):
    bpy.context.view_layer.update(); co = world_to_camera_view(sc, cam, Vector(p)); return (1 - co.y) * CH, co.x * CW
cd.shift_y = 0.0; r0 = row_of((0, 0, 0))[0]; cd.shift_y = 0.05; r1 = row_of((0, 0, 0))[0]
cd.shift_y = (GROUND_ROW - r0) / (r1 - r0) * 0.05

sc.render.engine = 'CYCLES'; sc.cycles.device = 'CPU'; sc.cycles.samples = SAMP; sc.cycles.use_adaptive_sampling = True
sc.cycles.sample_clamp_indirect = 3.0; sc.cycles.max_bounces = 6; sc.render.film_transparent = True
sc.view_settings.view_transform = 'Standard'; sc.view_settings.look = 'None'
sc.cycles.use_denoising = False                  # this Blender build has no denoiser: use SCALE 2 and enough samples
sc.render.image_settings.file_format = 'PNG'; sc.render.image_settings.color_mode = 'RGBA'; sc.render.image_settings.color_depth = '8'

emit = {"cabin": (0.1, -0.95, 1.1), "engine": (-0.7, 0.0, 2.45), "fuel": (1.9, -0.9, 0.2), "tail": (-4.8, 0.5, 0.5), "roof": (-1.0, -0.1, 2.1)}
with open(os.path.join(OUT, "emit.txt"), "w") as f:
    f.write("ground_row %d\n" % GROUND_ROW)
    for k, (ex_, ey_, ez_) in emit.items():
        p = GY.matrix_world @ (ROOT.matrix_local @ Vector((ex_, ey_, ez_)) if k in ("cabin", "engine", "roof") else Vector((ex_, ey_, ez_)))
        r, c = row_of(p); f.write("%s %d %d\n" % (k, round(c), round(r)))
for name, on in (("fire", True), ("cold", False)):
    if WHICH not in (name, "both"): continue
    for L in FIRES: L.hide_render = not on
    for e in EMBER: e.inputs[1].default_value = 0.8 if on else 0.0
    sc.render.filepath = os.path.join(OUT, "heli_%s.png" % name)
    bpy.ops.render.render(write_still=True); print("rendered", sc.render.filepath)
