"""UE Python commandlet. Run after ShapeCamp and CampSounds."""

from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Camp"
tools = u.AssetToolsHelpers.get_asset_tools()
lib = u.EditorAssetLibrary
edit = u.MaterialEditingLibrary
if lib.does_directory_exist(dest):
    raise RuntimeError("Use a blank staging project without Content/Camp")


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


def material(name):
    return tools.create_asset("M_" + name, dest, u.Material, u.MaterialFactoryNew())


def node(kind, x, y, **kwargs):
    return put(edit.create_material_expression(mat, kind, x, y), **kwargs)


def connect(expr, channel, prop):
    assert edit.connect_material_property(
        expr, channel, getattr(u.MaterialProperty, "MP_" + prop)
    )


def finish():
    edit.recompile_material(mat)
    lib.save_loaded_asset(mat, False)


materials = {}
for source in (
    "stone_fire_pit",
    "wooden_lantern_01",
    "rock_moss_set_01",
    "wooden_bucket_01",
    "wooden_crate_01",
    "pine_bark",
):
    mat = materials[source] = material(source)
    for i, suffix in enumerate(("Diffuse", "nor_dx", "arm")):
        tex = load(source + "_" + suffix + ".jpg")
        if i:
            put(
                tex,
                srgb=False,
                compression_settings=(
                    u.TextureCompressionSettings.TC_NORMALMAP
                    if i == 1
                    else u.TextureCompressionSettings.TC_MASKS
                ),
            )
        lib.save_loaded_asset(tex)
        expr = node(
            u.MaterialExpressionTextureSample,
            -500,
            i * 300,
            texture=tex,
            sampler_type=getattr(
                u.MaterialSamplerType, "SAMPLERTYPE_" + ("COLOR", "NORMAL", "MASKS")[i]
            ),
        )
        if source == "pine_bark" and i == 0:
            char = node(u.MaterialExpressionMultiply, -230, 0, const_b=0.095)
            assert edit.connect_material_expressions(expr, "RGB", char, "A")
            connect(char, "", "BASE_COLOR")
        elif i == 2:
            for c, p in zip("RGB", ("AMBIENT_OCCLUSION", "ROUGHNESS", "METALLIC")):
                connect(expr, c, p)
        else:
            connect(expr, "RGB", "NORMAL" if i else "BASE_COLOR")
    finish()

for name, colour in {
    "Glass": (4, 1.1, 0.13),
    "Ember": (22, 2, 0.06),
    "Dust": (0.6, 0.54, 0.43),
}.items():
    mat = material(name)
    put(mat, shading_model=u.MaterialShadingModel.MSM_UNLIT)
    if name in ("Ember", "Dust"):
        put(
            mat,
            used_with_instanced_static_meshes=True,
            blend_mode=u.BlendMode.BLEND_ADDITIVE,
            enable_responsive_aa=True,
        )
    connect(
        node(
            u.MaterialExpressionConstant3Vector,
            -300,
            0,
            constant=u.LinearColor(*colour, 1),
        ),
        "",
        "EMISSIVE_COLOR",
    )
    finish()
    materials["wooden_lantern_01_glass" if name == "Glass" else name] = mat

mat = material("Flame")
put(
    mat,
    shading_model=u.MaterialShadingModel.MSM_UNLIT,
    blend_mode=u.BlendMode.BLEND_ADDITIVE,
    two_sided=True,
)
inputs = [put(u.CustomInput(), input_name=n) for n in ("Coord", "Seconds")]
code = (Path(__file__).parent / "Flame.ush").read_text()
flame = node(
    u.MaterialExpressionCustom,
    -330,
    0,
    inputs=inputs,
    code=code,
    output_type=u.CustomMaterialOutputType.CMOT_FLOAT3,
)
for kind, pin, y in [
    (u.MaterialExpressionTextureCoordinate, "Coord", 0),
    (u.MaterialExpressionTime, "Seconds", 220),
]:
    assert edit.connect_material_expressions(node(kind, -650, y), "", flame, pin)
connect(flame, "", "EMISSIVE_COLOR")
finish()

for name in (
    "Bucket",
    "Crate",
    "Billet",
    "Hearth",
    "Lantern",
    "Rubble0",
    "Rubble1",
    "Rubble2",
):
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
        mesh.set_material(index, materials[str(slot.material_slot_name)])
    lib.save_loaded_asset(mesh, False)
    u.log("Camp bounds " + name + " " + str(mesh.get_bounding_box()))

for name in ("Crackle", "Draught", "Gallery", "Step0", "Step1", "Step2", "Step3"):
    wave = load(name + ".wav")
    if not name.startswith("Step"):
        put(
            wave,
            looping=True,
            virtualization_mode=u.VirtualizationMode.PLAY_WHEN_SILENT,
        )
    lib.save_loaded_asset(wave, False)
