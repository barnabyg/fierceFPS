"""Run with Unreal's PythonScript commandlet after building the FBX files."""

from pathlib import Path

import unreal as ue

dest = "/Game/Explorer"
tools = ue.AssetToolsHelpers.get_asset_tools()
library = ue.EditorAssetLibrary
edit = ue.MaterialEditingLibrary
mat = (
    library.load_asset(dest + "/Dye")
    if library.does_asset_exist(dest + "/Dye")
    else tools.create_asset("Dye", dest, ue.Material, ue.MaterialFactoryNew())
)
edit.delete_all_material_expressions(mat)
color = edit.create_material_expression(mat, ue.MaterialExpressionVertexColor, -350, 0)
grain = ue.AssetImportTask()
grain.filename = str(Path(ue.Paths.project_saved_dir()).resolve() / "Grain.png")
grain.destination_path = dest
grain.automated = grain.replace_existing = grain.save = True
tools.import_asset_tasks([grain])
texture = edit.create_material_expression(
    mat, ue.MaterialExpressionTextureSample, -700, -280
)
texture.set_editor_property("texture", library.load_asset(dest + "/Grain"))
multiply = edit.create_material_expression(mat, ue.MaterialExpressionMultiply, -180, 0)
edit.connect_material_expressions(color, "", multiply, "A")
edit.connect_material_expressions(texture, "RGB", multiply, "B")
edit.connect_material_property(multiply, "", ue.MaterialProperty.MP_BASE_COLOR)
rough = edit.create_material_expression(mat, ue.MaterialExpressionConstant, -350, 200)
rough.set_editor_property("r", 0.84)
edit.connect_material_property(rough, "", ue.MaterialProperty.MP_ROUGHNESS)
edit.recompile_material(mat)
library.save_loaded_asset(mat)
for name in ("Seat", "Mantle", "Hood"):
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
    mesh.set_material(0, mat)
    library.save_loaded_asset(mesh, False)
    ue.log(str(mesh.get_bounds()))
