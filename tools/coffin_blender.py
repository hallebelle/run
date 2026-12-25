# Renders the scenery coffins and the two empty riser caskets.   blender -b -P tools/coffin_blender.py -- OUTDIR
import bpy, sys, os, json
from math import radians
from mathutils import Matrix
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import coffin_model as C
from rise_stage import stage, shoot
OUT = sys.argv[sys.argv.index('--') + 1]; os.makedirs(OUT, exist_ok=True)
T = Matrix.Translation
def R(a, ax='Z'): return Matrix.Rotation(radians(a), 4, ax)

def props():
    def closed(wood, yaw):
        def f(): C.box(R(yaw), wood, closed=True); C.rubble(R(yaw), yaw)
        return f
    def askew():                          # lid pushed half off
        C.box(R(72), False); C.lid(R(72) @ T((.28, -.05, .40)) @ R(13) @ R(9, 'Y'), False); C.rubble(R(72), 3)
    def open_stone():
        C.box(R(-40), False); C.lid(R(-40) @ T((.78, 0, .02)) @ R(42, 'Y') @ T((0, 0, .1)), False); C.rubble(R(-40), 8)
    def open_wood():
        C.box(R(52), True); C.lid(R(52) @ T((-1.0, -.1, .02)) @ R(14), True); C.rubble(R(52), 9)
    def sunk(wood, yaw, pitch, roll):
        def f(): C.box(R(yaw) @ T((0, 0, -.14)) @ C.tilt(pitch) @ R(roll, 'Y'), wood, closed=True); C.rubble(R(yaw), 11, 18)
        return f
    def upright():                        # stood on its foot, leaning back, open
        M = R(-18) @ T((0, -.1, .02)) @ R(-12, 'X') @ T((0, .06, 1.10)) @ R(90, 'X')
        C.box(M, True); C.lid(M @ T((.62, -.05, .02)) @ R(-24, 'Y'), True); C.rubble(Matrix(), 12, 10, (.5, .5))
    def stacked():
        C.box(R(78), True, closed=True); C.box(T((.05, .1, .50)) @ R(32) @ R(5, 'Y'), True, closed=True); C.rubble(R(78), 13)
    return [closed(False, 22), closed(False, 66), askew, open_stone, closed(True, 14), closed(True, -78), open_wood,
            sunk(True, 40, 16, 14), sunk(False, -30, -9, -16), upright, stacked, closed(True, 46)]

for i, f in enumerate([lambda: C.casket(35), lambda: C.casket(65)] + props()):
    stage(); f(); shoot(os.path.join(OUT, 'c%02d' % i), samples=16)
