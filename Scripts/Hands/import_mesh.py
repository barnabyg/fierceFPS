"""Run with Unreal's PythonScript commandlet after building the FBX files."""

from pathlib import Path

import unreal as ue

dest = "/Game/Supplies"
tools = ue.AssetToolsHelpers.get_asset_tools()
library = ue.EditorAssetLibrary
edit = ue.MaterialEditingLibrary
dye = library.load_asset("/Game/Explorer/Dye")
metal = library.duplicate_asset("/Game/Explorer/Dye", dest + "/Inlay")
for prop, value in [
    (ue.MaterialProperty.MP_METALLIC, 0.38),
    (ue.MaterialProperty.MP_ROUGHNESS, 0.34),
]:
    node = edit.create_material_expression(
        metal, ue.MaterialExpressionConstant, -140, 280 + int(value * 1000)
    )
    node.set_editor_property("r", value)
    edit.connect_material_property(node, "", prop)
# A small fill keeps the coloured inlay readable in deep shadow.
colour = edit.create_material_expression(
    metal, ue.MaterialExpressionVertexColor, -500, 540
)
fill = edit.create_material_expression(metal, ue.MaterialExpressionMultiply, -180, 540)
fill.set_editor_property("const_b", 0.035)
edit.connect_material_expressions(colour, "", fill, "A")
edit.connect_material_property(fill, "", ue.MaterialProperty.MP_EMISSIVE_COLOR)
edit.recompile_material(metal)
library.save_loaded_asset(metal)
variant = (Path(ue.Paths.project_saved_dir()) / "HeldFrost.fbx").exists()
for name in ("HeldFrost",) if variant else ("Grip", "Reach", "HeldSun"):
    task = ue.AssetImportTask()
    task.filename = str(Path(ue.Paths.project_saved_dir()).resolve() / (name + ".fbx"))
    task.destination_path = dest
    task.automated = True
    task.replace_existing = True
    options = ue.FbxImportUI()
    options.import_materials = False
    options.import_textures = False
    options.static_mesh_import_data.vertex_color_import_option = (
        ue.VertexColorImportOption.REPLACE
    )
    options.static_mesh_import_data.auto_generate_collision = False
    options.static_mesh_import_data.generate_lightmap_u_vs = False
    task.options = options
    tools.import_asset_tasks([task])
    mesh = library.load_asset(dest + "/" + name)
    mesh.set_material(0, metal if name.startswith("Held") else dye)
    library.save_loaded_asset(mesh, False)
    ue.log(str(mesh.get_bounds()))
