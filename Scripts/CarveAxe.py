"""Model the forge watch's bearded hand axe, in centimetres."""

from math import cos, sin, tau
from pathlib import Path
import sys

from mathutils import Matrix

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import export, lozenge, parts, prism, solid  # noqa: E402


def haft(rows, material):
    n = 12
    vertices = [
        (rx * cos(i * tau / n), y + ry * sin(i * tau / n), z)
        for z, y, rx, ry in rows
        for i in range(n)
    ]
    cap = (len(rows) - 1) * n
    faces = [list(range(n)), list(range(cap, cap + n))]
    for a in range(0, cap, n):
        for i in range(n):
            p, q = a + i, a + (i + 1) % n
            faces.append([p, q, q + n, p + n])
    solid(vertices, faces, material, 0.09, 38)


def axe():
    # Oval ash haft with a flared heel, leather binding and bronze end rings.
    haft(
        [
            (-13, -1, 1.6, 2.7),
            (-11, -1, 1.8, 2.8),
            (-8, 0, 1.5, 2.2),
            (7, 0, 1.5, 2.2),
            (18, 1.2, 1.4, 2.0),
            (32, 0, 1.6, 2.3),
            (41, 0, 1.6, 2.1),
        ],
        "Oak",
    )
    for z in range(-8, 8, 2):
        haft([(z, 0, 1.61, 2.32), (z + 1.65, 0, 1.67, 2.4)], "Hide")
    for z in [-9, 8, 30, 33]:
        haft([(z, 0, 1.82, 2.55), (z + 1.05, 0, 1.82, 2.55)], "Bronze")

    # A deep crescent edge and stepped beard flank the reinforced eye.
    prism(
        0,
        3.4,
        [
            (-13, 41),
            (-8, 39),
            (-2, 39.8),
            (5.3, 40),
            (5.3, 35),
            (0, 34),
            (-4.8, 34.2),
            (-7.2, 31),
            (-7, 27.7),
            (-10.8, 24.8),
            (-13.1, 24.2),
            (-15.5, 29.1),
            (-16.4, 34.4),
            (-15.7, 38.9),
        ],
        "Iron",
        0.3,
        28,
    )
    # Polished cutting bevel narrows to an edge, visible on both faces.
    rim = [(-13, 41), (-15.7, 38.9), (-16.4, 34.4), (-15.5, 29.1), (-13.1, 24.2)]
    edge = [(-15.1, 42.4), (-17.7, 39.4), (-18.6, 34.5), (-17.4, 28.5), (-13.1, 21.7)]
    for side in [-1, 1]:
        vertices = [(side * 1.65, y, z) for y, z in rim] + [(0, y, z) for y, z in edge]
        solid(vertices, [(i, i + 1, i + 6, i + 5) for i in range(4)], "Silver", 0, 28)
        lozenge(side * 1.7, -5.2, 36.7, 2, 1.4, 0.35, "Bronze")


axe()
export("HeldAxe")
axe()
# Lay the broad face on the bench, haft running along the width of the rack.
rack_pose = Matrix.Rotation(tau / 4, 4, "Y")
for part in parts:
    part.data.transform(rack_pose)
    for vertex in part.data.vertices:
        vertex.co.z += 0.026
export("HandAxe")
