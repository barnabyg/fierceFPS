"""Shared Blender modelling helpers for the traveller and player."""

import math as m
import random
from pathlib import Path

import bpy
from mathutils import Vector

rng = random.Random(81)
out = Path(__file__).resolve().parents[2] / "Saved"
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.scene.unit_settings.scale_length = 0.01
verts: list[tuple[float, float, float]] = []
faces: list[tuple[int, ...]] = []
colors = []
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


def export(name, flat_faces=()):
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
        poly.use_smooth = len(poly.vertices) == 4 and poly.index not in flat_faces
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
