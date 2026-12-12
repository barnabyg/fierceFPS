"""Generate the compiled pose from a validated definition and the actual fitted eyes."""


def literal(value):
    if isinstance(value, list):
        return "{" + ", ".join(map(literal, value)) + "}"
    return str(float(value))


def write(path, figure):
    # The Blender face points along -Y. In the seat frame it faces +X.
    left, right = (figure.face(figure.joint("eye." + side)) for side in "LR")
    x, y, z = figure.fit((left + right) / 2)
    motion = figure.spec["motion"].copy()
    offset = motion.pop("EyeOffset")
    eyes = [
        round(coord + adjustment, 1)
        for coord, adjustment in zip((-y, -x, z), offset, strict=True)
    ]
    pitch = -figure.pose["pitch"] + motion.pop("BindOffset")
    settings = dict(Eyes=eyes, BindPitch=pitch, **motion, **figure.spec["portrait"])
    lines = [
        f"// Generated from Scripts/Humans/{path.stem}.json by Rebuild.ps1.",
        "#pragma once",
        '#include "VaultPresentation.h"',
        "",
        "namespace VaultPresentation",
        "{",
        f"inline FVaultPresentation For{path.stem}()",
        "{",
        "FVaultPresentation Pose;",
    ]
    for key, value in settings.items():
        # Validation limits keys to known pose members and values to finite numbers.
        suffix = "" if isinstance(value, list) else "f"
        lines.append(f"Pose.{key} = {literal(value)}{suffix};")
    lines.extend(["return Pose;", "}", "} // namespace VaultPresentation", ""])
    path.write_text("\n".join(lines), encoding="utf-8", newline="\n")
