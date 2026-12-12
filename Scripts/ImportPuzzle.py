from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Puzzle"
tools = u.AssetToolsHelpers.get_asset_tools()
lib = u.EditorAssetLibrary
edit = u.MaterialEditingLibrary
seal_only = "-MuralSeal" in u.SystemLibrary.get_command_line()
if not seal_only and lib.does_directory_exist(dest) and lib.list_assets(dest):
    raise RuntimeError(
        "Rebuild in a separate checkout with an empty Content/Puzzle directory"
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


def node(kind, row):
    return edit.create_material_expression(mat, kind, -550, row)


def connect(expr, channel, prop):
    assert edit.connect_material_property(
        expr, channel, getattr(u.MaterialProperty, "MP_" + prop)
    )


mats = {
    name: lib.load_asset("/Game/Vault/M_" + name)
    for name in ("Granite", "Iron", "Bronze", "Ashlar", "Moss")
}
for name, colour in (
    ("Amber", (1, 0.49, 0.09)),
    ("Glaze", (0.008, 0.078, 0.095)),
    ("Ivory", (0.65, 0.54, 0.33)),
):
    if seal_only:
        mats[name] = lib.load_asset(dest + "/M_" + name)
        continue
    mat = tools.create_asset("M_" + name, dest, u.Material, u.MaterialFactoryNew())
    mats[name] = mat
    grain = put(
        node(u.MaterialExpressionTextureSample, -380),
        texture=lib.load_asset("/Game/Vault/rock_face_03_Diffuse"),
    )
    normal = put(
        node(u.MaterialExpressionTextureSample, 420),
        texture=lib.load_asset("/Game/Vault/rock_face_03_nor_dx"),
        sampler_type=u.MaterialSamplerType.SAMPLERTYPE_NORMAL,
    )
    connect(normal, "RGB", "NORMAL")

    def tint(rgb, row, prop):
        pigment = put(
            node(u.MaterialExpressionConstant3Vector, row),
            constant=u.LinearColor(*rgb, 1),
        )
        mix = edit.create_material_expression(
            mat, u.MaterialExpressionMultiply, -220, row
        )
        assert edit.connect_material_expressions(grain, "RGB", mix, "A")
        assert edit.connect_material_expressions(pigment, "", mix, "B")
        connect(mix, "", prop)

    tint([v * 4 for v in colour], 0, "BASE_COLOR")
    if name == "Amber":
        tint((2.6, 1.1, 0.18), 210, "EMISSIVE_COLOR")
    edit.recompile_material(mat)
    lib.save_loaded_asset(mat)

meshes: tuple[str, ...] = ("Mural", "Seal")
if not seal_only:
    meshes = ("Stand", "Drum", *meshes)
    # Soft-edged puffs of powdered stone. Fade towards the silhouette of each sphere.
    mat = tools.create_asset("M_Powder", dest, u.Material, u.MaterialFactoryNew())
    put(
        mat,
        shading_model=u.MaterialShadingModel.MSM_UNLIT,
        blend_mode=u.BlendMode.BLEND_TRANSLUCENT,
        used_with_instanced_static_meshes=True,
    )
    connect(
        put(
            node(u.MaterialExpressionConstant3Vector, 0),
            constant=u.LinearColor(0.34, 0.25, 0.14, 1),
        ),
        "",
        "EMISSIVE_COLOR",
    )
    edge = put(node(u.MaterialExpressionFresnel, 160), exponent=1.0)
    centre = edit.create_material_expression(
        mat, u.MaterialExpressionOneMinus, -350, 160
    )
    fade = put(
        edit.create_material_expression(mat, u.MaterialExpressionMultiply, -160, 160),
        const_b=0.14,
    )
    assert edit.connect_material_expressions(edge, "", centre, "")
    assert edit.connect_material_expressions(centre, "", fade, "A")
    connect(fade, "", "OPACITY")
    edit.recompile_material(mat)
    lib.save_loaded_asset(mat)

    for name in ("Grind", "Lift"):
        lib.save_loaded_asset(load(name + ".wav"), False)

for name in meshes:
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
