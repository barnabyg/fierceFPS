"""Original camp props. Run Blender from the repository root. Dimensions in cm."""

import math
from pathlib import Path

import bpy
import bmesh

bpy.ops.wm.read_factory_settings(use_empty=True)
materials = {}


def finish(material, bevel):
    obj = bpy.context.object
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    mesh = obj.data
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
    bm.normal_update()
    scale = 1.4
    uv = bm.loops.layers.uv.verify()
    for face in bm.faces:
        axis = max(range(3), key=lambda i: abs(face.normal[i]))
        for loop in face.loops:
            x, y, z = loop.vert.co
            u, v = [(y, z), (x, z), (x, y)][axis]
            loop[uv].uv = (v / scale + 0.23, u / scale + 0.41)
    bmesh.ops.triangulate(bm, faces=list(bm.faces))
    bm.to_mesh(mesh)
    bm.free()
    # Blender joins UV layers by name. Keep generated and primitive faces on UV0.
    mesh.uv_layers.active.name = "UVMap"
    if material not in materials:
        materials[material] = bpy.data.materials.new(material)
    mesh.materials.append(materials[material])


def box(x, y, z, a, b, c, mat, bevel=0.16, angle=0):
    bpy.ops.mesh.primitive_cube_add(
        size=1,
        location=(x / 100, -y / 100, z / 100),
        rotation=(0, 0, math.radians(angle)),
    )
    bpy.context.object.dimensions = (a / 100, b / 100, c / 100)
    finish(mat, min(bevel, 0.35 * min(a, b, c)))


def turn(profile, mat, along=False, sides=32):
    if along:
        sides = 16
    verts, faces = [], []
    for d, r in profile:
        for i in range(sides):
            t = math.tau * i / sides
            a, b = r * math.cos(t), r * math.sin(t)
            xyz = (d, a, b + 2.7) if along else (a, b, d)
            verts.append(tuple(n / 100 for n in xyz))
    faces.append(tuple(range(sides)))
    for j in range(len(profile) - 1):
        for i in range(sides):
            a, b = j * sides + i, j * sides + (i + 1) % sides
            faces.append((a, b, b + sides, a + sides))
    faces.append(tuple(range(len(verts) - sides, len(verts))))
    mesh = bpy.data.meshes.new("Turned")
    mesh.from_pydata(verts, [], faces)
    obj = bpy.data.objects.new("Turned", mesh)
    bpy.context.collection.objects.link(obj)
    bpy.context.view_layer.objects.active = obj
    finish(mat, 0)


def export(name, keep=False):
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.join()
    bpy.context.object.name = name
    bpy.ops.export_scene.fbx(
        filepath=str(Path.cwd() / "Saved" / (name + ".fbx")),
        use_selection=True,
        mesh_smooth_type="FACE",
        axis_forward="Y",
        axis_up="Z",
        bake_space_transform=True,
    )
    if not keep:
        bpy.ops.object.delete()


for i in range(4):
    box(0, (i - 1.5) * 18, 75, 160, 17.9, 6, "Oak", 0.55)
x: float
y: float
for x in (-61, 61):
    for y in (-24, 24):
        box(x, y, 36, 10, 10, 72, "Oak", 0.8)
        box(x, y, 7, 10.6, 10.6, 4, "Iron")
        box(x, y, 78.05, 1.7, 1.7, 0.3, "Iron")
    box(x, 0, 19, 7, 50, 7, "Oak", 0.5)
    box(x, 0, 66, 12, 65, 12, "Oak", 0.6)
box(0, 0, 19, 140, 8, 8, "Oak", 0.45)
for y in (-27, 27):
    box(0, y, 65, 126, 4, 12, "Oak", 0.45)
    box(0, y, 62, 125, 4.4, 0.65, "Bronze")
export("Trestle")

for z in (0.45, 4.55):
    box(0, 0, z, 22, 29, 0.9, "Hide", 0.35)
box(0, 0, 2.5, 21, 27.8, 3.4, "Paper")
box(10.4, 0, 2.5, 2, 29, 4.9, "Hide", 0.6)
for y in (-11, -7, 7, 11):
    box(10.7, y, 2.5, 1.8, 0.85, 5.15, "Bronze")
for x in (-8.4, 8.4):
    box(x, 0, 5, 0.17, 25, 0.08, "Bronze", 0.02)
    for y in (-12.4, 12.4):
        box(x, y, 5, 2.1, 2.1, 0.21, "Bronze", 0.05, 45)
for y in (-12.4, 12.4):
    box(0, y, 5, 16.8, 0.17, 0.08, "Bronze", 0.02)
for size, mat, z in [
    (9, "Bronze", 5),
    (8, "Hide", 5.1),
    (4, "Bronze", 5.2),
    (2, "Ruby", 5.3),
]:
    box(0, 0, z, size, size, 0.15, mat, 0.04, 45)
box(-10.8, 0, 2.6, 2.4, 3.8, 5.2, "Bronze")
export("FieldBook")

turn(
    [(0, 4), (1, 5), (4, 6.6), (8, 7), (11, 6.4), (14, 4), (15, 2.6), (19, 2.6)], "Ruby"
)
for z, r, h in [(0, 5, 0.95), (7, 7.12, 1), (15, 3, 0.8), (17.5, 3.35, 1.6)]:
    turn([(z, r), (z + h, r)], "Bronze")
turn([(19, 2.1), (22, 2.35)], "Oak")
box(0, 7.1, 7.5, 3, 0.4, 3, "Bronze", 0.1, 0)
export("Flask")

