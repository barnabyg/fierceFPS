"""Relaxed palms on the thighs. Ease the cuffs into the bent sleeves."""

from math import cos, sin, tau
from mathutils import Matrix, Vector
from Humans import coat, oilskin
from Humans.body import blend
from Humans.surfaces import finish, garment_dye


def elbow(sign):
    return sign * 22, -12, 65


def frame(figure, side):
    sign = 1 if side == "L" else -1
    x, y, z = figure.knee(sign)
    wrist = Vector((x + sign, y + 9, z + 15.2))
    if figure.pose["arms"] == "braced":
        # One palm reaches over the knee, the other braces the near thigh.
        wrist += Vector((0.63, -2.2, 0.84) if sign > 0 else (-1.4, 1.3, 1.62))
    return wrist, Vector((-0.14 * sign, -1, -0.1)).normalized(), Vector((0, 0, -1))


def grip(figure, side):
    sign = 1 if side == "L" else -1
    # Relax the longer fingers over the crown of each knee. The left thumb
    # drops farther into the inside fold, the right fingers group together.
    if figure.pose["arms"] == "braced" and side == "L":
        thumb = (-0.29, -0.61, -0.72)
        bends = [
            (-0.39, -0.49, -1.24, -2.15),
            (-0.04, -0.65, -1.45, -2.36),
            (0.11, -0.57, -1.34, -1.94),
            (0.27, -0.61, -1.17, -1.81),
        ]
    elif side == "L":
        thumb = (-0.28, -0.63, -0.71)
        bends = [
            (-0.26, -0.42, -0.86, -1.29),
            (-0.05, -0.31, -0.88, -1.4),
            (0.04, -0.27, -0.73, -1.26),
            (0.20, -0.41, -0.8, -1.68),
        ]
    else:
        thumb = (-0.36, -0.34, -0.19)
        bends = [
            (-0.16, -0.28, -0.76, -1.39),
            (-0.11, -0.46, -0.94, -1.67),
            (-0.05, -0.49, -0.87, -1.48),
            (0.07, -0.36, -0.95, -1.61),
        ]
    fingers = [[(sign * x, -1, z) for x, z in zip((-0.74, -0.52, -0.38), thumb)]]
    for spread, first, middle, tip in bends:
        fingers.append([(spread * sign, -1, z) for z in (first, middle, tip)])
    return frame(figure, side)[0], Matrix.Identity(3), fingers


def correct(side, result):
    return result


def support(side):
    return "pelvis"


def sleeve_weights(side, point):
    return blend("forearm_" + side, "arm_" + side, (point.z - 70) / 11)


def settle_palm(side, points, faces):
    # Resting palms have no opposing thumb grip to relax.
    pass


def dress(part):
    waxed = "oilskin" in part.spec["layers"]
    cloth = finish(part, "oilskin" if waxed else "wool")
    hide = finish(part, "leather")
    if "coat" in part.spec["layers"] or waxed:
        brass = finish(part, "brass")
    for side, sign in (("L", 1), ("R", -1)):
        start = Vector(elbow(sign))
        end = frame(part.figure, side)[0]
        bone = "forearm_" + side
        part.tube(
            [
                start.lerp(end, t)
                for t in (0, 0.23, 0.28, 0.35, 0.51, 0.72, 0.78, 0.87, 0.98)
            ],
            [6.1, 6.7, 6.1, 6.35, 5.6, 5.2, 5.6, 4.8, 4.2],
            cloth,
            garment_dye(part, "927866"),
            bone,
            36,
            0.038,
        )
        if waxed:
            oilskin.cuff(part, cloth, hide, brass, bone, start, end, sign)
            continue
        if "coat" in part.spec["layers"]:
            cuff(part, cloth, hide, brass, bone, start, end, sign)
            continue
        if "dress" in part.spec["layers"]:
            for t, r in [(0.84, 5.59), (1, 4.97)]:
                part.tube(
                    [start.lerp(end, t + u) for u in (-0.014, 0, 0.014)],
                    [r - 0.3, r + 0.2, r - 0.3],
                    cloth,
                    "d1b17b",
                    bone,
                    36,
                    0.023,
                )
        part.tube(
            [start.lerp(end, t) for t in (0.80, 0.83, 0.88, 0.98, 1.02, 1.04)],
            [5.2, 5.6, 5.1, 4.8, 4.95, 4.3],
            hide,
            "604236" if "dress" in part.spec["layers"] else "815138",
            bone,
            36,
            0.018,
        )


def cuff(part, cloth, hide, brass, bone, start, end, sign):
    # Fit all three layers in the forearm frame. The linen narrows around
    # the wrist, with a turned edge peeping out under the coat sleeve.
    axis = (end - start).normalized()
    up = axis.cross(Vector((1, 0, 0))).normalized()
    outer = sign * up.cross(axis)
    for profile, material, color, ripple in [
        (
            [
                (-2, 4.4, 3.9),
                (0.5, 4.2, 3.21),
                (1.65, 3.98, 2.97),
                (1.97, 4.04, 3.02),
                (2.31, 3.7, 2.67),
            ],
            cloth,
            "ebdbb6",
            0.031,
        ),
        (
            [
                (-6.4, 5.6, 5.51),
                (-5.8, 6.21, 6.0),
                (-4.7, 5.94, 5.65),
                (-4, 6, 5.7),
                (-2, 5.57, 5.28),
                (-0.8, 5.32, 5.13),
                (-0.44, 5.56, 5.07),
                (0, 5.3, 4.78),
                (0.34, 4.26, 3.28),
            ],
            cloth,
            "7e3728",
            0.024,
        ),
        (
            [
                (-4.9, 6.14, 5.89),
                (-4.68, 6.19, 6.04),
                (-2.13, 5.88, 5.64),
                (-1.89, 5.67, 5.44),
            ],
            hide,
            "6e4633",
            0.009,
        ),
        (
            [(-5.93, 6.29, 6.16), (-5.68, 6.38, 6.23), (-5.44, 6.24, 6.08)],
            cloth,
            "c08652",
            0.013,
        ),
        (
            [(-0.76, 5.49, 5.15), (-0.52, 5.77, 5.37), (-0.27, 5.54, 5.15)],
            cloth,
            "c08652",
            0.013,
        ),
    ]:
        part.tube(
            [end + axis * d for d, _, _ in profile],
            [(w, h) for _, w, h in profile],
            material,
            color,
            bone,
            36,
            ripple,
        )
    # Overlapping guard and fastener turned toward the outside of the wrist.
    path = [
        end + d * axis + u * up + v * outer
        for d, u, v in [
            (-3.31, 4.4, -3.8),
            (-3.31, 5.82, -1.6),
            (-3.31, 5.96, 0),
            (-3.31, 5.68, 2.25),
            (-3.31, 4.98, 3.72),
            (-3.31, 4.39, 4.32),
        ]
    ]
    part.rings(
        [
            [
                p + axis * r * cos(a) - (sign * up) * 0.29 * sin(a)
                for a in [tau * j / 16 for j in range(16)]
            ]
            for p, r in zip(path, (1.4, 1.88, 1.91, 1.91, 1.21, 0.39))
        ],
        hide,
        "925235",
        bone,
    )
    coat.stud(part, brass, path[3] + up * 0.23, up + 0.39 * outer, bone, 0.89)
