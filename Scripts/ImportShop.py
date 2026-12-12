"""Import the cottage hinge meshes and audio in a disposable Unreal project."""

import sys
from pathlib import Path
import unreal as ue

# Embedded Blender and Unreal need this path before local imports until these modules are packaged.
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Puzzle"
for name in ("CottageFrame", "CottageLeaf", "Provisions"):
    opts = static_mesh_options()
    opts.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(name + ".fbx", dest, opts)
    for i, slot in enumerate(mesh.static_materials):
        label = str(slot.material_slot_name)
        path = (
            "/Game/Village/M_"
            if label in {"Slate", "Timber", "Paint", "Lime"}
            else "/Game/Vault/M_"
        )
        mat = lib.load_asset("/Game/Camp/M_Glass" if label == "Glow" else path + label)
        assert mat
        mesh.set_material(i, mat)
    if name == "Provisions":
        mesh.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    assert lib.save_loaded_asset(mesh, False)
    ue.log(name + " " + str(mesh.get_bounding_box()))
for name in ("CottageSwing", "CottageLatch"):
    import_asset(name + ".wav", dest)
