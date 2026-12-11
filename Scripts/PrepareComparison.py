import unreal as u
from pathlib import Path

root = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
scratch = Path(__file__).resolve().parents[1] / "Saved"
if root.parent != scratch or not root.name.startswith("Render-"):
    raise RuntimeError("Use CompareRendering.ps1 to prepare a disposable project")

for name in ["Flagstone", "Moss", "Ashlar", "Granite", "Bronze", "Iron", "Oak"]:
    material = u.EditorAssetLibrary.load_asset("/Game/Vault/M_" + name)
    u.MaterialEditingLibrary.set_base_material_usage(
        material, u.MaterialUsage.MATUSAGE_NANITE
    )
    u.MaterialEditingLibrary.recompile_material(material)
    if not u.EditorAssetLibrary.save_loaded_asset(material, False):
        raise RuntimeError(f"Cannot save {name}")

for name in ["Bay0", "Bay1", "Rib", "Portal", "EndWall", "Gate"]:
    mesh = u.EditorAssetLibrary.load_asset("/Game/Vault/" + name)
    settings = mesh.get_editor_property("nanite_settings")
    print("Before", name, settings.get_editor_property("enabled"))
    settings.set_editor_property("enabled", True)
    settings.set_editor_property("fallback_percent_triangles", 1.0)
    settings.set_editor_property("fallback_relative_error", 0.0)
    mesh.set_editor_property("nanite_settings", settings)
    if not u.EditorAssetLibrary.save_loaded_asset(mesh, False):
        raise RuntimeError(f"Cannot save {name}")
    if not mesh.get_editor_property("nanite_settings").get_editor_property("enabled"):
        raise RuntimeError(f"Nanite unavailable for {name}")
    u.log(f"Built Nanite comparison mesh {name}")
