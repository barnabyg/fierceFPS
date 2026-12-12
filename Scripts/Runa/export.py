"""Build the shared rig, save editable Blender source and export selected modules."""

import json
import sys
from pathlib import Path
import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender does not include the repo in its module path until the setup above.
from Runa import body, head, hands, outfit  # noqa: E402

out = Path(sys.argv[sys.argv.index("--") + 1])
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.scene.unit_settings.scale_length = 0.01
arm = body.skeleton()
manifest = {}
for name, module in (("Outfit", outfit), ("Head", head), ("Hands", hands)):
    if name not in sys.argv:
        continue
    part = body.Part(name, out)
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
(out / "materials.json").write_text(json.dumps(manifest), encoding="utf8")
bpy.ops.wm.save_as_mainfile(filepath=str(out / "Runa.blend"))
