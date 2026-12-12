"""Build Unreal finishes in a disposable import project, with assets in Saved/."""

from pathlib import Path
import unreal as ue

tools = ue.AssetToolsHelpers.get_asset_tools()
lib = ue.EditorAssetLibrary
edit = ue.MaterialEditingLibrary
stage = Path(ue.Paths.project_saved_dir()).resolve()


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


def material(
    dest, label, roughness, metallic, texture, masked, normal, *, fill=0, skinned=True
):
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
    if fill:
        # Small local colour contribution in rooms without reflection captures.
        ambient = edit.create_material_expression(
            mat, ue.MaterialExpressionMultiply, -270, -290
        )
        ambient.set_editor_property("const_b", fill)
        if not edit.connect_material_expressions(color, "", ambient, "A"):
            raise RuntimeError(f"Cannot shade {dest}/M_{label}")
        connect(ambient, "", ue.MaterialProperty.MP_EMISSIVE_COLOR)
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
    if skinned:
        mat.set_editor_property("used_with_skeletal_mesh", True)
    return mat
