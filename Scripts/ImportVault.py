"""Unreal Editor Python commandlet. Import the Blender kit and Poly Haven maps."""

from pathlib import Path
import unreal as u

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
dest = "/Game/Vault"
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


mats = {}
for name, source in dict(
    Ashlar="medieval_blocks_03",
    Flagstone="monastery_stone_floor",
    Moss="mossy_stone_wall",
    Oak="medieval_wood",
    Granite="rock_face_03",
    Bronze=None,
    Iron=None,
).items():
    path = dest + "/M_" + name
    if lib.does_asset_exist(path):
        mats[name] = lib.load_asset(path)
        continue
    mat = tools.create_asset("M_" + name, dest, u.Material, u.MaterialFactoryNew())
    mats[name] = mat
    if source:
        for i, suffix in enumerate(("Diffuse", "nor_dx", "arm")):
            tex = load(source + "_" + suffix + ".jpg")
            if suffix == "nor_dx":
                put(
                    tex,
                    compression_settings=u.TextureCompressionSettings.TC_NORMALMAP,
                    srgb=False,
                )
            if suffix == "arm":
                put(
                    tex,
                    compression_settings=u.TextureCompressionSettings.TC_MASKS,
                    srgb=False,
                )
            lib.save_loaded_asset(tex)
            expr = put(
                node(u.MaterialExpressionTextureSample, i * 300),
                texture=tex,
                sampler_type=getattr(
                    u.MaterialSamplerType,
                    ("SAMPLERTYPE_COLOR", "SAMPLERTYPE_NORMAL", "SAMPLERTYPE_MASKS")[i],
                ),
            )
            if suffix == "arm":
                connect(expr, "R", "AMBIENT_OCCLUSION")
                connect(expr, "G", "ROUGHNESS")
                connect(expr, "B", "METALLIC")
            else:
                connect(expr, "RGB", "NORMAL" if i else "BASE_COLOR")
    else:
        colour = (
            (0.42, 0.19, 0.046, 1) if name == "Bronze" else (0.045, 0.049, 0.054, 1)
        )
        connect(
            put(
                node(u.MaterialExpressionConstant3Vector, 0),
                constant=u.LinearColor(*colour),
            ),
            "",
            "BASE_COLOR",
        )
        connect(put(node(u.MaterialExpressionConstant, 180), r=0.72), "", "METALLIC")
        connect(put(node(u.MaterialExpressionConstant, 340), r=0.48), "", "ROUGHNESS")
    edit.recompile_material(mat)
    lib.save_loaded_asset(mat)

for name in ("Bay0", "Bay1", "Portal", "Rib", "Gate", "EndWall"):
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
