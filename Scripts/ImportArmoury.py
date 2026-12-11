"""Import CarveArmoury's FBX meshes and spatial cues in the project editor."""

from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Armoury"
lib = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
for name in (
    "Harness",
    "Sallet",
    "Vambrace",
    "WatchShield",
    "FlangedMace",
    "RackGrille",
    "Forge",
    "IronWatch",
    "IronDraw",
):
    sound = name in ("IronWatch", "IronDraw")
    task = u.AssetImportTask()
    task.filename = str(root / (name + (".wav" if sound else ".fbx")))
    task.destination_path = dest
    task.automated = True
    task.replace_existing = True
    if not sound:
        options = u.FbxImportUI()
        options.automated_import_should_detect_type = False
        options.mesh_type_to_import = u.FBXImportType.FBXIT_STATIC_MESH
        options.import_as_skeletal = False
        options.import_materials = False
        options.import_textures = False
        options.static_mesh_import_data.combine_meshes = True
        options.static_mesh_import_data.auto_generate_collision = name == "RackGrille"
        options.static_mesh_import_data.generate_lightmap_u_vs = False
        task.options = options
    tools.import_asset_tasks([task])
    asset = lib.load_asset(task.imported_object_paths[0])
    if not sound:
        for i, slot in enumerate(asset.get_editor_property("static_materials")):
            material = str(slot.material_slot_name).split(".")[0]
            folder = "Supplies" if material == "Hide" else "Vault"
            asset.set_material(i, lib.load_asset(f"/Game/{folder}/M_{material}"))
    lib.save_loaded_asset(asset, False)
