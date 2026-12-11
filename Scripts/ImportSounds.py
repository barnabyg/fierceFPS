"""Import only the one-shots into a blank Unreal staging project."""

from pathlib import Path
import unreal as ue

root = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_saved_dir()))
for folder, names in {
    "Camp": [f"Step{i}" for i in range(6)],
    "Supplies": ["Rush", "Resound", "Chime", "Bruise"],
    "Puzzle": ["Grind", "Lift"],
    "Keeper": ["Wake", "Call", "Fall", "Breath"],
}.items():
    for name in names:
        task = ue.AssetImportTask()
        for key, value in dict(
            filename=str(root / f"{name}.wav"),
            destination_path="/Game/" + folder,
            automated=True,
            replace_existing=True,
            save=True,
        ).items():
            task.set_editor_property(key, value)
        ue.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
        assert list(task.imported_object_paths) == [f"/Game/{folder}/{name}.{name}"]
