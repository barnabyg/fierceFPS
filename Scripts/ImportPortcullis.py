"""Build the moving rack cage and its stationary guide assembly."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Unreal needs the local import modules on its path until packaged.
from VaultFinishes import import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Armoury"
for name in ("RackGrille", "RackGuides"):
    opts = static_mesh_options()
    # A single convex blocker travels with the portcullis and prevents looting through the bars.
    opts.static_mesh_import_data.auto_generate_collision = name == "RackGrille"
    mesh = import_asset(name + ".fbx", dest, opts)
    for i, slot in enumerate(mesh.static_materials):
        metal = {"Iron": "Steel", "Bronze": "Brass"}.get(str(slot.material_slot_name))
        material = lib.load_asset(
            f"{dest}/Sentinel/M_{metal}"
            if metal
            else f"/Game/Vault/M_{slot.material_slot_name}"
        )
        assert material
        mesh.set_material(i, material)
    assert lib.save_loaded_asset(mesh, False)
    ue.log(name + " " + str(mesh.get_bounding_box()))
for name in ("RackChain", "RackStop"):
    import_asset(name + ".wav", dest)
