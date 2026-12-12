"""Validate all plate meshes and material bindings in the disposable Unreal project."""

from pathlib import Path
import sys
import json
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import import_asset, lib, material, stage  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

manifest = json.loads((stage / "materials.json").read_text())
dest = "/Game/" + manifest["folder"]
slots = {}
for name, settings in manifest["slots"].items():
    mat = material(dest, name, **settings, skinned=False)
    if not lib.save_loaded_asset(mat, False):
        raise RuntimeError(f"Could not save {name} in {dest}")
    slots[name] = mat
for name in manifest["meshes"]:
    options = static_mesh_options()
    options.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(name + ".fbx", dest, options)
    if not mesh.static_materials or mesh.get_bounds().sphere_radius < 1:
        raise RuntimeError(f"Invalid plate {name} in {dest}")
    for i, slot in enumerate(mesh.static_materials):
        key = str(slot.material_slot_name)
        mesh.set_material(i, slots[key])
        if mesh.get_material(i) != slots[key]:
            raise RuntimeError(f"Unbound {key} on {name} in {dest}")
    if not lib.save_loaded_asset(mesh, False):
        raise RuntimeError(f"Could not save {name} in {dest}")
