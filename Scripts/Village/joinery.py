"""Village kit in cm. Use the Vault bevelled solids and batch the foliage as triangles."""

import sys
from pathlib import Path
from math import tau, sin, cos
from random import Random
import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[-1])
rng = Random(846)
u = rng.uniform
for name in "Timber Slate Lime Grass Bark Paint Needles Paving Glow Peaks".split():
    cuts.materials[name] = bpy.data.materials.new(name)


def colour(rgb, factor=1):
    return tuple(min(1, int(rgb[i : i + 2], 16) / 255 * factor) for i in (0, 2, 4)) + (
        1,
    )


def tint(rgb):
    mesh = cuts.parts[-1].data
    # Join foliage and solids into a single FBX UV set. Blender joins layers by name.
    mesh.uv_layers.active.name = "UVMap"
    paint = mesh.color_attributes.new(name="Tint", type="BYTE_COLOR", domain="POINT")
    for v, c in zip(mesh.vertices, paint.data, strict=True):
        c.color_srgb = colour(rgb, 0.91 + 0.09 * v.normal.z)


def block(x, y, z, d, w, h, mat="Timber", rgb="c29b72", bevel=1):
    cuts.box(x, y, z, d, w, h, mat, bevel, 185 if mat == "Timber" else 270)
    tint(rgb)


def shaft(start, end, radius, mat="Timber", rgb="986c4e", n=4, tip=None):
    a, b = Vector(start), Vector(end)
    axis = (b - a).normalized()
    v = axis.cross(
        Vector((0, 0, 1)) if abs(axis.z) < 0.98 else Vector((1, 0, 0))
    ).normalized()
    w = axis.cross(v)
    points = [
        p + r * (v * cos(tau * (i + 0.5) / n) + w * sin(tau * (i + 0.5) / n))
        for p, r in ((a, radius), (b, tip or radius))
        for i in range(n)
    ]
    cuts.solid(
        points,
        [list(range(n)), list(range(n, n * 2))]
        + [(i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n)],
        mat,
        0,
        180,
    )
    tint(rgb)


class Sheet:
    def __init__(self, mat):
        self.mat = mat
        self.vertices = []
        self.faces = []
        self.uv = []
        self.colors = []

    def face(self, points, rgb, uv=None):
        first = len(self.vertices)
        # The Vault FBX basis mirrors Y.
        self.faces.append(tuple(reversed(range(first, first + len(points)))))
        self.vertices.extend((x / 100, -y / 100, z / 100) for x, y, z in points)
        self.colors.extend([colour(rgb)] * len(points) if isinstance(rgb, str) else rgb)
        self.uv.extend(uv or [(x / 270, y / 270) for x, y, z in points])

    def build(self):
        mesh = bpy.data.meshes.new(self.mat)
        mesh.from_pydata(self.vertices, [], self.faces)
        paint = mesh.color_attributes.new(
            name="Tint", type="BYTE_COLOR", domain="POINT"
        )
        for c, rgb in zip(paint.data, self.colors, strict=True):
            c.color_srgb = rgb
        uv = mesh.uv_layers.new(name="UVMap")
        for loop in mesh.loops:
            uv.data[loop.index].uv = self.uv[loop.vertex_index]
        mesh.materials.append(cuts.materials[self.mat])
        obj = bpy.data.objects.new(self.mat, mesh)
        bpy.context.collection.objects.link(obj)
        cuts.parts.append(obj)


def wheel(x, y, z, r):
    for i in range(16):
        a, b = tau * i / 16, tau * (i + 1) / 16

        def rim(t):
            return x + r * cos(t), y, z + r * sin(t)

        shaft(rim(a), rim(b), 5)
        if i % 2 == 0:
            shaft((x, y, z), rim(a), 2.6)
    shaft((x, y - 10, z), (x, y + 10, z), 8, "Iron", n=12)


