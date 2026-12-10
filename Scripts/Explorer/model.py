"""Build the original seated traveller in centimetres. Run in Blender background mode."""

import math as m
import random
from pathlib import Path

import bpy
from mathutils import Vector

rng = random.Random(81)
out = Path(__file__).resolve().parents[2] / "Saved"
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.scene.unit_settings.scale_length = 0.01
verts, faces, colors = [], [], []
wool, fold, trim = "344b50", "263337", "b58c52"
hide, dark, linen = "643d29", "302423", "c8b694"
skin, hair = "ad7052", "542f21"


def surface(rings, color, caps=True):
    n = len(rings[0])
    start = len(verts)
    for row in rings:
        for p in row:
            verts.append(p)
            k = rng.uniform(0.82, 1.13)
            colors.append(
                tuple((int(color[i : i + 2], 16) / 255) ** 2.2 * k for i in (0, 2, 4))
                + (1.0,)
            )
    for j in range(len(rings) - 1):
        for i in range(n):
            a, b = start + j * n + i, start + j * n + (i + 1) % n
            faces.append((a, b, b + n, a + n))
    if caps:
        faces.extend(
            [
                tuple(reversed(range(start, start + n))),
                tuple(range(len(verts) - n, len(verts))),
            ]
        )


def tube(points, radii, color, n=14, ripple=0):
    path = list(map(Vector, points))
    rings = []
    axis = None
    for j, (p, r) in enumerate(zip(path, radii)):
        d = (path[min(j + 1, len(path) - 1)] - path[max(j - 1, 0)]).normalized()
        if axis is None:
            axis = Vector((1, 0, 0)) if abs(d.x) < 0.9 else Vector((0, 1, 0))
        side = d.cross(axis).normalized()
        axis = side.cross(d)
        a, b = r if isinstance(r, tuple) else (r, r)
        row = []
        for i in range(n):
            t = m.tau * i / n
            f = 1 + ripple * (m.sin(7 * t + j * 0.3) + 0.45 * m.sin(13 * t - j * 0.4))
            row.append(p + f * (a * m.cos(t) * axis + b * m.sin(t) * side))
        rings.append(row)
    surface(rings, color)


def line(path, r, c):
    tube(path, [r] * len(path), c, 8)


def oval(p, scale, c):
    x, y, z = p
    a, b, h = scale
    angles = [m.pi * (i / 20 - 0.5) * 0.999 for i in range(21)]
    tube(
        [(x, y, z + h * m.sin(t)) for t in angles],
        [(a * m.cos(t), b * m.cos(t)) for t in angles],
        c,
        32,
    )


def box(x, y, z, a, b, h, c):
    surface(
        [
            [
                (x + i * a, y + j * b, z + k * h)
                for i, j in [(-1, -1), (1, -1), (1, 1), (-1, 1)]
            ]
            for k in (-1, 1)
        ],
        c,
    )


def export(name):
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    uv = mesh.uv_layers.new(name="Grain")
    for face in mesh.polygons:
        axis = max(range(3), key=lambda i: abs(face.normal[i]))
        for loop in face.loop_indices:
            p = mesh.vertices[mesh.loops[loop].vertex_index].co
            uv.data[loop].uv = (p[(axis + 1) % 3] / 18, p[(axis + 2) % 3] / 18)
    attr = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
    for slot, col in zip(attr.data, colors):
        slot.color = col
    for poly in mesh.polygons:
        poly.use_smooth = len(poly.vertices) == 4
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.export_scene.fbx(
        filepath=str(out / (name + ".fbx")),
        use_selection=True,
        colors_type="SRGB",
        mesh_smooth_type="FACE",
        add_leaf_bones=False,
    )
    verts.clear()
    colors.clear()
    faces.clear()


# Timber seat, staggered legs, turned boot cuffs and crossed bindings.
for i in range(5):
    box(0, 4, 4 + i * 8, 23, 19, 3.9, ["503626", "604330", "473224"][i % 3])
