# Stone caskets and wooden coffins (original procedural models). Used by rise_render.py (as the casket the zombie lies in)
# and by coffin_blender.py. Local frame: long axis y (head end +y), width x, ground z = 0. Metres.
import bpy, bmesh, random
from math import radians
from mathutils import Vector, Matrix, noise

def _mat(name, base, moss, scale, grain):
    m = bpy.data.materials.get(name)
    if m: return m
    m = bpy.data.materials.new(name); m.use_nodes = True
    nt = m.node_tree; b = nt.nodes['Principled BSDF']; b.inputs['Roughness'].default_value = .85
    tc = nt.nodes.new('ShaderNodeTexCoord'); mp = nt.nodes.new('ShaderNodeMapping'); mp.inputs['Scale'].default_value = grain
    nt.links.new(tc.outputs['Object'], mp.inputs['Vector'])
    def nz(s):
        n = nt.nodes.new('ShaderNodeTexNoise'); n.inputs['Scale'].default_value = s; n.inputs['Detail'].default_value = 5
        nt.links.new(mp.outputs['Vector'], n.inputs['Vector']); return n
    def ramp(n, a, b_, c0, c1):
        r = nt.nodes.new('ShaderNodeValToRGB'); e = r.color_ramp.elements
        e[0].position, e[1].position = a, b_; e[0].color, e[1].color = (*c0, 1), (*c1, 1)
        nt.links.new(n.outputs['Fac'], r.inputs['Fac']); return r
    col = ramp(nz(scale), .35, .68, tuple(v * .45 for v in base), tuple(v * 1.35 for v in base))
    mk = ramp(nz(scale * .55), .50, .62, (0, 0, 0), (1, 1, 1))
    mix = nt.nodes.new('ShaderNodeMixRGB'); mix.inputs['Color2'].default_value = (*moss, 1)
    nt.links.new(col.outputs['Color'], mix.inputs['Color1']); nt.links.new(mk.outputs['Color'], mix.inputs['Fac'])
    nt.links.new(mix.outputs['Color'], b.inputs['Base Color'])
    bu = nt.nodes.new('ShaderNodeBump'); bu.inputs['Strength'].default_value = .7; bu.inputs['Distance'].default_value = .03
    nt.links.new(nz(scale * 3).outputs['Fac'], bu.inputs['Height']); nt.links.new(bu.outputs['Normal'], b.inputs['Normal'])
    return m

def stone(): return _mat('cstone', (.11, .118, .132), (.026, .044, .018), 4.0, (1, 1, 1))
def stone_in(): return _mat('cstonein', (.035, .037, .040), (.015, .022, .010), 4.0, (1, 1, 1))
def wood(): return _mat('cwood', (.085, .048, .024), (.030, .045, .018), 3.0, (6, .7, 6))
def wood_in(): return _mat('cwoodin', (.028, .016, .010), (.012, .012, .006), 3.0, (6, .7, 6))
def iron(): return _mat('ciron', (.030, .030, .034), (.050, .022, .010), 9.0, (1, 1, 1))

def mesh(M, verts, faces, mat, bevel=.015):
    me = bpy.data.meshes.new('c'); me.from_pydata([M @ Vector(v) for v in verts], [], faces)
    ob = bpy.data.objects.new('coffin', me); bpy.context.scene.collection.objects.link(ob); me.materials.append(mat)
    bm = bmesh.new(); bm.from_mesh(me); bmesh.ops.recalc_face_normals(bm, faces=bm.faces); bm.to_mesh(me); bm.free()
    if bevel:
        md = ob.modifiers.new('b', 'BEVEL'); md.width = bevel; md.segments = 2
    return ob

def prism(M, outline, z0, z1, mat, bevel=.015):
    n = len(outline)
    v = [(x, y, z0) for x, y in outline] + [(x, y, z1) for x, y in outline]
    f = [list(range(n))[::-1], [n + i for i in range(n)]] + [[i, (i + 1) % n, n + (i + 1) % n, n + i] for i in range(n)]
    return mesh(M, v, f, mat, bevel)

