"""Import CarveBelfry and CarveMara meshes and sounds into the cooked Belfry folder."""

from pathlib import Path

import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Belfry"
lib = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
edit = u.MaterialEditingLibrary

wave = (
    lib.load_asset(dest + "/M_Wave")
    if lib.does_asset_exist(dest + "/M_Wave")
    else tools.create_asset("M_Wave", dest, u.Material, u.MaterialFactoryNew())
)
edit.delete_all_material_expressions(wave)
light = edit.create_material_expression(wave, u.MaterialExpressionConstant3Vector)
light.set_editor_property("constant", u.LinearColor(3.0, 1.05, 0.18, 1))
edit.connect_material_property(light, "", u.MaterialProperty.MP_EMISSIVE_COLOR)
# The propagating ring ends at the belfry walls, including the shared Tollhouse wall.
wave.set_editor_property("blend_mode", u.BlendMode.BLEND_MASKED)
world = edit.create_material_expression(wave, u.MaterialExpressionWorldPosition)
bounds = edit.create_material_expression(wave, u.MaterialExpressionCustom)
pos = u.CustomInput()
pos.set_editor_property("input_name", "Position")
bounds.set_editor_property("inputs", [pos])
bounds.set_editor_property("output_type", u.CustomMaterialOutputType.CMOT_FLOAT1)
bounds.set_editor_property(
    "code",
    "return all(Position.xy >= float2(4700,-2290)) && all(Position.xy <= float2(6250,-990));",
)
assert edit.connect_material_expressions(world, "", bounds, "Position")
assert edit.connect_material_property(bounds, "", u.MaterialProperty.MP_OPACITY_MASK)
lib.save_loaded_asset(wave, False)
finishes = {
    name: lib.load_asset(f"/Game/{folder}/M_{name}")
    for folder, names in (
        ("Vault", ("Granite", "Iron", "Bronze", "Oak")),
        ("Supplies", ("Paper",)),
        ("Cistern", ("CastBronze",)),
        ("Puzzle", ("Amber",)),
    )
    for name in names
}
finishes["Wave"] = wave
for name in (
    "BurialBell",
    "BellWarden",
    "TollHammer",
    "TollWave",
    "PierCollar",
    "ClerkShelves",
    "MaraHead",
    "ClerkCoat",
    "BurialPeal",
    "HammerCall",
):
    sound = name in ("BurialPeal", "HammerCall")
    task = u.AssetImportTask()
    task.filename = str(root / (name + (".wav" if sound else ".fbx")))
    task.destination_path = dest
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
    tools.import_asset_tasks([task])
    asset = lib.load_asset(task.imported_object_paths[0])
    if not sound:
        for i, slot in enumerate(asset.static_materials):
            asset.set_material(
                i,
                lib.load_asset("/Game/Explorer/Dye")
                if name in ("MaraHead", "ClerkCoat")
                else finishes[str(slot.material_slot_name)],
            )
    lib.save_loaded_asset(asset, False)