# A recovered mooring cleat, still riveted to a scrap of deck timber.
box(0, 0, 0.7, 23, 9, 1.4, "Oak", 0.35, 4)
box(0, 0, 1.9, 18, 7.5, 1.0, "Bronze", 0.3)
for side in (-1, 1):
    box(side * 7.6, 0, 2.7, 2, 2, 0.8, "Iron", 0.3, 45)
    box(side * 3.5, 0, 4.6, 3, 3.6, 4.6, "Bronze", 0.7)
box(0, 0, 6.8, 18, 4.3, 2.7, "Bronze", 0.8)
for side in (-1, 1):
    box(side * 9.7, 0, 7.3, 3.8, 3.4, 1.9, "Bronze", 0.55)
export("FerryFitting")

# Water-stained passenger roll, wound around a rod and fastened with oilskin ties.
turn([(-19, 2.2), (19, 2.2)], "Oak", True)
turn([(-16.8, 2.7), (-16.4, 3.4), (16.1, 3.4), (16.5, 2.8)], "Paper", True)
for x in (-9, 9):
    turn([(x - 0.8, 3.4), (x - 0.6, 3.8), (x + 0.8, 3.8)], "Hide", True)
box(9, -3.5, 2.8, 2.6, 2.4, 3.5, "Bronze", 0.3, 12)
export("PassengerRoll")

# Chapel pilgrims wore their narrow, hexagonal phials on a cord.
turn([(0, 4.2), (2, 6.1), (14, 6.1), (18, 3.2), (22, 2.7)], "Glaze", sides=6)
for h, radius in [(0.3, 5.0), (3, 6.35), (13, 6.35), (20.5, 3.1)]:
    turn([(h, radius), (h + 1.15, radius)], "Silver", sides=6)
turn([(22, 2.3), (24.5, 3.1)], "Oak", sides=6)
for angle in range(0, 360, 60):
    theta = math.radians(angle)
    box(6.1 * math.cos(theta), 6.1 * math.sin(theta), 8.6, 0.9, 0.9, 9, "Silver")
export("RootPhial")

# A stylised inventory silhouette with a pale ridge and a sun disc.
box(-30, 0, 2.7, 3, 19, 3, "Bronze", 0.65)
for y in (-9, 9):
    box(-29.5, y, 2.7, 4, 2, 2.9, "Bronze", 0.55)
turn([(-48, 1.6), (-31, 1.7)], "Hide", True)
for x in range(-47, -31, 2):
    turn([(x, 1.72), (x + 0.35, 1.72)], "Bronze", True)
turn([(-52, 1.4), (-50, 2.7), (-48, 2.7), (-47, 1.65)], "Bronze", True)
box(-30, 0, 4.25, 4, 4, 0.6, "Bronze", 0.1, 45)
box(-30, 0, 4.6, 2, 2, 0.4, "Ruby", 0.1, 45)
verts: list[tuple[float, float, float]] = []
for x, w, h in [(-29, 3.6, 0.75), (37, 2, 0.45), (52, 0.08, 0.06)]:
    verts.extend(
        (x / 100, y / 100, (2.7 + z) / 100)
        for y, z in [(w, 0), (0, h), (-w, 0), (0, -h)]
    )
faces = [(0, 1, 2, 3), (8, 9, 10, 11)]
for j in (0, 4):
    for i in range(4):
        a, b = j + i, j + (i + 1) % 4
        faces.append((a, b, b + 4, a + 4))
mesh = bpy.data.meshes.new("Silver")
mesh.from_pydata(verts, [], faces)
obj = bpy.data.objects.new("Silver", mesh)
bpy.context.collection.objects.link(obj)
bpy.context.view_layer.objects.active = obj
finish("Silver", 0)
export("Sunbrand")

# The cistern watch carried a short leaf blade with a dark grip and copper rings.
turn([(-10, 1.3), (-9, 2.2), (-7, 1.55), (6, 1.55)], "Hide", True)
for x in (-9, -7, -3, 1, 5):
    turn([(x, 1.7), (x + 0.6, 1.8)], "Bronze", True)
turn([(6, 2), (7, 3.1), (8, 2.4)], "Bronze", True)
box(7, 0, 2.7, 2.3, 10, 2.5, "Bronze", 0.55, -12)
verts = []
for x, width, thickness in [
    (8, 1.8, 0.72),
    (13, 2.8, 0.83),
    (19, 2.5, 0.64),
    (36, 0.04, 0.03),
]:
    verts.extend(
        (x / 100, y / 100, (2.7 + z) / 100)
        for y, z in [(width, 0), (0, thickness), (-width, 0), (0, -thickness)]
    )
faces = [(0, 1, 2, 3), (12, 13, 14, 15)]
for j in (0, 4, 8):
    for i in range(4):
        a, b = j + i, j + (i + 1) % 4
        faces.append((a, b, b + 4, a + 4))
mesh = bpy.data.meshes.new("Dagger blade")
mesh.from_pydata(verts, [], faces)
obj = bpy.data.objects.new("Dagger blade", mesh)
bpy.context.collection.objects.link(obj)
bpy.context.view_layer.objects.active = obj
finish("Silver", 0)
export("Dagger", keep=True)
# Rotate the flat table prop into the glove frame with the grip at the origin.
for vert in bpy.context.object.data.vertices:
    x, y, z = vert.co
    vert.co = (0.027 - z, y, x)
export("HeldDagger")
