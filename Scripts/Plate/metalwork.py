"""Profiled plates around a local pivot, centimetres, +X faces the viewer."""

from math import cos, sin, tau
from random import Random
import json

import bpy

from Humans.surfaces import finish
import VaultCuts as cuts


class Foundry:
    """One batch of rigid parts with shared local finishes. Each export resets the pivot."""

    def __init__(self, output):
        self.output = cuts.out = output
        self.rng = Random(721)
        self.slots = {}
        self.scales = {}
        self.meshes = []

    def metal(self, name, tint, wear, roughness, detail, scale, fill, metallic=0.84):
        """Bake the human fitting's brushed grain with a local alloy and tarnish."""
        self.scales[name] = scale
        finish(
            self,
            "brass",
            dict(tint=tint, wear=wear, roughness=roughness, detail=detail),
            label=name,
        )
        self.slots[name].update(fill=fill, metallic=metallic)

    def material(self, name, roughness, metallic=0, texture=None, normal=None):
        self.slots[name] = dict(
            roughness=roughness,
            metallic=metallic,
            texture=texture,
            masked=False,
            normal=normal,
        )
        cuts.materials[name] = bpy.data.materials.get(name) or bpy.data.materials.new(
            name
        )
        return name

    def solid(self, rows, material, tint, exposure=None):
        n = len(rows[0])
        points = [p for row in rows for p in row]
        faces = [list(range(n)), list(range(len(points) - n, len(points)))]
        for start in range(0, len(points) - n, n):
            for i in range(n):
                a, b = start + i, start + (i + 1) % n
                faces.append([a, b, b + n, a + n])
        cuts.solid(points, faces, material, 0, self.scales.get(material, 18))
        mesh = cuts.parts[-1].data
        colors = mesh.color_attributes.new(
            name="Wear", type="BYTE_COLOR", domain="POINT"
        )
        rgb = [int(tint[i : i + 2], 16) / 255 for i in (0, 2, 4)]
        for v, color in zip(mesh.vertices, colors.data, strict=True):
            light = (exposure[v.index // n] if exposure else 1) * self.rng.uniform(
                0.94, 1.06
            )
            # Darken edges turning under the plate, preserving highlights on the roll.
            light *= 0.84 + 0.16 * v.normal.z
            color.color_srgb = tuple(min(1, c * light) for c in rgb) + (1,)
        for face in mesh.polygons:
            face.use_smooth = len({i // n for i in face.vertices}) > 1

    def shell(
        self, profile, material="Steel", tint="dce8f4", *, drop=0, flutes=0, count=32
    ):
        """Rows of (centre X, Y, Z, X radius, Y radius[, exposure]), bottom up."""
        rows = []
        exposure = []
        for x, y, z, rx, ry, *light in profile:
            row = []
            for i in range(count):
                a = tau * i / count
                front = max(0, cos(a))
                r = 1 + flutes * front * cos(a * 12)
                row.append(
                    (x + r * rx * cos(a), y + r * ry * sin(a), z - drop * front**4)
                )
            rows.append(row)
            exposure.append(light[0] if light else 1)
        self.solid(rows, material, tint, exposure)

    def lame(self, centre, radius, height, *, drop=0, material="Steel", tint="dce8f4"):
        """Telescoping plate. Roll and brighten the lip and recess the upper overlap."""
        x, y, z = centre
        a, b = radius
        self.shell(
            [
                (x, y, z, a * 0.87, b * 0.87, 0.48),
                (x, y, z + 0.32, a, b, 1.2),
                (x, y, z + 1.1, a, b, 1.15),
                (x, y, z + 1.55, a * 0.96, b * 0.96, 0.9),
                (x, y, z + height * 0.68, a * 0.91, b * 0.91, 0.82),
                (x, y, z + height, a * 0.83, b * 0.83, 0.48),
            ],
            material,
            tint,
            drop=drop,
        )

    def dome(self, centre, radii, material="Brass", tint="fff4dd", count=12):
        x, y, z = centre
        a, b, c = radii
        self.shell(
            [
                (x, y, z + c * h, a * r, b * r)
                for h, r in [
                    (-0.98, 0.2),
                    (-0.64, 0.77),
                    (0, 1),
                    (0.64, 0.77),
                    (0.98, 0.2),
                ]
            ],
            material,
            tint,
            count=count,
        )

    def rivet(self, centre, radius=1, material="Brass"):
        self.dome(centre, (radius * 0.85, radius, radius), material)

    def export(self, name):
        cuts.export(name)
        self.meshes.append(name)

    def save(self):
        (self.output / "materials.json").write_text(
            json.dumps({"meshes": self.meshes, "slots": self.slots}), encoding="utf8"
        )
