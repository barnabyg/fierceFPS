"""Import the Blender portraits alongside the cooked supply meshes."""

from pathlib import Path

import unreal

root = Path(
    unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_saved_dir())
)
names = (
    ("Dagger",)
    if "-DaggerAssets" in unreal.SystemLibrary.get_command_line()
    else ("FieldBook", "Flask", "Sunbrand", "Namesake")
)
if "-ChapelAssets" in unreal.SystemLibrary.get_command_line():
    names = ("RootPhial",)
if "-AxeAssets" in unreal.SystemLibrary.get_command_line():
    names = ("HandAxe",)
if "-ShieldAssets" in unreal.SystemLibrary.get_command_line():
    names = ("RoundShield",)
for name in names:
    task = unreal.AssetImportTask()
    task.filename = str(root / f"Portrait{name}.png")
    task.destination_path = "/Game/Supplies"
    task.automated = True
    task.replace_existing = True
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    texture = unreal.load_asset(task.imported_object_paths[0])
    texture.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_UI)
    texture.set_editor_property(
        "compression_settings", unreal.TextureCompressionSettings.TC_EDITOR_ICON
    )
    unreal.EditorAssetLibrary.save_loaded_asset(texture)