def block(M, x0, x1, y0, y1, z0, z1, mat, bevel=.015):
    return prism(M, [(x0, y0), (x1, y0), (x1, y1), (x0, y1)], z0, z1, mat, bevel)

def outline(wooden, grow=0.0):
    if wooden:       # six sides: narrow foot, wide shoulders
        return [(-.24 - grow, -1.10 - grow), (.24 + grow, -1.10 - grow), (.47 + grow, .52), (.31 + grow, 1.12 + grow),
                (-.31 - grow, 1.12 + grow), (-.47 - grow, .52)]
    return [(-.46 - grow, -1.12 - grow), (.46 + grow, -1.12 - grow), (.46 + grow, 1.14 + grow), (-.46 - grow, 1.14 + grow)]

def lid(M, wooden):
    o = outline(wooden, .03)
    mat = wood() if wooden else stone()
    prism(M, o, 0, .07, mat)
    prism(M, [(x * .72, y * .86) for x, y in o], .07, .12, mat)
    block(M, -.035, .035, -.55, .60, .12, .145, iron() if wooden else stone(), .006)      # raised cross
    block(M, -.22, .22, .22, .30, .121, .146, iron() if wooden else stone(), .006)

def box(M, wooden, H=.40, closed=False):
    o = outline(wooden); n = len(o)
    mat, inner = (wood(), wood_in()) if wooden else (stone(), stone_in())
    t = .06 if wooden else .09
    inn = [(x - t * (1 if x > 0 else -1), y - t * (1 if y > .9 else -1 if y < -.9 else 0)) for x, y in o]
    prism(M, o, 0, .10, mat)                                        # floor
    prism(M, inn, .10, .112, inner, 0)                              # dark lining
    for i in range(n):                                              # walls
        j = (i + 1) % n
        prism(M, [o[i], o[j], inn[j], inn[i]], .10, H, mat)
    if not wooden:                                                  # moulded foot and carved foot-end panel
        prism(M, outline(False, .06), -.02, .09, mat, .02)
        block(M, -.25, .25, -1.14, -1.11, .15, H - .09, inner)
        for sx in (-1, 1):
            for y in (-.55, .15, .85): block(M, sx * .455, sx * .475, y - .25, y + .25, .16, H - .09, mat)
    else:
        for sx in (-1, 1):
            for y in (-.5, .45): block(M, sx * .34, sx * .47, y - .08, y + .08, .20, .25, iron(), .01)
    if closed: lid(M @ Matrix.Translation((0, 0, H)), wooden)

def rubble(M, seed, n=14, spread=(.6, 1.3)):
    r = random.Random(seed)
    for i in range(n):
        side = r.choice((-1, 1))
        x, y = side * r.uniform(.48, spread[0] + .2), r.uniform(-spread[1], spread[1])
        s = r.uniform(.035, .11)
        T = M @ Matrix.Translation((x, y, s * .35)) @ Matrix.Rotation(r.uniform(0, 3), 4, 'Z') @ Matrix.Rotation(r.uniform(-.4, .4), 4, 'X')
        block(T, -s, s, -s * .7, s * .7, -s * .5, s * .5, stone(), s * .25)

def tilt(a):      # raises the head end about the foot end
    return Matrix.Translation((0, -1.12, 0)) @ Matrix.Rotation(radians(a), 4, 'X') @ Matrix.Translation((0, 1.12, 0))

CASKET_TILT, CASKET_H = 7.0, .36

def casket(yaw):
    """The casket a zombie lies in: stone, head end raised on rubble, lid thrown off behind it."""
    R = Matrix.Rotation(radians(yaw), 4, 'Z')
    box(R @ tilt(CASKET_TILT), False, CASKET_H)
    block(R, -.40, .40, .55, 1.05, -.02, .20, stone(), .05)
    lid(R @ Matrix.Translation((.80, .15, .02)) @ Matrix.Rotation(radians(36), 4, 'Y') @ Matrix.Translation((0, 0, .12)), False)
    rubble(R, 5)
