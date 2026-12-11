from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Keeper"
tools = u.AssetToolsHelpers.get_asset_tools()
lib = u.EditorAssetLibrary

if lib.does_directory_exist(dest) and lib.list_assets(dest):
    raise RuntimeError(
        "Rebuild in a separate checkout with an empty Content/Keeper directory"
    )


def put(obj, **values):
    for key, value in values.items():
        obj.set_editor_property(key, value)
    return obj


def load(name, options=None):
    task = put(
        u.AssetImportTask(),
        filename=str(root / name),
        destination_path=dest,
        automated=True,
        replace_existing=True,
        save=False,
    )
    if options:
        put(task, options=options)
    tools.import_asset_tasks([task])
    return lib.load_asset(task.imported_object_paths[0])


mats = {
    name: lib.load_asset("/Game/" + folder + "/M_" + name)
    for folder, names in [
        ("Vault", ("Granite", "Ashlar", "Bronze", "Iron")),
        ("Puzzle", ("Amber", "Ivory", "Glaze")),
        ("Supplies", ("Hide",)),
    ]
    for name in names
}
for name in ("Wake", "Call", "Fall", "Breath"):
    lib.save_loaded_asset(load(name + ".wav"), False)

for name in ("Shroud", "Crown", "Hand", "Bier", "Eclipse"):
    opts = put(
        u.FbxImportUI(),
        import_mesh=True,
        import_as_skeletal=False,
        import_materials=False,
        import_textures=False,
        automated_import_should_detect_type=False,
        mesh_type_to_import=u.FBXImportType.FBXIT_STATIC_MESH,
    )
    put(
        opts.static_mesh_import_data,
        combine_meshes=True,
        auto_generate_collision=False,
        generate_lightmap_u_vs=False,
    )
    mesh = load(name + ".fbx", opts)
    for index, slot in enumerate(mesh.get_editor_property("static_materials")):
        mesh.set_material(index, mats[str(slot.material_slot_name).split(".")[0]])
    put(
        mesh.get_editor_property("body_setup"),
        collision_trace_flag=u.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE,
    )
    lib.save_loaded_asset(mesh, False)
    u.log("Vault bounds " + name + " " + str(mesh.get_bounding_box()))
