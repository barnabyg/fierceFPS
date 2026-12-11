"""Import CarveInkMoth.py output with the legacy FBX importer into /Game/Registry."""

from pathlib import Path
import sys
import unreal as u

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from VaultFbx import static_mesh_options  # noqa: E402

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))
finishes = {
    name: u.EditorAssetLibrary.load_asset(f"/Game/{folder}/M_{name}")
    for folder, names in (
        ("Puzzle", ("Amber", "Ivory", "Glaze")),
        ("Vault", ("Iron", "Bronze", "Oak", "Granite", "Flagstone", "Ashlar")),
        ("Supplies", ("Hide", "Paper")),
    )
    for name in names
}
for name in (
    "MothWing",
    "MothBody",
    "DiveShadow",
    "WingRattle",
    "EddaHead",
    "EddaGown",
    "TabletNiche",
    "EddaVestment",
    "EddaFillet",
    "CageSheave",
):
    sound = name == "WingRattle"
    task = u.AssetImportTask()
    task.filename = str(root / (name + (".wav" if sound else ".fbx")))
    task.destination_path = "/Game/Registry"
    task.automated = True
    task.replace_existing = True
    if not sound:
        task.options = static_mesh_options()
    u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    asset = u.EditorAssetLibrary.load_asset(task.imported_object_paths[0])
    if not sound:
        for i, slot in enumerate(asset.static_materials):
            if name in ("EddaHead", "EddaGown"):
                asset.set_material(
                    i, u.EditorAssetLibrary.load_asset("/Game/Explorer/Dye")
                )
            else:
                asset.set_material(i, finishes[str(slot.material_slot_name)])
    u.EditorAssetLibrary.save_loaded_asset(asset, False)
