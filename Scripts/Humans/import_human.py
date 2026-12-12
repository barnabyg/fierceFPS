"""Unreal 5.9 commandlet. Import into a disposable project with only the shared skeleton."""

from pathlib import Path
import json
import unreal as ue

tools = ue.AssetToolsHelpers.get_asset_tools()
lib = ue.EditorAssetLibrary
edit = ue.MaterialEditingLibrary
stage = Path(ue.Paths.project_saved_dir()).resolve()
manifest = json.loads((stage / "materials.json").read_text())
root = "/Game/" + manifest["speaker"]
skeleton_path = root + "/Outfit/Outfit_Skeleton"


def import_asset(filename, dest, options=None):
    task = ue.AssetImportTask()
    task.filename = str(stage / filename)
    task.destination_path = dest
    task.automated = True
    task.save = True
    if options:
        task.options = options
    tools.import_asset_tasks([task])
    asset = lib.load_asset(dest + "/" + Path(filename).stem)
    if not asset:
        raise RuntimeError(f"Missing import {filename} in {dest}")
    return asset


def material(dest, label, roughness, metallic, texture, masked, normal):
    mat = tools.create_asset("M_" + label, dest, ue.Material, ue.MaterialFactoryNew())

    def connect(node, output, prop):
        if not edit.connect_material_property(node, output, prop):
            raise RuntimeError(f"Cannot connect {dest}/M_{label} to {prop}")

    def sample(name, y, kind):
        filename = Path(dest).name + "/" + name + ".png"
        if not (stage / filename).exists():
            filename = name + ".png"
        path = dest + "/" + name
        tex = (
            lib.load_asset(path)
            if lib.does_asset_exist(path)
            else import_asset(filename, dest)
        )
        if kind != "COLOR":
            tex.set_editor_property(
                "compression_settings",
                ue.TextureCompressionSettings.TC_NORMALMAP
                if kind == "NORMAL"
                else ue.TextureCompressionSettings.TC_MASKS,
            )
            tex.set_editor_property("srgb", False)
            lib.save_loaded_asset(tex)
        node = edit.create_material_expression(
            mat, ue.MaterialExpressionTextureSample, -700, y
        )
        node.set_editor_property("texture", tex)
        node.set_editor_property(
            "sampler_type", getattr(ue.MaterialSamplerType, "SAMPLERTYPE_" + kind)
        )
        return node

    color = edit.create_material_expression(
        mat, ue.MaterialExpressionVertexColor, -650, 0
    )
    if texture:
        diffuse = sample(texture, -320, "COLOR")
        multiply = edit.create_material_expression(
            mat, ue.MaterialExpressionMultiply, -300, 0
        )
        if not edit.connect_material_expressions(color, "", multiply, "A"):
            raise RuntimeError(f"Cannot connect vertex colour in {dest}/M_{label}")
        if not edit.connect_material_expressions(diffuse, "RGB", multiply, "B"):
            raise RuntimeError(f"Cannot connect {texture} in {dest}/M_{label}")
        color = multiply
        if masked:
            mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_MASKED)
            mat.set_editor_property("two_sided", True)
            connect(diffuse, "A", ue.MaterialProperty.MP_OPACITY_MASK)
    connect(color, "", ue.MaterialProperty.MP_BASE_COLOR)
    if normal:
        connect(sample(normal, 500, "NORMAL"), "RGB", ue.MaterialProperty.MP_NORMAL)
    for y, value, prop in (
        (200, roughness, ue.MaterialProperty.MP_ROUGHNESS),
        (400, metallic, ue.MaterialProperty.MP_METALLIC),
    ):
        if isinstance(value, str):
            connect(sample(value, y, "MASKS"), "R", prop)
        else:
            node = edit.create_material_expression(
                mat, ue.MaterialExpressionConstant, -300, y
            )
            node.set_editor_property("r", value)
            connect(node, "", prop)
    mat.set_editor_property("used_with_skeletal_mesh", True)
    return mat


for name, slots in manifest["parts"].items():
    dest = root + "/" + name
    materials = {key: material(dest, key, **props) for key, props in slots.items()}
    for mat in materials.values():
        lib.save_loaded_asset(mat, False)
    options = ue.FbxImportUI()
    options.import_mesh = True
    options.import_as_skeletal = True
    options.mesh_type_to_import = ue.FBXImportType.FBXIT_SKELETAL_MESH
    options.automated_import_should_detect_type = False
    options.import_materials = False
    options.import_textures = False
    options.import_animations = False
    options.create_physics_asset = False
    options.skeletal_mesh_import_data.vertex_color_import_option = (
        ue.VertexColorImportOption.REPLACE
    )
    options.skeletal_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    if lib.does_asset_exist(skeleton_path):
        options.skeleton = lib.load_asset(skeleton_path)
    mesh = import_asset(name + ".fbx", dest, options)
    shared = lib.load_asset(skeleton_path)
    if not mesh or not shared or mesh.get_editor_property("skeleton") != shared:
        raise RuntimeError(f"{name} failed to import with {skeleton_path}")
    if not options.skeleton:
        lib.save_loaded_asset(shared, False)
    assigned = []
    for slot in mesh.get_editor_property("materials"):
        material_name = str(slot.get_editor_property("material_slot_name"))
        slot.set_editor_property("material_interface", materials[material_name])
        assigned.append(slot)
    if not assigned:
        raise RuntimeError(f"No materials on {dest}")
    mesh.set_editor_property("materials", assigned)
    for slot in mesh.get_editor_property("materials"):
        material_name = str(slot.get_editor_property("material_slot_name"))
        if slot.get_editor_property("material_interface") != materials[material_name]:
            raise RuntimeError(f"Failed to assign {name} material {material_name}")
    if not lib.save_loaded_asset(mesh, False):
        raise RuntimeError(f"Cannot save {dest}")
    ue.log(str(mesh.get_bounds()))
