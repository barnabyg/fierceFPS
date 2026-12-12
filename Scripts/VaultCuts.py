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
    for name in (
        "Ashlar",
        "Flagstone",
        "Moss",
        "Oak",
        "Granite",
        "Bronze",
        "Iron",
        "Ice",
        "Silver",
        "Hide",
    )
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
        *args,
    )


def box(x, y, z, depth, width, height, *args):
    prism(
        x,
        depth,
        [
            (y + a * width / 2, z + b * height / 2)
            for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))
        ],
        *args,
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


def export(name, colors_type="SRGB"):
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
        colors_type=colors_type,
        add_leaf_bones=False,
        mesh_smooth_type="FACE",
        axis_forward="Y",
        axis_up="Z",
        bake_space_transform=True,
    )
    bpy.ops.object.delete()
    parts.clear()
