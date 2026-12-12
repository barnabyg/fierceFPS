"""Build the shared rig, save editable Blender source and export selected modules."""

import json
import sys
from pathlib import Path
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender does not include the repo in its module path until the setup above.
from Humans import body, head, hands, outfit, definition, presentation, fitting  # noqa: E402

folder, speaker, *parts = sys.argv[sys.argv.index("--") + 1 :]
out = Path(folder)
spec = definition.load(Path(__file__).with_name(speaker + ".json"))
fitting.stage(speaker, spec, parts, out)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.scene.unit_settings.scale_length = 0.01
figure = body.Figure(spec)
presentation.write(out / (speaker + ".h"), figure)
arm = body.skeleton(figure)
manifest = {}
for name, module in (("Outfit", outfit), ("Head", head), ("Hands", hands)):
    if name not in parts:
        continue
    part = body.Part(name, out, figure)
    module.build(part)
    mesh = part.build(arm)
    manifest[name] = part.materials
    bpy.ops.object.select_all(action="DESELECT")
    arm.select_set(True)
    mesh.select_set(True)
    bpy.ops.export_scene.fbx(
        filepath=str(out / (name + ".fbx")),
        use_selection=True,
        colors_type="LINEAR",
        mesh_smooth_type="FACE",
        add_leaf_bones=False,
        bake_anim=False,
    )
(out / "materials.json").write_text(
    json.dumps({"speaker": speaker, "parts": manifest}), encoding="utf8"
)
bpy.ops.wm.save_as_mainfile(filepath=str(out / (speaker + ".blend")))
