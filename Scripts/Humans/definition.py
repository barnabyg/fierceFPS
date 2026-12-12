"""Validate the artist's named definition before loading geometry or Unreal data."""

import json
import re
from pathlib import Path


def load(path: Path) -> dict:
    if not re.fullmatch("[A-Za-z][A-Za-z0-9]*", path.stem):
        raise ValueError(f"Invalid character name {path.stem!r}")
    spec = json.loads(path.read_text(encoding="utf-8-sig"))

    def check(value, rule, field):
        if isinstance(rule, dict):
            if not isinstance(value, dict):
                raise ValueError(f"{field} needs an object")
            for key in value.keys() - rule.keys():
                raise ValueError(f"Unknown field {field}.{key}")
            for key, child in rule.items():
                check(value.get(key), child, f"{field}.{key}")
            return
        if isinstance(rule, tuple):
            valid = type(value) in (int, float) and rule[0] <= value <= rule[1]
        elif isinstance(rule, list):
            # Fixed-size vectors, or a variable list of points for framing.
            valid = isinstance(value, list) and (
                len(value) == len(rule) if len(rule) > 1 else len(value) <= 16
            )
            if valid:
                for i, item in enumerate(value):
                    check(item, rule[0], f"{field}[{i}]")
        elif rule == "hex":
            valid = isinstance(value, str) and bool(
                re.fullmatch("[0-9a-fA-F]{6}", value)
            )
        elif isinstance(rule, set):
            valid = isinstance(value, str) and value in rule
        else:
            valid = (
                isinstance(value, list)
                and all(isinstance(v, str) and v in rule for v in value)
                and len(set(value)) == len(value)
            )
        if not valid:
            raise ValueError(f"{field} = {value!r}, expected {rule}")

    finish = dict(tint="hex", wear=(0, 1), roughness=(0, 1), detail=(0, 2))
    # Version 1 portraits used the blue-green iris and smooth skin.
    shape = spec.get("shape") if isinstance(spec, dict) else None
    if isinstance(shape, dict):
        shape.setdefault("age", 0)
        shape.setdefault("crook", 0)
    layers = spec.get("layers") if isinstance(spec, dict) else None
    finishes = dict(wool=finish, leather=finish, brass=finish)
    if isinstance(layers, list) and ("oilskin" in layers or "storm-brim" in layers):
        finishes["oilskin"] = finish
    skin = spec.get("skin") if isinstance(spec, dict) else None
    if isinstance(skin, dict):
        skin.setdefault("lines", 0)
        skin.setdefault("iris", "ffffff")
    point = [(-500, 500)] * 3
    rotation = [(-90, 90)] * 3
    rate = (0.1, 3)
    portrait = spec.get("portrait") if isinstance(spec, dict) else None
    if isinstance(portrait, dict):
        portrait.setdefault("Details", [])
    check(
        spec,
        dict(
            version=(1, 1),
            shape=dict(
                age=(0, 1),
                target={"young", "neutral"},
                breadth=(0.85, 1.25),
                jaw=(0.75, 1.35),
                nose=(0.6, 1.6),
                crook=(-1, 1),
                cheeks=(-2, 2),
                mouth=(-2, 2),
                brows=[(-0.5, 0.9)] * 2,
            ),
            skin=dict(
                face="hex",
                lines=(0, 2),
                iris="hex",
                hands="hex",
                freckles=(0, 2),
                flush=(0, 2),
                detail=(0, 2),
                roughness=(0, 1),
            ),
            hair=dict(
                style={"plait", "swept", "coil", "beard", "none"},
                tint="hex",
                brow="hex",
            ),
            pose=dict(
                seat={"crate", "external"},
                knees=[(-54, -28)] * 2,
                pitch=(-15, 12),
                lean=(-6, 10),
                rise=(-4, 7),
                arms={"supported", "resting", "braced"},
            ),
            motion=dict(
                EyeOffset=[(-5, 5)] * 3,
                BindOffset=(-10, 10),
                Rest=rotation,
                HeadBias=rotation,
                Slouch=(-20, 20),
                Phase=(0, 60),
                Tempo=rate,
                BreathRate=rate,
                BlinkRate=rate,
                MotionRange=(0, 2),
                ChestRange=(0, 2),
            ),
            portrait=dict(
                Lens=point,
                Target=point,
                YawOffset=(-90, 90),
                FieldOfView=(20, 120),
                Details=[point],
            ),
            layers=frozenset(
                (
                    "mantle",
                    "scarf",
                    "hood",
                    "cap",
                    "coat",
                    "dress",
                    "oilskin",
                    "storm-brim",
                )
            ),
            accessories=frozenset(
                ("bag", "clasp", "spectacles", "tally-chain", "fillet")
            ),
            finishes=finishes,
        ),
        path.stem,
    )
    if spec["portrait"]["Lens"] == spec["portrait"]["Target"]:
        raise ValueError(f"{path.stem}.portrait.Target must differ from Lens")
    if "clasp" in spec["accessories"] and "mantle" not in spec["layers"]:
        raise ValueError("accessories.clasp needs layers.mantle")
    if "tally-chain" in spec["accessories"] and "coat" not in spec["layers"]:
        raise ValueError(f"{path.stem}.accessories.tally-chain needs layers.coat")
    if {"cap", "hood"}.issubset(spec["layers"]):
        raise ValueError(f"{path.stem}.layers cannot fit both cap and hood")
    if "fillet" in spec["accessories"] and spec["hair"]["style"] != "coil":
        raise ValueError(f"{path.stem}.accessories.fillet needs hair.style coil")
    if spec["hair"]["style"] == "coil" and {"cap", "hood"}.intersection(spec["layers"]):
        raise ValueError(f"{path.stem}.hair.style coil needs a bare crown")
    if "dress" in spec["layers"] and (
        len(spec["layers"]) > 1 or spec["pose"]["arms"] != "resting"
    ):
        raise ValueError(
            f"{path.stem}.layers dress needs resting arms and no other layers"
        )
    layers = set(spec["layers"])
    if "oilskin" in layers and (
        layers - {"oilskin", "storm-brim"}
        or spec["pose"]["arms"] == "supported"
        or "bag" in spec["accessories"]
    ):
        raise ValueError(
            f"{path.stem}.layers oilskin needs resting or braced arms, no bag and only the optional storm-brim"
        )
    if "storm-brim" in layers and (
        {"cap", "hood"}.intersection(layers)
        or spec["hair"]["style"] not in {"beard", "none"}
    ):
        raise ValueError(
            f"{path.stem}.layers storm-brim needs beard or no hair and no other headwear"
        )
    return spec
