"""Only install local edits against the rig and clothing fitted by the last build."""

import json
from pathlib import Path


def local_choices(spec):
    # A new choice is shared until its use in geometry, weights and materials
    # is known. In particular, age affects both the face and the knuckles.
    head = {
        "shape.jaw",
        "shape.nose",
        "shape.crook",
        "shape.cheeks",
        "shape.mouth",
        "shape.brows",
        "hair.style",
        "hair.tint",
        "hair.brow",
        "skin.face",
        "skin.lines",
        "skin.iris",
        "skin.freckles",
        "skin.flush",
        "skin.detail",
        "layers.cap",
        "layers.storm-brim",
        "accessories.spectacles",
        "accessories.fillet",
    }
    if not spec["shape"]["age"]:
        head.add("skin.roughness")
    outfit = {
        "pose.seat",
        "layers.mantle",
        "layers.scarf",
        "accessories.bag",
        "accessories.clasp",
        "accessories.tally-chain",
    }
    if spec["pose"]["arms"] == "supported":
        # No cloth/leather cuff. The head may still use the same finishes.
        if not (
            {"cap", "storm-brim"} & set(spec["layers"])
            or {"spectacles", "fillet"} & set(spec["accessories"])
        ):
            outfit.update({"finishes.wool", "finishes.leather", "finishes.brass"})
    return {"Head": head, "Hands": {"skin.hands"}, "Outfit": outfit}


def stage(speaker, spec, parts, out):
    choices = {"version": spec["version"]}
    for group in ("shape", "hair", "skin", "pose", "finishes"):
        for key, value in spec[group].items():
            choices[f"{group}.{key}"] = value
    for group in ("layers", "accessories"):
        for item in spec[group]:
            choices[f"{group}.{item}"] = True

    filename = speaker + ".json"
    if set(parts) != {"Head", "Outfit", "Hands"}:
        installed = Path(__file__).with_name("Fitted") / filename
        if not installed.is_file():
            raise ValueError(f"{speaker} needs a full build before a part edit")
        previous = json.loads(installed.read_text(encoding="utf-8"))
        local = local_choices(spec)
        allowed = local[parts[0]] if parts else set()
        for key in sorted((choices.keys() | previous.keys()) - allowed):
            if choices.get(key) != previous.get(key):
                raise ValueError(
                    f"{speaker}.{key} changed outside the selected part. "
                    f"Rebuild all of {speaker} or restore this choice."
                )

    # One choice per line. Keep the snapshot with the cooked art in source control.
    lines = [
        f"  {json.dumps(k)}: {json.dumps(v, sort_keys=True)}"
        for k, v in sorted(choices.items())
    ]
    (out / filename).write_text(
        "{\n" + ",\n".join(lines) + "\n}\n", encoding="utf-8", newline="\n"
    )