for s in [-1, 1]:
    box(19 * s, 4, 20, 2, 20, 20, dark)
    for z in [4, 36]:
        oval((19 * s, -16, z), (0.7, 0.35, 0.7), trim)
    x = 17 * s
    y = -40 + 9 * s
    tube(
        [(x, y, 43), (x * 0.97, -30, 48), (12 * s, -13, 49), (9 * s, 4, 49)],
        [8, 10, 11, 12],
        fold,
        36,
        0.045,
    )
    oval((x, y, 44), (9, 9, 9), fold)
    tube(
        [(x, y, z) for z in [7, 12, 15, 19, 25, 31, 34, 38, 43]],
        [6, 6.7, 6, 7, 7.3, 8, 8.5, 8, 8],
        dark,
        36,
        0.045,
    )
    tube([(x, y, z) for z in [27, 32, 35, 36]], [8, 8.6, 9.4, 8.1], hide, 40, 0.025)
    for direction in [-1, 1]:
        line(
            [
                (x + 7.8 * m.cos(t), y + 7.8 * m.sin(t), 14 + 15 * i / 80)
                for i in range(81)
                for t in [direction * m.tau * i / 40]
            ],
            0.6,
            "986847",
        )
    oval((x, y - 6, 3), (6.7, 14, 2.8), dark)
    oval((x, y - 6, 6), (6.5, 13.8, 5), hide)
    oval((x, y, 9), (6, 8, 7), hide)
export("Seat")

# Tunic, belt, layered travelling mantle and embroidered edge.
tube(
    [
        (0, 0, 41),
        (0, 0, 48),
        (0, -1, 58),
        (0, -2, 65),
        (0, -3, 75),
        (0, -4, 86),
        (0, -5, 96),
    ],
    [(20, 15), (23, 16), (19, 14), (17, 14), (20, 16), (23, 16), (12, 10)],
    wool,
    72,
    0.055,
)
tube([(0, -1, z) for z in (56, 62)], [(20, 16)] * 2, hide, 48)
box(0, -17, 59, 3, 0.5, 2.5, trim)
box(0, -17.6, 59, 2.3, 0.5, 1.8, dark)
for s in [-1, 1]:
    tube(
        [(23 * s, -5, 67), (24 * s, -3, 72), (23 * s, -4, 81), (18 * s, -4, 89)],
        [7, 8, 8.5, 9],
        wool,
        36,
        0.06,
    )
# Injured arm wrapped across the ribs. The other hand supports the wrist.
tube([(-24, -6, 68), (-20, -15, 66), (-15, -21, 67)], [7, 7, 6], wool, 36, 0.035)
wrap = []
for i in range(97):
    x = -18 + i * 0.28125
    y = -22 + max(0, -x - 10) * 0.32
    z = 69 + x * 0.18
    r = 5.3 - x * 0.065 + 0.075 * m.sin(i * m.pi / 4 + 0.6 * m.sin(i * 0.2))
    wrap.append(
        [
            (x + 0.32 * m.sin(t), y + r * m.cos(t), z + r * m.sin(t))
            for t in [m.tau * j / 40 for j in range(40)]
        ]
    )
# Dye the actual folds, with a dark centre and an irregular absorbed edge.
first = len(verts)
surface(wrap, linen)
for index in range(first, len(verts)):
    x, y, z = verts[index]
    distance = ((x + 9) / 5) ** 2 + ((z - 69) / 3.8) ** 2 + ((y + 27) / 4) ** 2
    soak = max(0, min(1, 1.5 - distance + rng.uniform(-0.35, 0.35)))
    red, green, blue, _ = colors[index]
    colors[index] = (
        red * (1 - 0.8 * soak),
        green * (1 - 0.97 * soak),
        blue * (1 - 0.96 * soak),
        1,
    )
tube(
    [(24, -6, 69), (22, -13, 63), (15, -21, 62), (6, -24, 63)],
    [7, 7, 6, 4.5],
    hide,
    36,
    0.025,
)
for s, x, z in [(1, 10, 71), (-1, 4, 63)]:
    oval((x, -23, z), (6, 3.7, 4.3), dark)
    for j in range(4):
        line(
            [
                (x, -25, z + j * 1.6 - 2),
                (x + 5 * s, -26, z + j * 1.6 - 2),
                (x + 7 * s, -24, z + j * 1.6 - 2),
            ],
            0.9,
            hide,
        )
    line([(x, -25, z + 2), (x + s * 2, -26, z + 5)], 1.5, hide)
