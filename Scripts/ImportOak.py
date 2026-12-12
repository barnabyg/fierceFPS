"""Import either the treasury gate or the camp door and chapel bar, reusing the vault kit."""

from pathlib import Path
import unreal as ue

root = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_saved_dir()))
library = ue.EditorAssetLibrary


def put(obj, **values):
    for key, value in values.items():
        obj.set_editor_property(key, value)
    return obj


assets = (
    ("SunFrame", "SunLeft", "SunRight", "SunSwing", "SunLatch")
    if "-TreasuryGate" in ue.SystemLibrary.get_command_line()
    else ("OakFrame", "OakLeaf", "ChapelBar", "OakSwing", "OakLatch")
)
for name in assets:
    sound = name.endswith(("Swing", "Latch"))
    task = put(
        ue.AssetImportTask(),
        filename=str(root / (name + (".wav" if sound else ".fbx"))),
        destination_path="/Game/Puzzle",
        automated=True,
        replace_existing=True,
        save=sound,
    )
    if not sound:
        options = put(
            ue.FbxImportUI(),
            import_mesh=True,
            import_as_skeletal=False,
            import_materials=False,
            import_textures=False,
            automated_import_should_detect_type=False,
            mesh_type_to_import=ue.FBXImportType.FBXIT_STATIC_MESH,
        )
        put(
            options.static_mesh_import_data,
            combine_meshes=True,
            auto_generate_collision=False,
            generate_lightmap_u_vs=False,
        )
        put(task, options=options)
    ue.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    assert list(task.imported_object_paths) == [f"/Game/Puzzle/{name}.{name}"]
    if not sound:
        mesh = library.load_asset(task.imported_object_paths[0])
        for index, slot in enumerate(mesh.get_editor_property("static_materials")):
            finish = str(slot.material_slot_name).split(".")[0]
            material = library.load_asset("/Game/Vault/M_" + finish)
            assert material
            mesh.set_material(index, material)
        library.save_loaded_asset(mesh, False)
        ue.log(name + " " + str(mesh.get_bounding_box()))
