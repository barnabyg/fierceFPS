from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Supplies"
tools = u.AssetToolsHelpers.get_asset_tools()
lib = u.EditorAssetLibrary
edit = u.MaterialEditingLibrary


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


def node(kind, row):
    return edit.create_material_expression(mat, kind, -550, row)


def connect(expr, channel, prop):
    assert edit.connect_material_property(
        expr, channel, getattr(u.MaterialProperty, "MP_" + prop)
    )


mats = {
    name: lib.load_asset("/Game/Vault/M_" + name) for name in ("Oak", "Bronze", "Iron")
}
for name, colour, metallic, roughness in (
    ("Hide", (0.086, 0.018, 0.009), 0, 0.56),
    ("Paper", (0.56, 0.38, 0.17), 0, 0.78),
    ("Ruby", (0.46, 0.002, 0.009), 0.16, 0.17),
    ("Silver", (0.63, 0.68, 0.73), 0.63, 0.28),
):
    if lib.does_asset_exist(dest + "/M_" + name):
        mats[name] = lib.load_asset(dest + "/M_" + name)
        continue
    mat = tools.create_asset("M_" + name, dest, u.Material, u.MaterialFactoryNew())
    mats[name] = mat
    connect(
        put(
            node(u.MaterialExpressionConstant3Vector, 0),
            constant=u.LinearColor(*colour, 1),
        ),
        "",
        "BASE_COLOR",
    )
    connect(put(node(u.MaterialExpressionConstant, 180), r=metallic), "", "METALLIC")
    connect(put(node(u.MaterialExpressionConstant, 340), r=roughness), "", "ROUGHNESS")
    edit.recompile_material(mat)
    lib.save_loaded_asset(mat)

names: tuple[str, ...] = ("Trestle", "FieldBook", "Flask", "Sunbrand")
if "-FerryAssets" in u.SystemLibrary.get_command_line():
    names = ("FerryFitting",)
if "-PassengerRollAssets" in u.SystemLibrary.get_command_line():
    names = ("PassengerRoll",)
if "-BridgeAssets" in u.SystemLibrary.get_command_line():
    names = ("NamesBridge",)
    for stone in ("Ashlar", "Flagstone", "Granite", "Moss"):
        mats[stone] = lib.load_asset("/Game/Vault/M_" + stone)
if "-ChapelAssets" in u.SystemLibrary.get_command_line():
    names = ("RootPhial", "ApseRoots", "WispCalyx")
    mats["Ivory"] = lib.load_asset("/Game/Puzzle/M_Ivory")
    lib.save_loaded_asset(load("RootCall.wav"), False)
    mats["Glaze"] = lib.load_asset("/Game/Puzzle/M_Glaze")
if "-ShieldAssets" in u.SystemLibrary.get_command_line():
    names = ("RoundShield",)
    # The player sees the unlit back of the guard. Keep the grain readable there.
    path = dest + "/M_ShieldOak"
    mat = (
        lib.load_asset(path)
        if lib.does_asset_exist(path)
        else lib.duplicate_asset("/Game/Vault/M_Oak", path)
    )
    fill = edit.get_material_property_input_node(
        mat, u.MaterialProperty.MP_EMISSIVE_COLOR
    )
    if not fill:
        grain = edit.get_material_property_input_node(
            mat, u.MaterialProperty.MP_BASE_COLOR
        )
        fill = node(u.MaterialExpressionMultiply, 640)
        assert edit.connect_material_expressions(grain, "RGB", fill, "A")
        connect(fill, "", "EMISSIVE_COLOR")
    put(fill, const_b=0.14)
    edit.recompile_material(mat)
    lib.save_loaded_asset(mat)
    mats["Oak"] = mat
if "-AxeAssets" in u.SystemLibrary.get_command_line():
    names = ("HandAxe", "HeldAxe")
if "-DaggerAssets" in u.SystemLibrary.get_command_line():
    names = ("Dagger", "HeldDagger")
if "-TreasuryAssets" in u.SystemLibrary.get_command_line():
    names = ("Namesake", "SunSeat", "Standard")
    mats["Granite"] = lib.load_asset("/Game/Vault/M_Granite")
    if not lib.does_asset_exist(dest + "/M_Ice"):
        mat = tools.create_asset("M_Ice", dest, u.Material, u.MaterialFactoryNew())
        connect(
            put(
                node(u.MaterialExpressionConstant3Vector, 0),
                constant=u.LinearColor(0.04, 2.8, 3.8, 1),
            ),
            "",
            "EMISSIVE_COLOR",
        )
        edit.recompile_material(mat)
        lib.save_loaded_asset(mat)
    mats["Ice"] = lib.load_asset(dest + "/M_Ice")

for name in names:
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
