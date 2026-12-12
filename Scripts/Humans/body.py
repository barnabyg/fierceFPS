"""Centimetres, +X anatomical left and -Y forward. One bind pose for every part."""

import json
from collections import defaultdict
from math import cos, sin, tau, radians
from pathlib import Path

import bpy
from mathutils import Vector, Matrix

source = Path(__file__).parent / "hm08"


def obj(name):
    points, tex, faces = [], [], []
    group = ""
    for row in (source / (name + ".obj")).read_text(encoding="utf8").splitlines():
        fields = row.split()
        if not fields:
            continue
        key, *data = fields
        if key == "g":
            group = data[0]
        elif key == "v":
            points.append(Vector(tuple(map(float, data))))
        elif key == "vt":
            tex.append(tuple(map(float, data[:2])))
        elif key == "f" and (name != "base" or group == "body"):
            corners = [tuple(int(j) - 1 for j in item.split("/")[:2]) for item in data]
            faces.append(([i for i, uv in corners], [tex[uv] for i, uv in corners]))
    return points, faces


rig = json.loads((source / "default.mhskel").read_bytes())
weights: dict = defaultdict(dict)
for name, entries in json.loads((source / "default_weights.mhw").read_bytes())[
    "weights"
].items():
    for index, amount in entries:
        weights[index][name] = amount


def cm(v):
    return Vector((v.x, -v.z, v.y)) * 10


class Figure:
    """One set of fitted landmarks for skinned surfaces and their bind pose."""

    def __init__(self, spec):
        from Humans import injury, resting

        self.spec = spec
        self.pose = spec["pose"]
        self.arms = injury if self.pose["arms"] == "supported" else resting
        self.base, self.skin_faces = obj("base")
        if spec["shape"]["target"] == "young":
            for row in (
                (source / "caucasian-female-young.target").read_text().splitlines()
            ):
                if row and row[0].isdigit():
                    index, *delta = row.split()
                    self.base[int(index)] += Vector(tuple(map(float, delta)))
        self.pivot = self.joint("head")
        self.neck = self.pivot.z - 12.1145

    def joint(self, name, end="head"):
        ids = rig["joints"][rig["bones"][name][end]]
        return cm(sum((self.base[i] for i in ids), Vector()) / len(ids))

    def face(self, point):
        # Pitch from the neck to the skull, with the same rotation on the eyes.
        angle = radians(self.pose["pitch"]) * max(0, min(1, (point.z - self.neck) / 6))
        return Vector((0, -12.5, 108)) + Matrix.Rotation(angle, 3, "X") @ (
            point - self.pivot
        )

    def hand_frame(self, side):
        sign = 1 if side == "L" else -1
        old = Vector((sign * 0.43550, -0.72495, -0.53366))
        palm = Vector((-sign * 0.74658, 0.04034, -0.66407))
        wrist, forward, normal = self.arms.frame(self, side)

        def basis(axis, up):
            lateral = up.cross(axis).normalized()
            return Matrix((axis, lateral, axis.cross(lateral))).transposed()

        return wrist, basis(forward, normal) @ basis(old, palm).transposed()

    def hand_point(self, side, point):
        wrist, rotation = self.hand_frame(side)
        return wrist + rotation @ (point - self.joint("wrist." + side))

    def knee(self, sign):
        return 17 * sign, self.pose["knees"][0 if sign > 0 else 1], 44

    def fit(self, point):
        # Spread the shoulders gradually from the waist and narrow into the
        # collar. Preserve the shape of the skull, seat and planted boots.
        x, y, z = point
        height = max(0, min(1, (z - 50) / 45))
        shoulders = min(1, height * 2, max(0, (102 - z) / 10))
        return (
            x * (1 + (self.spec["shape"]["breadth"] - 1) * shoulders),
            y - height * self.pose["lean"],
            z + height * self.pose["rise"],
        )


def skeleton(figure):
    data = bpy.data.armatures.new("Traveller")
    arm = bpy.data.objects.new("Armature", data)
    bpy.context.collection.objects.link(arm)
    bpy.context.view_layer.objects.active = arm
    arm.select_set(True)
    bpy.ops.object.mode_set(mode="EDIT")

    def bone(name, start, parent=None, end=None):
        b = data.edit_bones.new(name)
        start = figure.fit(start)
        if end is not None:
            end = figure.fit(end)
        b.head = start
        # Parallel local axes let us pose in centimetres without accumulating
        # rotation error down the fingers during FBX matrix conversion.
        length = (Vector(end) - Vector(start)).length if end is not None else 2
        b.tail = Vector(start) + Vector((0, length, 0))
        if parent:
            b.parent = data.edit_bones[parent]

    bone("pelvis", (0, 0, 49))
    bone("spine", (0, 0, 56), "pelvis")
    bone("chest", (0, -4, 76), "spine")
    bone("neck", (0, -9, 95), "chest")
    bone("head", (0, -12.5, 108), "neck")
    for side, sign in (("L", 1), ("R", -1)):
        eye = figure.face(figure.joint("eye." + side))
        for label in ("eye", "upper", "lower"):
            bone(label + "_" + side, eye, "head")
        knee = figure.knee(sign)
        bone("thigh_" + side, (sign * 9, 4, 49), "pelvis", knee)
        bone("calf_" + side, knee, "thigh_" + side, (knee[0], knee[1], 8))
        bone("foot_" + side, (knee[0], knee[1], 8), "calf_" + side)
        elbow = figure.arms.elbow(sign)
        wrist = figure.hand_frame(side)[0]
        bone("arm_" + side, (sign * 18, -6, 90), "chest", elbow)
        # Hold relaxed hands on the thighs. Let the elbow absorb the breath.
        support = "arm_" + side if figure.pose["arms"] == "supported" else "pelvis"
        bone("forearm_" + side, elbow, support, wrist)
        bone("hand_" + side, wrist, "forearm_" + side)
        for digit in range(1, 6):
            parent = "hand_" + side
            for segment in range(1, 4):
                key = f"finger{digit}-{segment}.{side}"
                label = key.replace(".", "_").replace("-", "_")
                bone(
                    label,
                    figure.hand_point(side, figure.joint(key)),
                    parent,
                    figure.hand_point(side, figure.joint(key, "tail")),
                )
                parent = label
    bpy.ops.object.mode_set(mode="OBJECT")
    return arm


