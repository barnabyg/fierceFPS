"""Load the original models and tint the existing Vault and Camp PBR maps."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import import_asset, lib, stage, tools, edit  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Village"
materials = {}


def node(kind, x, y, **properties):
    expr = edit.create_material_expression(
        mat, getattr(ue, "MaterialExpression" + kind), x, y
    )
    for key, val in properties.items():
        expr.set_editor_property(key, val)
    return expr


def wire(expr, target, socket, channel=""):
    assert edit.connect_material_expressions(expr, channel, target, socket)


def output(expr, prop, channel=""):
    assert edit.connect_material_property(
        expr, channel, getattr(ue.MaterialProperty, "MP_" + prop)
    )


def finish():
    assert lib.save_loaded_asset(mat, False)


for label, source, brightness in (
    ("Timber", "Vault/medieval_wood", 1.55),
    ("Slate", "Vault/rock_face_03", 1.5),
    ("Lime", "Vault/rock_face_03", 3.6),
    ("Grass", "Vault/mossy_stone_wall", 2.3),
    ("Bark", "Camp/pine_bark", 1.3),
    ("Paint", None, 1.0),
    ("Needles", "Needles", 1.5),
    ("Peaks", "Vault/rock_face_03", 1.45),
    ("Paving", "Vault/monastery_stone_floor", 1.4),
):
    mat = materials[label] = tools.create_asset(
        "M_" + label, dest, ue.Material, ue.MaterialFactoryNew()
    )
    color = node("VertexColor", -900, 50)
    if source:
        leaf = label == "Needles"
        tex = (
            import_asset("Needles.png", dest)
            if leaf
            else lib.load_asset("/Game/" + source + "_Diffuse")
        )
        diffuse = node("TextureSample", -900, -300, texture=tex)
        tint = node("Multiply", -600, 0)
        wire(diffuse, tint, "A", "RGB")
        wire(color, tint, "B")
        color = node("Multiply", -400, 0, const_b=brightness)
        wire(tint, color, "A")
        if leaf:
            mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_MASKED)
            mat.set_editor_property("two_sided", True)
            output(diffuse, "OPACITY_MASK", "A")
        else:
            normal = node(
                "TextureSample",
                -500,
                340,
                texture=lib.load_asset("/Game/" + source + "_nor_dx"),
                sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_NORMAL,
            )
            output(normal, "NORMAL", "RGB")
    else:
        mat.set_editor_property("two_sided", True)
    output(color, "BASE_COLOR")
    output(node("Constant", -210, 200, r=0.81), "ROUGHNESS")
    fill = node(
        "Multiply",
        -230,
        -200,
        const_b={"Lime": 0.75, "Paint": 0.68, "Needles": 1.4, "Peaks": 3.8}.get(
            label, 0.59
        ),
    )
    wire(color, fill, "A")
    output(fill, "EMISSIVE_COLOR")
    finish()

mat = materials["Smoke"] = tools.create_asset(
    "M_Smoke", dest, ue.Material, ue.MaterialFactoryNew()
)
mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_TRANSLUCENT)
mat.set_editor_property("shading_model", ue.MaterialShadingModel.MSM_UNLIT)
mat.set_editor_property("two_sided", True)
inputs = []
for name in ["UV", "Seconds"]:
    pin = ue.CustomInput()
    pin.set_editor_property("input_name", name)
    inputs.append(pin)
smoke = node(
    "Custom",
    -350,
    0,
    inputs=inputs,
    code=(Path(__file__).parent / "Smoke.ush").read_text(),
    output_type=ue.CustomMaterialOutputType.CMOT_FLOAT1,
)
wire(node("TextureCoordinate", -640, 0), smoke, "UV")
wire(node("Time", -640, 220), smoke, "Seconds")
output(smoke, "OPACITY")
output(
    node("Constant3Vector", -260, -240, constant=ue.LinearColor(0.82, 0.76, 0.69, 1)),
    "EMISSIVE_COLOR",
)
finish()

for label in ("Moss", "Iron", "Bronze", "Ashlar", "Granite", "Flagstone"):
    materials[label] = lib.load_asset("/Game/Vault/M_" + label)
materials["Glow"] = lib.load_asset("/Game/Camp/M_Glass")
for path in sorted(stage.glob("*.fbx")):
    opts = static_mesh_options()
    opts.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(path.name, dest, opts)
    for i, slot in enumerate(mesh.static_materials):
        mesh.set_material(i, materials[str(slot.material_slot_name)])
    if path.stem in ("Cottage", "Manor", "Wagon", "Stall", "Bench", "Well", "Steps"):
        mesh.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    assert lib.save_loaded_asset(mesh, False)
    ue.log("Village bounds " + path.stem + " " + str(mesh.get_bounding_box()))

wind = import_asset("Breeze.wav", dest)
wind.set_editor_property("looping", True)
assert lib.save_loaded_asset(wind, False)
