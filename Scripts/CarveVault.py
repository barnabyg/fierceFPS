"""Run in Blender 5.2 from the project root. Coordinates below are centimetres."""

import math
import random
from pathlib import Path

import bpy
import bmesh
from mathutils import Vector

rng = random.Random(347)
out = Path.cwd() / "Saved"
bpy.ops.wm.read_factory_settings(use_empty=True)
materials = {
    name: bpy.data.materials.new(name)
    for name in ("Ashlar", "Flagstone", "Moss", "Oak", "Granite", "Bronze", "Iron")
}
parts = []


def solid(vertices, faces, stone="Granite", bevel=2, scale=215):
    mesh = bpy.data.meshes.new("Cut")
    mesh.from_pydata([(x / 100, -y / 100, z / 100) for x, y, z in vertices], [], faces)
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    if bevel:
        bmesh.ops.bevel(
            bm,
            geom=list(bm.edges),
            offset=bevel / 100,
            segments=2,
            affect="EDGES",
            clamp_overlap=True,
        )
    uv = bm.loops.layers.uv.new()
    offset = (
        Vector((0, 0)) if stone == "Flagstone" else Vector((rng.random(), rng.random()))
    )
    for face in bm.faces:
        n = face.normal
        axis = max(range(3), key=lambda i: abs(n[i]))
        for loop in face.loops:
            x, y, z = loop.vert.co
            pair = [(y, z), (x, z), (x, y)][axis]
            if stone == "Oak":
                pair = pair[::-1]
            loop[uv].uv = Vector(pair) * (100 / scale) + offset
    bmesh.ops.triangulate(bm, faces=list(bm.faces))
    bm.to_mesh(mesh)
    bm.free()
    mesh.materials.append(materials[stone])
    obj = bpy.data.objects.new("Cut", mesh)
    bpy.context.collection.objects.link(obj)
    parts.append(obj)


def prism(x, depth, points, *args):
    n = len(points)
    solid(
        [(x + d, y, z) for d in (-depth / 2, depth / 2) for y, z in points],
        [list(range(n)), list(range(n, 2 * n))]
        + [(i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n)],
        *args
    )


def box(x, y, z, depth, width, height, *args):
    prism(
        x,
        depth,
        [
            (y + a * width / 2, z + b * height / 2)
            for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))
        ],
        *args
    )


def ring(x, z, radius, width, depth, count, stone, full=False, bevel=2):
    step = (2 if full else 1) * math.pi / count
    for i in range(count):
        a, b = i * step, (i + 1) * step
        prism(
            x,
            depth,
            [
                (r * math.cos(t), z + r * math.sin(t))
                for t, r in (
                    (a, radius),
                    (b, radius),
                    (b, radius + width),
                    (a, radius + width),
                )
            ],
            stone,
            bevel,
        )


def lozenge(x, y, z, w, h, depth, stone):
    prism(x, depth, [(y - w, z), (y, z + h), (y + w, z), (y, z - h)], stone, 0.7)


def export(name):
    bpy.ops.object.select_all(action="DESELECT")
    for part in parts:
        part.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    if len(parts) > 1:
        bpy.ops.object.join()
    bpy.context.object.name = name
    bpy.ops.export_scene.fbx(
        filepath=str(out / (name + ".fbx")),
        use_selection=True,
        add_leaf_bones=False,
        mesh_smooth_type="FACE",
        axis_forward="Y",
        axis_up="Z",
        bake_space_transform=True,
    )
    bpy.ops.object.delete()
    parts.clear()


# Two bond patterns interrupt long sight lines. The backing closes bevel seams.
for variant in range(2):
    box(175, 0, -18, 350, 1250, 36, "Flagstone", 0, 350)
    for side in (-1, 1):
        # A flush processional border continues across the bay seams.
        for i in range(7):
            x = 25 + 50 * i
            box(x, side * 147, -2, 50, 23, 5, "Granite", 0.7)
            if (i + variant + side) % 5:
                box(x, side * 147, 0.45, 49, 2, 0.35, "Bronze", 0.1)
        box(175, side * 632, 190, 350, 60, 400, "Moss", 0, 420)
        for row in range(6):
            cuts = [0, 76, 230, 350] if (row + variant) % 2 else [0, 155, 350]
            for a, b in zip(cuts, cuts[1:]):
                box(
                    (a + b) / 2,
                    side * 611,
                    row * 64 + 32,
                    b - a,
                    24 + rng.uniform(0, 5),
                    64,
                    "Moss" if row < 2 else "Ashlar",
                    1.6,
                    390,
                )
        box(175, side * 597, 32, 350, 35, 64, "Granite", 3)
        for z, w in ((332, 38), (350, 55), (370, 43)):
            box(175, side * 600, z, 350, w, 20, "Granite", 2)
        # Haunches fill the gap above the spring line.
        box(175, side * 528, 478, 350, 200, 209, "Ashlar", 1, 350)
    ring(175, 315, 445, 85, 350, 19, "Ashlar", False, 0)
    export("Bay" + str(variant))

