"""Import CarveCrab.py output with the legacy FBX importer into /Game/Crab."""

from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
finishes = {
    name: u.EditorAssetLibrary.load_asset(f"/Game/{folder}/M_{name}")
    for folder, names in (
        ("Puzzle", ("Amber", "Ivory")),
        ("Vault", ("Iron", "Bronze", "Oak")),
        ("Supplies", ("Hide",)),
        ("Cistern", ("CastBronze",)),
    )
    for name in names
}
for name in (
    "Carapace",
    "GillBed",
    "Pincer",
    "StormHat",
    "Oilskin",
    "FerrymanHead",
    "WreckStrakes",
    "LockWindlass",
    "ShellKnock",
    "ClawSnap",
):
    sound = name in ("ShellKnock", "ClawSnap")
    task = u.AssetImportTask()
    task.filename = str(root / (name + (".wav" if sound else ".fbx")))
    task.destination_path = "/Game/Crab"
    task.automated = True
    task.replace_existing = True
    if not sound:
        opts = u.FbxImportUI()
        opts.static_mesh_import_data.vertex_color_import_option = (
            u.VertexColorImportOption.REPLACE
        )
        opts.import_mesh = True
        opts.import_as_skeletal = False
        opts.import_materials = False
        opts.import_textures = False
        opts.automated_import_should_detect_type = False
        opts.mesh_type_to_import = u.FBXImportType.FBXIT_STATIC_MESH
        opts.static_mesh_import_data.combine_meshes = True
        opts.static_mesh_import_data.auto_generate_collision = False
        opts.static_mesh_import_data.generate_lightmap_u_vs = False
        task.options = opts
    u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    asset = u.EditorAssetLibrary.load_asset(task.imported_object_paths[0])
    if not sound:
        for i, slot in enumerate(asset.static_materials):
            if name in ("Oilskin", "FerrymanHead"):
                asset.set_material(
                    i, u.EditorAssetLibrary.load_asset("/Game/Explorer/Dye")
                )
            else:
                asset.set_material(i, finishes[str(slot.material_slot_name)])
    u.EditorAssetLibrary.save_loaded_asset(asset, False)