def roof(width, depth, h, rise, slate):
    # Rows of overlapping shakes, each with a projecting irregular drip edge.
    tiles = Sheet("Slate")
    for side in (-1, 1):
        for i in range(12):
            d = width / 12
            y = side * i * d
            e = y + side * (d + 4)
            z = h + rise * (1 - i / 12)
            for j in range(-1, int(2 * depth / 31) + 1):
                x1 = max(-depth, -depth + 31 * j + (i % 2) * 15)
                x2 = min(depth, -depth + 31 * (j + 1) + (i % 2) * 15)
                if x2 - x1 < 2:
                    continue
                edge = z - rise * (d + 4) / width + u(-2, 1)
                face = [(x1, y, z), (x2, y, z), (x2, e, edge), (x1, e, edge)]
                shade = colour(slate, u(0.7, 1.2))
                uv = [(x / 132, y1 / 132) for x, y1, _ in face]
                tiles.face(face[::side], [shade] * 4, uv[::side])
                tiles.face(
                    [face[2], face[3], (x1, e, edge - 4), (x2, e, edge - 4)][::side],
                    "423830",
                    [(0, 0), (0.25, 0), (0.25, 0.04), (0, 0.04)],
                )
        for x in (-depth, depth):
            shaft(
                (x, 0, h + rise + 3),
                (x, side * (width + 13), h - rise * 13 / width),
                12,
            )
        shaft((-depth, side * width, h - 8), (depth, side * width, h - 8), 13)
    tiles.build()
    shaft((-depth - 14, 0, h + rise + 3), (depth + 14, 0, h + rise + 3), 14, n=8)


def cottage(tall):
    h = 431 if tall else 305
    rise = 237 if tall else 200
    block(0, 0, 35, 726, 616, 85, "Moss")
    block(0, 0, h / 2 + 40, 704, 598, h - 72, "Lime", "f8e1ba" if tall else "edcd95")
    cuts.prism(0, 704, [(-300, h - 6), (300, h - 6), (0, h + rise)], "Lime", 1, 280)
    tint("e6ca9d")
    for s in (-1, 1):
        for x in (-350, -173, 0, 173, 350):
            block(x, s * 300, h / 2, 21, 22, h + 12)
        for z in [80, 246, h]:
            block(0, s * 301, z, 724, 21, 16)
            block(s * 352, 0, z, 21, 624, 16)
        for y in (-145, 145, 0):
            block(s * 353, y, h / 2 + 50, 18, 16, h - 100)
        for half in (-1, 1):
            shaft((s * 364, half * 278, h - 8), (s * 364, 0, h + rise - 14), 12)
            shaft((s * 361, half * 152, 97), (s * 361, half * 280, 239), 10)
            for x in (half * 88, half * 258):
                shaft((x - 60, s * 311, 256), (x + 60, s * 311, h - 10), 10)
        for y in range(-250, 251, 50):
            block(
                s * 355,
                y,
                h + (rise * (1 - abs(y) / 300)) / 2,
                15,
                9,
                rise * (1 - abs(y) / 300),
            )
        # Only shuttered or recessed leaded windows. No door frame, handle or entrance step.
        for z in [164, 336] if tall else [164]:
            for y in (-74, 74):
                block(s * 363, y, z, 10, 98, 115, "Iron")
                block(s * 370, y, z, 6, 80, 98, "Glow")
                for dy in (-41, -14, 14, 41):
                    block(s * 376, y + dy, z, 5, 5, 104)
                for dz in (-50, -25, 0, 25, 50):
                    block(s * 376, y, z + dz, 5, 84, 4)
                block(s * 373, y, z - 60, 35, 121, 11)
            for x in (-260, 90):
                block(x, s * 311, z, 103, 15, 119, "Iron")
                for i in range(-2, 3):
                    block(x + i * 19, s * 319, z, 18, 11, 110, "Timber", "789484")
                for dz in (-37, 37):
                    block(x, s * 326, z + dz, 95, 8, 9)
    roof(355, 407, h - 15, rise + 33, "8293a5" if tall else "d2754c")
    top = h + rise + 88
    block(-166, 117, top - 147, 86, 76, 274, "Ashlar")
    for z in (top - 25, top):
        block(-166, 117, z, 101, 91, 13, "Granite", bevel=2)
    cuts.export("Manor" if tall else "Cottage")