# Transverse ribs spring from stepped, banded piers. Both faces carry the same seal.
for s in (-1, 1):
    y = s * 410
    for z, h, w in (
        (16, 32, 137),
        (42, 20, 122),
        (59, 14, 108),
        (106, 80, 94),
        (186, 80, 94),
        (250, 48, 94),
        (281, 14, 108),
        (297, 18, 122),
        (315, 18, 144),
    ):
        box(0, y, z, w, w, h, "Granite", min(4, h / 6))
    for z in (68, 270):
        box(0, y, z, 99, 99, 6, "Bronze", 1)
    for face in (-1, 1):
        for z, h, w, d, m in (
            (168, 92, 31, 47, "Iron"),
            (168, 84, 27, 49, "Bronze"),
            (168, 74, 23, 51, "Granite"),
            (168, 38, 15, 53, "Iron"),
            (168, 28, 10, 55, "Bronze"),
        ):
            lozenge(face * d, y, z, w, h, 5, m)
        for dy in (-36, 36):
            box(face * 47, y + dy, 170, 9, 7, 192, "Granite", 2)
ring(0, 315, 350, 105, 103, 17, "Granite", False, 3)
ring(0, 315, 362, 9, 109, 17, "Bronze", False, 1)
ring(0, 315, 434, 17, 119, 17, "Granite")
for f in (-1, 1):
    lozenge(54 * f, 0, 700, 39, 67, 17, "Granite")
    lozenge(64 * f, 0, 700, 22, 42, 5, "Bronze")
export("Rib")

# Full-height partition with a rectangular gate pocket and concentric sun seal.
for s in (-1, 1):
    box(0, s * 382, 390, 86, 506, 780, "Ashlar", 0, 415)
    for row in range(6):
        box(0, s * 158, 25 + 50 * row, 170, 66, 50, "Granite", 3)
box(0, 0, 319, 190, 285, 58, "Granite", 4)
box(0, 0, 547, 86, 254, 506, "Ashlar", 0, 415)
for f in (-1, 1):
    for s in (-1, 1):
        box(f * 61, s * 163, 28, 79, 72, 56, "Granite", 3)
        box(f * 60, s * 163, 288, 77, 72, 23, "Granite", 2)
        for row in range(5):
            box(f * 50, s * 422, 46 + 92 * row, 44, 100, 92, "Granite", 4)
        box(f * 54, s * 422, 461, 56, 133, 28, "Granite", 2)
        for i in range(4):
            lozenge(f * 74, s * 422, 115 + i * 74, 21, 36, 10, "Bronze")
            lozenge(f * 80, s * 422, 115 + i * 74, 13, 25, 6, "Iron")
    ring(f * 58, 300, 147, 68, 75, 13, "Granite", False, 3)
    ring(f * 93, 300, 201, 8, 10, 13, "Bronze", False, 1)
    prism(
        f * 67,
        57,
        [
            (69 * math.cos(math.tau * i / 24), 378 + 69 * math.sin(math.tau * i / 24))
            for i in range(24)
        ],
        "Iron",
        0.4,
    )
    ring(f * 95, 378, 60, 7, 9, 24, "Bronze", True, 1)
    for i in range(12):
        t = math.tau * i / 12
        prism(
            f * 98,
            9,
            [
                (r * math.cos(t + a), 378 + r * math.sin(t + a))
                for r, a in ((14, 0), (31, 0.18), (55, 0), (31, -0.18))
            ],
            "Bronze",
            0.7,
        )
    lozenge(f * 101, 0, 378, 14, 14, 10, "Bronze")
export("Portal")
for i in range(10):
    box(0, -112.5 + i * 25, 145, 16, 25, 290, "Oak", 0.7)
for z in (18, 92, 202, 272):
    box(0, 0, z, 20, 250, 14, "Iron", 1)
    for y in range(-110, 111, 22):
        lozenge(-11, y, z, 3, 3, 2, "Bronze")
for y in (-118, 118):
    box(0, y, 145, 22, 13, 290, "Iron", 1)
export("Gate")
box(0, 0, 390, 70, 1260, 780, "Moss", 0, 420)
# A stepped memorial gives the return gallery a distinct terminus.
for f in (-1, 1):
    for index, height in enumerate((160, 255, 370, 255, 160)):
        y = (index - 2) * 94
        box(f * 51, y, height / 2, 56, 88, height, "Granite", 5)
        prism(
            f * 51,
            56,
            [(y - 44, height - 4), (y + 44, height - 4), (y, height + 64)],
            "Granite",
            3,
        )
        box(f * 54, y, 28, 74, 92, 56, "Granite", 3)
        lozenge(f * 79, y, height - 32, 30, 62, 6, "Iron")
        lozenge(f * 83, y, height - 32, 23, 50, 4, "Bronze")
        lozenge(f * 86, y, height - 32, 16, 39, 4, "Granite")
        if height > 200:
            box(f * 79, y, (height - 40) / 2, 3, 4, height - 156, "Bronze", 0.5)
export("EndWall")
