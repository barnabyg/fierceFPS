"""Unreal Editor Python commandlet. Import the cistern carvings with metric UVs and walkable collision."""

from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Cistern"
tools = u.AssetToolsHelpers.get_asset_tools()
lib = u.EditorAssetLibrary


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


edit = u.MaterialEditingLibrary


def surface(name):
    path = dest + "/" + name
    if lib.does_asset_exist(path):
        material = lib.load_asset(path)
        edit.delete_all_material_expressions(material)
        return material
    return tools.create_asset(name, dest, u.Material, u.MaterialFactoryNew())


def node(material, kind, x, y, **values):
    return put(edit.create_material_expression(material, kind, x, y), **values)


def output(expr, channel, prop):
    assert edit.connect_material_property(
        expr, channel, getattr(u.MaterialProperty, "MP_" + prop)
    )


# A cast body weathers differently from the chased bronze bands. World position
# keeps the mottling continuous around the bell's entire circumference.
bell = surface("M_CastBronze")
pattern = node(
    bell,
    u.MaterialExpressionNoise,
    -600,
    0,
    scale=0.18,
    levels=3,
    output_min=0,
    output_max=1,
)
colour = node(bell, u.MaterialExpressionLinearInterpolate, -120, 0)
for y, pin, rgb in (
    (-220, "A", (0.043, 0.105, 0.085)),
    (160, "B", (0.49, 0.24, 0.071)),
):
    tone = node(
        bell,
        u.MaterialExpressionConstant3Vector,
        -430,
        y,
        constant=u.LinearColor(*rgb, 1),
    )
    assert edit.connect_material_expressions(tone, "", colour, pin)
assert edit.connect_material_expressions(pattern, "", colour, "Alpha")
output(colour, "", "BASE_COLOR")
output(node(bell, u.MaterialExpressionConstant, -120, 230, r=0.73), "", "METALLIC")
output(node(bell, u.MaterialExpressionConstant, -120, 320, r=0.43), "", "ROUGHNESS")
edit.recompile_material(bell)
lib.save_loaded_asset(bell, False)

water = surface("M_StillWater")
put(
    water,
    blend_mode=u.BlendMode.BLEND_TRANSLUCENT,
    translucency_lighting_mode=u.TranslucencyLightingMode.TLM_SURFACE_PER_PIXEL_LIGHTING,
    two_sided=True,
)
output(
    node(
        water,
        u.MaterialExpressionConstant3Vector,
        -200,
        -170,
        constant=u.LinearColor(0.014, 0.072, 0.064, 1),
    ),
    "",
    "BASE_COLOR",
)
for y, prop, value in (
    (0, "OPACITY", 0.49),
    (100, "ROUGHNESS", 0.19),
    (200, "SPECULAR", 0.60),
):
    output(node(water, u.MaterialExpressionConstant, -200, y, r=value), "", prop)
edit.recompile_material(water)
lib.save_loaded_asset(water, False)

for name in (
    "DrumBay",
    "BlindWall",
    "Causeway",
    "FoundersBell",
    "BladeRest",
    "Crossing",
    "BasinWater",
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
        slot_name = str(slot.material_slot_name).split(".")[0]
        material = lib.load_asset("/Game/Vault/M_" + slot_name)
        if name == "FoundersBell" and slot_name == "Bronze":
            material = bell
        if name == "BasinWater":
            material = water
        mesh.set_material(index, material)
    put(
        mesh.get_editor_property("body_setup"),
        collision_trace_flag=u.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE,
    )
    lib.save_loaded_asset(mesh, False)
    u.log("Vault bounds " + name + " " + str(mesh.get_bounding_box()))