def market():
    # Slatted handcart with a through axle and splayed handles.
    for y in (-62, 62):
        wheel(0, y, 45, 43)
        shaft((-180, y * 0.61, 35), (77, y * 0.61, 55), 6)
        for z in (75, 94, 113):
            block(0, 0.75 * y, z, 166, 7, 16)
        for x in (-72, 72):
            block(x, y * 0.8, 92, 9, 9, 85)
    for i in range(-3, 4):
        block(0, 13 * i, 61, 154, 12, 7)
    for x in (-76, 76):
        for z in (75, 94, 113):
            block(x, 0, z, 7, 91, 16)
    shaft((0, -70, 45), (0, 70, 45), 7, "Iron", n=10)
    cuts.export("Wagon")

    for y in (-16, 0, 16):
        block(0, y, 50, 181, 15, 7)
    for x in (-68, 68):
        block(x, 0, 22, 14, 43, 46)
        for s in (-1, 1):
            shaft((x, 0, 14), (x - s * 31, 0, 47), 7)
    cuts.export("Bench")

    awning = Sheet("Paint")
    for s in (-1, 1):
        block(0, s * 126, 43, 132, 12, 88)
        for x in (-64, 64):
            block(x, s * 128, 115, 10, 10, 229 + 58 * (x > 0))
        shaft((-102, s * 128, 218), (84, s * 128, 285), 7)
    for i in range(9):
        block(0, 28 * i - 112, 91, 145, 27, 7)
        for z in (24, 65):
            block(-65, 28 * i - 112, z, 9, 27, 40)
    for x in (-39, 15, 55):
        block(x, 0, 101, 4, 248, 14)
    for y in (-124, -42, 42, 124):
        block(0, y, 101, 110, 4, 14)
    for i in range(90):
        fruit_x, fruit_y = u(-36, 50), u(-118, 118)
        shaft(
            (fruit_x, fruit_y, 96),
            (fruit_x + 1, fruit_y + 1, 109),
            8,
            "Paint",
            "ce4227" if fruit_y < 42 else "e89a26",
            7,
            4,
        )
    for i in range(11):
        y = i * 26 - 143
        c = "e8c890" if i % 2 else "9e3630"
        for j in range(7):

            def line(k):
                x = -105 + k * 28
                z = 218 + 10 * k - 16 * sin(k * tau / 14)
                return (x, y, z), (x, y + 26, z)

            a, b = line(j)
            d, e = line(j + 1)
            awning.face([a, b, e, d], c)
        awning.face(
            [
                (-105, y, 218),
                (-105, y + 26, 218),
                (-105, y + 26, 202),
                (-105, y + 13, 192),
                (-105, y, 202),
            ],
            c,
            [(0, 0), (1, 0), (1, 0.5), (0.5, 1), (0, 0.5)],
        )
    awning.build()
    cuts.export("Stall")


def well():
    for i in range(18):
        for j in range(4):
            a = (i + 0.5 * (j % 2)) * tau / 18
            b = a + tau / 18
            z = j * 20
            radius = 89 if j == 3 else 82
            cuts.solid(
                [
                    (r * cos(t), r * sin(t), h)
                    for h in (z, z + 20)
                    for t, r in ((a, 60), (b, 60), (b, radius), (a, radius))
                ],
                [
                    (0, 1, 2, 3),
                    (4, 5, 6, 7),
                    (0, 4, 5, 1),
                    (1, 5, 6, 2),
                    (2, 6, 7, 3),
                    (3, 7, 4, 0),
                ],
                "Slate",
                1.5,
                98,
            )
            tint(rng.choice(["b4ac9a", "d8c6b1", "bab5ac"]))
    shaft((0, 0, 16), (0, 0, 35), 68, "Iron", n=24)
    for side in (-1, 1):
        block(0, side * 91, 115, 16, 17, 230)
        for z in (75, 140, 193):
            block(0, side * 91, z, 19, 20, 11, "Iron")
        for sign in (-1, 1):
            shaft((0, side * 91, 173), (sign * 74, side * 91, 209), 7)
    shaft((0, -130, 160), (0, 120, 160), 10, n=16)
    for i in range(-6, 7):
        shaft((0, i * 3, 160), (0, i * 3 + 2, 160), 13, "Timber", "efc377", 12)
    shaft((-12, 0, 29), (-12, 0, 158), 2, n=8)
    shaft((0, -129, 160), (14, -129, 128), 6)
    shaft((14, -129, 128), (14, -154, 128), 4, n=10)
    # Across the spindle the roof slopes towards the path.
    before = len(cuts.parts)
    roof(111, 128, 206, 73, "679397")
    for obj in cuts.parts[before:]:
        obj.rotation_euler.z = tau / 4
    cuts.export("Well")
