"""Wrist pose, finger skinning, cuffs and wound dressing."""

from math import sin, cos, tau
from Runa.body import base, cm, hand_point, joint, skin_faces, weights


def build(part):
    skin = part.material("Skin", 0.55, texture="young_lightskinned_female_diffuse")
    wrap = part.material("Bandage", 0.85)
    hide = part.material("Bracer", 0.62)
    for side in ("L", "R"):
        ids: dict[int, int] = {}
        faces: list = []
        wrist = joint("wrist." + side)
        axis = (joint("finger3-1." + side) - wrist).normalized()

        def visible(i, axis=axis, wrist=wrist, side=side):
            v = base[i]
            return (
                (v.x if side == "L" else -v.x) > 3.78
                and v.z > 0.78
                and (cm(v) - wrist).dot(axis) > -2.4
            )

        def posed(i, side=side):
            p = hand_point(side, cm(base[i]))
            if side == "L":
                # Turn the fingertips around the front of the dressing.
                t = max(0, min(1, (p.z - 65) / 3.4)) * max(0, min(1, (3 - p.x) / 5))
                p.y += (-30.3 - p.y) * t * 0.86
            else:
                # Bring the fingers together against the opposite cuff.
                p.z += (69 - p.z) * 0.29 * max(0, min(1, (p.x - 10) / 8))
            return p

        for indices, uv in skin_faces:
            if all(visible(i) for i in indices):
                faces.append(([ids.setdefault(i, len(ids)) for i in indices], uv))
        original = list(ids)

        def bind(i, p, side=side, original=original):
            result: dict[str, float] = {}
            for bone, w in weights[original[i]].items():
                key = (
                    bone.replace("-", "_").replace(".", "_")
                    if bone.startswith("finger")
                    else "hand_" + side
                )
                result[key] = result.get(key, 0) + w
            return result

        part.surface(
            [posed(i) for i in original],
            faces,
            skin,
            "d0ae97",
            bind,
        )

    part.tube(
        [(22, -12, 64), (19, -16, 63), (13, -18, 64), (8, -19, 65.1)],
        [6, 5.9, 5, 4.2],
        hide,
        "67422e",
        "forearm_L",
        32,
        0.035,
    )
    part.tube(
        [(12, -18, 64), (10, -18.5, 64.7), (8, -19, 65.1)],
        [5, 5.4, 4.65],
        hide,
        "95633d",
        "forearm_L",
        32,
        0.029,
    )
    rows = []
    for j in range(100):
        t = j / 99
        radius = 5.8 - 1.9 * t + 0.15 * sin(tau * 10 * t)
        rows.append(
            [
                (
                    -20 + 24 * t + 0.25 * sin(a),
                    -25 + 8 * (1 - t) ** 4 + radius * cos(a),
                    67 + 5 * t + radius * sin(a),
                )
                for a in [tau * i / 40 for i in range(40)]
            ]
        )

    def stain(i, p):
        distance = (
            ((p.x + 10) / 5) ** 2
            + ((p.z - 70) / 4) ** 2
            + ((p.y + 29) / 4) ** 2
            + 0.1 * sin(i)
        )
        return "651d16" if distance < 0.63 else "994a33" if distance < 1 else "d4bd99"

    part.rings(rows, wrap, stain, "forearm_R")