def blend(a, b, t):
    t = max(0, min(1, t))
    return {a: 1 - t, b: t}


class Part:
    """Collect UV islands, materials and skin weights in a single skinned object."""

    def __init__(self, name, out, figure):
        self.figure = figure
        self.spec = figure.spec
        self.name = name
        self.output = out / name
        self.output.mkdir(exist_ok=True)
        self.points = []
        self.faces = []
        self.tex = []
        self.bindings = []
        self.materials = {}
        self.slots = []
        self.tint = []

    def material(
        self, label, roughness, metallic=0, texture=None, masked=False, normal=None
    ):
        self.materials[label] = dict(
            roughness=roughness,
            metallic=metallic,
            texture=texture,
            masked=masked,
            normal=normal,
        )
        return label

    def surface(self, points, faces, material, color, bind):
        start = len(self.points)
        for i, p in enumerate(points):
            self.points.append(self.figure.fit(p))
            shade = color if isinstance(color, str) else color(i, p)
            self.tint.append(
                tuple(int(shade[k : k + 2], 16) / 255 for k in (0, 2, 4)) + (1.0,)
            )
            self.bindings.append({bind: 1} if isinstance(bind, str) else bind(i, p))
        slot = list(self.materials).index(material)
        for indices, uv in faces:
            self.faces.append(tuple(start + j for j in indices))
            self.tex.extend(uv)
            self.slots.append(slot)

    def rings(self, rows, material, color, bind, caps=True):
        n = len(rows[0])
        faces: list = []
        v = 0.0
        for j in range(len(rows) - 1):
            u = 0.0
            h = sum(
                (Vector(a) - Vector(b)).length for a, b in zip(rows[j], rows[j + 1])
            ) / (n * 18)
            for i in range(n):
                a, b = j * n + i, j * n + (i + 1) % n
                w = (Vector(rows[j][i]) - Vector(rows[j][(i + 1) % n])).length / 18
                faces.append(
                    (
                        (a, b, b + n, a + n),
                        ((u, v), (u + w, v), (u + w, v + h), (u, v + h)),
                    )
                )
                u += w
            v += h
        if caps:
            for idx in [
                list(reversed(range(n))),
                list(range(n * (len(rows) - 1), n * len(rows))),
            ]:
                faces.append(
                    (
                        idx,
                        [
                            (0.5 + 0.5 * cos(tau * i / n), 0.5 + 0.5 * sin(tau * i / n))
                            for i in idx
                        ],
                    )
                )
        self.surface(
            [Vector(p) for row in rows for p in row], faces, material, color, bind
        )

    def tube(self, points, radii, material, color, bind, n=16, ripple=0):
        path = list(map(Vector, points))
        rows = []
        axis = Vector((1, 0, 0))
        for j, (p, r) in enumerate(zip(path, radii, strict=True)):
            d = (path[min(j + 1, len(path) - 1)] - path[max(j - 1, 0)]).normalized()
            if abs(d.dot(axis)) > 0.98:
                axis = Vector((0, 1, 0))
            side = d.cross(axis).normalized()
            axis = side.cross(d)
            a, b = r if isinstance(r, tuple) else (r, r)
            rows.append(
                [
                    p
                    + (
                        1
                        + ripple * (sin(7 * t + j * 0.3) + 0.45 * sin(13 * t - j * 0.4))
                    )
                    * (a * cos(t) * axis + b * sin(t) * side)
                    for t in [tau * i / n for i in range(n)]
                ]
            )
        self.rings(rows, material, color, bind)

    def build(self, arm):
        mesh = bpy.data.meshes.new("SK_" + self.name)
        mesh.from_pydata(self.points, [], self.faces)
        mesh.update()
        if mesh.validate():
            raise ValueError(f"Invalid mesh geometry in {self.name}")
        uv = mesh.uv_layers.new(name="Surface")
        for loop, coords in zip(uv.data, self.tex, strict=True):
            loop.uv = coords
        attr = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
        for slot, tint in zip(attr.data, self.tint, strict=True):
            slot.color_srgb = tint
        for label in self.materials:
            mesh.materials.append(
                bpy.data.materials.get(label) or bpy.data.materials.new(label)
            )
        for poly, index in zip(mesh.polygons, self.slots, strict=True):
            poly.material_index = index
            poly.use_smooth = len(poly.vertices) <= 4
        obj = bpy.data.objects.new("SK_" + self.name, mesh)
        bpy.context.collection.objects.link(obj)
        obj.parent = arm
        obj.modifiers.new("Skin", "ARMATURE").object = arm
        groups = {b.name: obj.vertex_groups.new(name=b.name) for b in arm.data.bones}
        for i, weights_by_bone in enumerate(self.bindings):
            total = sum(weights_by_bone.values())
            if not total > 0:
                raise ValueError(f"Invalid skin weights at {self.name} vertex {i}")
            for name, w in weights_by_bone.items():
                if w > 0:
                    groups[name].add([i], w / total, "REPLACE")
        return obj
