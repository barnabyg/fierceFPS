"""Render the camp and treasury FBX props as transparent inventory portraits."""

import math
import sys
from pathlib import Path

import bpy
from mathutils import Vector

out = Path.cwd() / "Saved"
palette = {
    "Hide": (0.105, 0.027, 0.016),
    "Paper": (0.70, 0.51, 0.28),
    "Ruby": (0.44, 0.009, 0.025),
    "Bronze": (0.55, 0.29, 0.09),
    "Oak": (0.16, 0.064, 0.023),
    "Silver": (0.65, 0.76, 0.83),
    "Iron": (0.13, 0.16, 0.18),
    "Ice": (0.04, 0.65, 0.76),
}


def portrait(name, view, roll):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.wm.fbx_import(filepath=str(out / f"{name}.fbx"))
    objects = [o for o in bpy.context.scene.objects if o.type == "MESH"]
    corners = [o.matrix_world @ Vector(p) for o in objects for p in o.bound_box]
    center = sum(corners, Vector()) / len(corners)
    for mat in bpy.data.materials:
        base = mat.name.split(".")[0]
        if base not in palette:
            continue
        shader = mat.node_tree.nodes.get("Principled BSDF")
        shader.inputs["Base Color"].default_value = (*palette[base], 1)
        shader.inputs["Metallic"].default_value = (
            0.68 if base in ("Bronze", "Iron", "Silver") else 0.08
        )
        shader.inputs["Roughness"].default_value = 0.31 if base != "Paper" else 0.68

    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 24
    scene.cycles.use_denoising = True
    scene.render.film_transparent = True
    scene.render.resolution_x = scene.render.resolution_y = 512
    scene.render.resolution_percentage = 100
    scene.world = bpy.data.worlds.new("Studio")
    scene.world.color = (0.32, 0.32, 0.32)
    bpy.ops.object.camera_add(location=center + Vector(view).normalized() * 3)
    camera = bpy.context.object
    camera.rotation_euler = (
        (center - camera.location).to_track_quat("-Z", "Y").to_euler()
    )
    camera.rotation_euler.rotate_axis("Z", math.radians(roll))
    scene.camera = camera
    camera.data.type = "ORTHO"
    bpy.context.view_layer.update()
    points = [camera.matrix_world.inverted() @ p for p in corners]
    camera.data.ortho_scale = 2.16 * max(max(abs(p.x), abs(p.y)) for p in points)
    for position, energy, size in [
        ((1, -2, 3), 330, 2),
        ((-2, 1, 2), 270, 1.5),
        ((1, 2, 1), 140, 1),
    ]:
        bpy.ops.object.light_add(type="AREA", location=center + Vector(position))
        light = bpy.context.object
        light.rotation_euler = (
            (center - light.location).to_track_quat("-Z", "Y").to_euler()
        )
        light.data.energy = energy
        light.data.size = size
    scene.render.filepath = str(out / f"Portrait{name}.png")
    bpy.ops.render.render(write_still=True)


if "--chapel" in sys.argv:
    palette["Glaze"] = (0.015, 0.27, 0.26)
    portrait("RootPhial", (0.4, -1, 0.32), -8)
elif "--shield" in sys.argv:
    portrait("RoundShield", (0.22, -0.53, 1), -16)
elif "--axe" in sys.argv:
    portrait("HandAxe", (0.15, -0.35, 1), -34)
elif "--dagger" in sys.argv:
    portrait("Dagger", (0, -0.45, 1), -38)
else:
    portrait("FieldBook", (0.45, -0.68, 1), -16)
    portrait("Flask", (0.4, -1, 0.32), -8)
    portrait("Sunbrand", (0, -0.48, 1), -36)
    portrait("Namesake", (-1, -0.3, 0.28), 0)
