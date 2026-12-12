"""Relaxed palms on the thighs. Ease the cuffs into the bent sleeves."""

from mathutils import Matrix, Vector
from Humans.surfaces import finish


def elbow(sign):
    return sign * 22, -12, 65


def frame(figure, side):
    sign = 1 if side == "L" else -1
    x, y, z = figure.knee(sign)
    wrist = Vector((x + sign, y + 9, z + 15.2))
    return wrist, Vector((-0.14 * sign, -1, -0.1)).normalized(), Vector((0, 0, -1))


def grip(figure, side):
    sign = 1 if side == "L" else -1
    fingers = [
        [
            (-0.74 * sign, -1, -0.36),
            (-0.52 * sign, -1, -0.32),
            (-0.38 * sign, -1, -0.19),
        ]
    ]
    for digit in range(4):
        spread = (digit - 2) * 0.11 * sign
        fingers.append([(spread, -1, z - 0.025 * digit) for z in (-0.31, -0.78, -1.35)])
    return frame(figure, side)[0], Matrix.Identity(3), fingers


def correct(side, result):
    return result


def dress(part):
    cloth = finish(part, "wool")
    hide = finish(part, "leather")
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
            "a8563a" if "coat" in part.spec["layers"] else "927866",
            bone,
            36,
            0.038,
        )
        part.tube(
            [start.lerp(end, t) for t in (0.80, 0.83, 0.88, 0.98, 1.02, 1.04)],
            [5.2, 5.6, 5.1, 4.8, 4.95, 4.3],
            hide,
            "815138",
            bone,
            36,
            0.018,
        )
