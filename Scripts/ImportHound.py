"""Import CarveHound.py output with the legacy FBX importer into /Game/Hound."""

from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
finishes = {
    name: u.EditorAssetLibrary.load_asset(f"/Game/{folder}/M_{name}")
    for folder, names in (
        ("Puzzle", ("Amber", "Ivory")),
        ("Vault", ("Iron", "Bronze")),
        ("Supplies", ("Hide",)),
    )
    for name in names
}
dest = "/Game/Hound"
lib = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
grain = u.AssetImportTask()
grain.filename = str(root / "Brindle.png")
grain.destination_path = dest
grain.automated = grain.replace_existing = grain.save = True
tools.import_asset_tasks([grain])
pelt = (
    lib.load_asset(dest + "/M_Pelt")
    if lib.does_asset_exist(dest + "/M_Pelt")
    else tools.create_asset("M_Pelt", dest, u.Material, u.MaterialFactoryNew())
)
edit = u.MaterialEditingLibrary
edit.delete_all_material_expressions(pelt)
sample = edit.create_material_expression(pelt, u.MaterialExpressionTextureSample)
sample.texture = lib.load_asset(grain.imported_object_paths[0])
edit.connect_material_property(sample, "RGB", u.MaterialProperty.MP_BASE_COLOR)
# The cistern's bell platform is backlit. Keep the brindling legible on the near flank.
fill = edit.create_material_expression(pelt, u.MaterialExpressionMultiply)
fill.set_editor_property("const_b", 0.12)
edit.connect_material_expressions(sample, "RGB", fill, "A")
edit.connect_material_property(fill, "", u.MaterialProperty.MP_EMISSIVE_COLOR)
roughness = edit.create_material_expression(pelt, u.MaterialExpressionConstant)
roughness.r = 0.89
edit.connect_material_property(roughness, "", u.MaterialProperty.MP_ROUGHNESS)
edit.recompile_material(pelt)
lib.save_loaded_asset(pelt, False)
finishes["Pelt"] = pelt
for name in ("Flank", "Mask", "Haunch", "Foreleg", "ClawScrape"):
    sound = name == "ClawScrape"
    task = u.AssetImportTask()
    task.filename = str(root / (name + (".wav" if sound else ".fbx")))
    task.destination_path = dest
    task.automated = True
    task.replace_existing = True
    if not sound:
        opts = u.FbxImportUI()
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
            asset.set_material(i, finishes[str(slot.material_slot_name)])
    u.EditorAssetLibrary.save_loaded_asset(asset, False)