for i in range(3):
    z = 79 + i * 4
    a = 32 - i * 3
    tube(
        [(0, -4, z), (0, -4, z + 3), (0, -4, 98)],
        [(a, 21 - i), (a - 0.5, 21 - i), (12, 12)],
        ["253639", "364e51", "42595a"][i],
        72,
        0.039,
    )
    if i == 0:
        line(
            [
                ((a + 0.6) * m.cos(t), -4 + 21.6 * m.sin(t), z + 0.6 * m.sin(6 * t))
                for t in [m.tau * j / 120 for j in range(121)]
            ],
            0.48,
            trim,
        )
oval((0, -26, 84), (3.5, 1, 3.5), trim)
oval((0, -27, 84), (2.6, 0.5, 2.6), dark)
line(
    [
        (-1.6, -27.6, 84),
        (0, -27.6, 86),
        (1.6, -27.6, 84),
        (0, -27.6, 82),
        (-1.6, -27.6, 84),
    ],
    0.24,
    trim,
)
export("Mantle")

# Recessed hood opening, folded inner lining and stitched rim.
hood = []
for y, a, b in [
    (10, 2, 3),
    (8, 9, 10),
    (3, 14, 16),
    (-5, 15, 18),
    (-13, 14, 18),
    (-19, 13, 17),
    (-22, 12, 16),
    (-22, 11, 15),
    (-18, 11, 15),
    (-12, 10, 14),
]:
    hood.append(
        [
            (a * m.cos(t) * (1 + 0.025 * m.sin(7 * t)), y, 110 + b * m.sin(t))
            for t in [m.tau * j / 80 for j in range(80)]
        ]
    )
surface(hood, wool)
line(
    [
        (12 * m.cos(t), -22.2, 110 + 16 * m.sin(t))
        for t in [m.tau * j / 100 for j in range(101)]
    ],
    0.45,
    trim,
)
oval((0, -14, 110), (11, 3, 15), "1b1617")
oval((0, -14.8, 110), (9, 6.4, 12.3), skin)
for s in [-1, 1]:
    # Eyelids, shadowed brows, irises and catchlights.
    x = s * 3.55
    oval((x, -20.3, 111), (2.15, 0.59, 0.78), "58382e")
    oval((x, -20.76, 111), (1.65, 0.24, 0.46), "bcae96")
    oval((x, -20.98, 111), (0.55, 0.13, 0.52), "354345")
    oval((x, -21.1, 111), (0.33, 0.08, 0.38), "161316")
    oval((x - 0.14, -21.19, 111.2), (0.09, 0.04, 0.09), "efd7b7")
    line(
        [
            (s * 1.3, -21, 112.3),
            (s * 3.7, -21, 113.1),
            (s * 5.5, -20, 113),
            (s * 6.3, -19, 112.4),
        ],
        0.43,
        hair,
    )
    for j in range(8):
        line(
            [
                (s * (2 + j * 0.6), -18, 120),
                (s * (6 + j * 0.34), -20, 115),
                (s * (7 + j * 0.25), -20, 108),
                (s * (6 + j * 0.34), -21, 98),
            ],
            0.74,
            ["74402a", hair, "8d4f30"][j % 3],
        )
tube(
    [(0, -21.7, 106), (0, -21.8, 107), (0, -21, 109), (0, -20, 113)],
    [(1.2, 0.8), (1.6, 1.9), (1, 1.5), (0.8, 1)],
    skin,
    24,
)
for i in range(5):
    z = 93 + i * 2.8
    a = 16 - i
    tube(
        [(0, -10, z - 2), (0, -11, z), (0, -11, z + 3)],
        [(a, 13), (a, 14), (a - 1, 12)],
        ["522c25", "743e2e", "623328", "804534", "69362c"][i],
        60,
        0.028,
    )
export("Hood")

# Seamless mottling and fine thread grain, shared by the dyed surfaces.
size = 256
grain = bpy.data.images.new("Grain", size, size)
pixels = []
for y in range(size):
    for x in range(size):
        u, v = m.tau * x / size, m.tau * y / size
        fleck = 0.048 * m.sin(4 * u + 2 * m.sin(5 * v)) + 0.035 * m.cos(
            7 * v + 3 * m.sin(4 * u)
        )
        thread = 0.055 * m.sin(64 * u) * m.cos(32 * v) + 0.045 * m.cos(64 * v)
        value = max(0.15, min(1, 0.74 + fleck + thread + rng.gauss(0, 0.13)))
        pixels.extend((value, value, value, 1))
grain.pixels[:] = pixels
grain.filepath_raw = str(out / "Grain.png")
grain.file_format = "PNG"
grain.save()
