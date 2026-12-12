"""Fisherman's waxed coat, rain cape, belt and turned cuffs, in centimetres."""

from math import cos, sin, tau
from mathutils import Vector
from Humans import coat
from Humans.surfaces import garment_dye


def cuff(part, wax, hide, brass, bone, start, end, sign):
    axis = (end - start).normalized()
    up = axis.cross(Vector((1, 0, 0))).normalized()
    side = sign * up.cross(axis)
    # Pin the fold on the outside. The lower edge dips over the wrist.
    for material, color, profile in [
        (
            wax,
            "5f7869",
            [
                (-6.3, 5.11),
                (-6.1, 6.32),
                (-5.53, 6.44),
                (-2.9, 5.88),
                (-1.7, 6.08),
                (0.19, 5.37),
                (0.76, 5.18),
                (1.2, 4.13),
            ],
        ),
        (hide, "553828", [(-4.98, 6.36), (-4.76, 6.53), (-2.48, 6.25), (-2.14, 6.07)]),
        (wax, "e6b37d", [(0.33, 5.3), (0.69, 5.51), (0.93, 5.19)]),
    ]:
        part.tube(
            [end + axis * t for t, r in profile],
            [(r, 0.9 * r) for t, r in profile],
            material,
            color,
            bone,
            36,
            0.018,
        )
    normal = 0.64 * side + 0.77 * up
    coat.stud(part, brass, end - 3.61 * axis + 5.87 * normal, normal, bone, 0.83)


def build(part, wax, cloth, hide, brass, torso):
    dye = garment_dye(part, "")

    def ring(z, y, w, d, fold, drape=0):
        row = []
        for i in range(84):
            a = tau * i / 84
            gather = sin(8 * a + 0.21 * z) + 0.48 * cos(15 * a - 0.35 * z)
            r = fold * gather
            fall = drape * (
                0.47 * sin(6 * a)
                + 0.19 * cos(13 * a)
                + 0.55 * sin(a)
                + 2.21 * max(0, cos(a)) ** 4
            )
            row.append(Vector(((w + r) * sin(a), y - (d + r) * cos(a), z - fall)))
        return row

    # Pull into the belt, then ease over the lap. Folds bunch above the
    # belt while the facing remains taut between the brass fasteners.
    profile = [
        (40, 0, 20, 14, 0.22),
        (48, 0, 23, 16, 0.74),
        (53, -1, 24, 17, 0.87),
        (55, -1, 22, 16, 0.67),
        (57, -1, 20, 15, 0.24),
        (62, -1, 19, 15, 0.09),
        (63, -1, 20, 15.4, 0.32),
        (64, -1, 21, 16, 0.61),
        (65, -1, 21, 16.2, 0.34),
        (66, -1, 20, 15.3, 0.26),
        (68, -2, 21, 16, 0.69),
        (72, -3, 21, 16.6, 0.44),
        (77, -4, 21.9, 17, 0.41),
        (84, -5, 22, 17, 0.46),
        (90, -6, 21, 15, 0.31),
        (96, -7, 11, 10, 0.21),
    ]
    rows = [ring(*v) for v in profile]
    part.rings(rows, wax, dye, torso)
    path = [
        Vector((2.87, y, z))
        for y, z in [
            (-16.6, 61),
            (-17.7, 64),
            (-18.47, 67),
            (-19.96, 72),
            (-21.21, 77),
            (-22.1, 84),
            (-20, 90),
        ]
    ]
    part.tube(path, [(2.84, 0.88)] * len(path), wax, "2d4f49", torso, 24)
    coat.stitch(
        part, [v + Vector((-2.24, -0.62, 0)) for v in path], wax, "b1aa81", torso
    )
    for i in [2, 3, 4]:
        coat.stud(part, brass, path[i] + Vector((0, -0.89, 0)), (0, -1, 0), torso, 0.95)

    belt = [
        ring(z, -1, w, d, 0.04)
        for z, w, d in [
            (56, 21, 16.3),
            (56.4, 21.5, 16.9),
            (61.93, 20.77, 16.6),
            (62.38, 20.33, 16.5),
        ]
    ]
    part.rings(belt, hide, "794a32", torso)
    for row in [belt[1], belt[2]]:
        part.tube(row + [row[0]], [0.16] * 85, hide, "c48758", torso, 8)
    buckle = [
        Vector((x, -18.2, z))
        for x, z in [
            (-4, 56),
            (4, 56),
            (4.7, 56.54),
            (4.7, 61.56),
            (4, 62.09),
            (-4, 62.09),
            (-4.7, 61.56),
            (-4.7, 56.54),
            (-4, 56),
        ]
    ]
    part.tube(buckle, [0.53] * len(buckle), brass, "eeb562", torso, 12)
    part.tube(
        [(-4.7, -18.64, 59), (1, -18.64, 59)], [0.45, 0.32], brass, "eeab54", torso
    )
    for i in (-9, -6, 6, 9):
        part.tube(
            [belt[1][i], belt[2][i]], [(1.54, 1.11)] * 2, hide, "a77144", torso, 18
        )
        coat.stud(
            part,
            brass,
            belt[2][i] + Vector((0, -0.68, -1)),
            (sin(i * tau / 84), -1, 0),
            torso,
            0.48,
        )

    # The cape spans the shoulder caps and sheds water at a double hem.
    cape = [
        ring(*row)
        for row in [
            (83.3, -5, 27, 17.5, 0.66, 1.32),
            (83.74, -5, 27.9, 18.62, 0.65, 1.31),
            (85.17, -5, 27.28, 18.39, 0.57, 1.23),
            (88, -5, 26.8, 18.34, 0.5, 0.72),
            (92, -6, 24, 16.9, 0.37, 0.49),
            (94, -6, 20, 15.1, 0.36, 0.28),
            (96, -7, 14, 13, 0.32, 0.3),
            (97, -8, 10, 11, 0.21, 0.22),
        ]
    ]
    part.rings(cape, wax, "446962", "chest")
    for i, r, c in [(1, 0.31, "213936"), (2, 0.16, "a39966")]:
        part.tube(cape[i] + [cape[i][0]], [r] * 85, wax, c, "chest", 10)
    for i in (-3, 3):
        lap = [row[i] for row in cape[1:]]
        part.tube(lap, [(1.55, 0.58)] * len(lap), wax, "294640", "chest")
        coat.stud(
            part, brass, lap[2] + Vector((0, -0.53, 0)), (0, -1, 0.1), "chest", 0.84
        )

    part.rings(
        [
            ring(z, -10, w, d, 0.28, 0.77)
            for z, w, d in [
                (93, 12, 12),
                (96, 11, 11),
                (97, 10.6, 11.1),
                (98.4, 10, 10),
                (100, 10.6, 10),
                (100.3, 8, 8),
            ]
        ],
        cloth,
        "b0936c",
        "neck",
    )
