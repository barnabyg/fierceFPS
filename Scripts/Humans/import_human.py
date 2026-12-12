"""Unreal 5.9 commandlet. Import into a disposable project with only the shared skeleton."""

from pathlib import Path
import json
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import import_asset, lib, material, stage  # noqa: E402

manifest = json.loads((stage / "materials.json").read_text())
root = "/Game/" + manifest["speaker"]
skeleton_path = root + "/Outfit/Outfit_Skeleton"

for name, slots in manifest["parts"].items():
    dest = root + "/" + name
    materials = {key: material(dest, key, **props) for key, props in slots.items()}
    for mat in materials.values():
        lib.save_loaded_asset(mat, False)
    options = ue.FbxImportUI()
    options.import_mesh = True
    options.import_as_skeletal = True
    options.mesh_type_to_import = ue.FBXImportType.FBXIT_SKELETAL_MESH
    options.automated_import_should_detect_type = False
    options.import_materials = False
    options.import_textures = False
    options.import_animations = False
    options.create_physics_asset = False
    options.skeletal_mesh_import_data.vertex_color_import_option = (
        ue.VertexColorImportOption.REPLACE
    )
    options.skeletal_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    if lib.does_asset_exist(skeleton_path):
        options.skeleton = lib.load_asset(skeleton_path)
    mesh = import_asset(name + ".fbx", dest, options)
    shared = lib.load_asset(skeleton_path)
    if not mesh or not shared or mesh.get_editor_property("skeleton") != shared:
        raise RuntimeError(f"{name} failed to import with {skeleton_path}")
    if not options.skeleton:
        lib.save_loaded_asset(shared, False)
    assigned = []
    for slot in mesh.get_editor_property("materials"):
        material_name = str(slot.get_editor_property("material_slot_name"))
        slot.set_editor_property("material_interface", materials[material_name])
        assigned.append(slot)
    if not assigned:
        raise RuntimeError(f"No materials on {dest}")
    mesh.set_editor_property("materials", assigned)
    for slot in mesh.get_editor_property("materials"):
        material_name = str(slot.get_editor_property("material_slot_name"))
        if slot.get_editor_property("material_interface") != materials[material_name]:
            raise RuntimeError(f"Failed to assign {name} material {material_name}")
    if not lib.save_loaded_asset(mesh, False):
        raise RuntimeError(f"Cannot save {dest}")
    ue.log(str(mesh.get_bounds()))
