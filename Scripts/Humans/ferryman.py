"""A salt-grey beard and tarred sou'wester fitted in the neutral skull frame."""

from math import cos, sin, tau
from random import Random
from mathutils import Vector
from Humans import coat
from Humans.surfaces import finish


def placement(part):
    # In this modelling frame the eye is at (3.08, -23.35, 111.09).
    # Apply the same neck pitch as the skin and the fitted eye meshes.
    figure = part.figure
    eye = figure.joint("eye.L")
    origin = eye - Vector((3.08, -23.35, 111.09))

    def point(x, y, z):
        return figure.face(origin + Vector((x, y, z)))

    return point


def brim(part):
    tar = finish(part, "oilskin")
    hide = finish(part, "leather")
    brass = finish(part, "brass")
    point = placement(part)

    def loop(w, d, h, edge=0):
        row = []
        for i in range(96):
            a = tau * i / 96
            # Turn the leading lip up, sweep the back brim down the nape.
            front, back = max(0, cos(a)), max(0, -cos(a))
            z = h + 1.61 * front + 0.54 * sin(a)
            z += edge * (3.8 * front**2 - 7.6 * back**2 + 0.49 * sin(5 * a))
            wave = 0.38 * sin(5 * a - h * 0.18) + 0.16 * cos(11 * a)
            x = (w + wave) * sin(a)
            y = -14.3 - (d + wave) * cos(a) + 4 * edge * back
            row.append(point(x, y, z))
        return row

    # Fold the underside back into the crown. Rolled piping and a waxed
    # leather band follow the same wavering contour at the lip and crown.
    edge = [
        loop(9, 11, 115.2),
        loop(15, 15, 113.4, 0.39),
        loop(19.8, 18.3, 112.1, 0.93),
        loop(20.8, 18.9, 112.4, 1),
        loop(20.4, 18.7, 113, 1),
        loop(15, 15, 114.1, 0.39),
        loop(10, 12.1, 116.3),
    ]
    part.rings(edge, tar, "334849", "head", False)
    crown = [
        loop(*p)
        for p in [
            (9.37, 11.8, 114.4),
            (10.34, 12.7, 115.7),
            (10.42, 12.52, 118.5),
            (10.17, 12.3, 119.7),
            (10.48, 12.4, 120.36),
            (10.1, 11.7, 122.6),
            (9.34, 10.76, 124.6),
            (7.54, 9.74, 125.7),
            (4.4, 6.1, 126.5),
            (1.5, 2.3, 126.8),
        ]
    ]
    part.rings(crown, tar, "435854", "head")
    for i in range(6, 96, 16):
        seam = [row[i] for row in crown[2:]]
        part.tube(seam, [0.154] * len(seam), tar, "243b39", "head", 9)
    band = [loop(10.89, 13.19, z) for z in (116, 116.41, 118.72, 119)]
    part.rings(band, hide, "764627", "head", False)
    for row, color, r in [
        (edge[3], "986039", 0.37),
        (band[0], "c08652", 0.18),
        (band[-1], "b67d49", 0.17),
    ]:
        path = row + [row[0]]
        part.tube(path, [r] * len(path), hide, color, "head", 9)
    coat.stitch(part, band[1] + [band[1][0]], hide, "dca569", "head")
    for i in (8, 11, 85, 88):
        fold = band[1][i].lerp(band[2][i], 0.5)
        coat.stud(
            part,
            brass,
            fold,
            (sin(tau * i / 96), -cos(tau * i / 96), 0.12),
            "head",
            0.58,
        )


def beard(part, hair, locks, card, smooth):
    point = placement(part)
    rng = Random(76)
    grey = ("594941", "756960", "958575", "a09787", "887c6f", "63584f")
    silver = ("b3a590", "d3cabc", "a19783", "aca59d")

    def lock(knots, shade):
        # Shape the silhouette with solid curling clumps. Stagger the
        # root, colour and end of the thinner strips on their lit faces.
        path = smooth([(*point(x, y, z), r) for x, y, z, r in knots])
        part.tube(
            [p.xyz for p in path], [p.w for p in path], hair, shade, "head", 12, 0.076
        )
        for j in (-1, 0, 1):
            strands = []
            for x, y, z, r in knots:
                p = point(
                    x + j * 0.39 * r + rng.uniform(-0.09, 0.09),
                    y - r * 1.02,
                    z + rng.uniform(-0.24, 0.24),
                )
                strands.append((*p, r * (0.74 if j else 0.58)))
            card(part, locks, strands, rng.choice(grey if j else silver))

    covered = "storm-brim" in part.spec["layers"]
    for side in (-1, 1):
        lift = part.spec["shape"]["brows"][0 if side > 0 else 1]
        lock(
            [
                (side * 1.17, -26.1, 112.46 + lift, 0.08),
                (side * 1.91, -26.03, 112.59 + lift, 0.45),
                (side * 3.57, -25.58, 112.94, 0.39),
                (side * 4.81, -24.66, 113.17, 0.31),
                (side * 6.25, -23.06, 112.58, 0.07),
            ],
            part.spec["hair"]["brow"],
        )
        # Temple locks and sideburns sweep round the ear.
        for i in range(7):
            t = i / 6
            lock(
                [
                    (side * 7.4, -21 + 12 * t, 117, 1.25)
                    if covered
                    else (side * (6.15 + t), -18 + 10 * t, 114 + 5 * t, 0.11),
                    (side * (8.04 + sin(3 * t)), -20.48 + 12 * t, 111, 1.46)
                    if covered
                    else (side * (7.3 + 1.13 * t), -20.1 + 11 * t, 111.5 + 2 * t, 1.25),
                    (side * (7.77 + 1.35 * t), -21 + 13 * t, 107, 1.58),
                    (side * 8.27, -21 + 12 * t, 104 + cos(i), 1.1),
                    (side * 7.9, -20 + 12 * t, 101 + sin(i), 0.09),
                ],
                rng.choice(grey),
            )
        for i in range(10):
            t = i / 9
            x = (0.43 + 7.37 * t) * side
            y = -26.57 + 5.29 * t * t
            z = 103.15 + 4.54 * t * t + 0.46 * sin(5 * i + side)
            curl = rng.uniform(-0.66, 0.66)
            tip = 92.3 + 6.25 * t * t + sin(i * 1.83 + side)
            lock(
                [
                    (x, y + 0.58, z, 0.42),
                    (x * 1.07, y - 0.43, z - 1.88, 1.25),
                    (x + curl, y - 0.64, 98.66 + 3.18 * t * t, 1.31),
                    (x * 0.92, y - 0.48 + curl, tip + 2.97, 1.16),
                    (x * 0.84 - 0.67 * side, y + 0.19, tip + 1.37, 0.83),
                    (x * 0.73 + curl, y + 0.38, tip, 0.08),
                ],
                rng.choice(grey),
            )
        # Fine, uneven roots soften the cheek boundary. Sweep the loose
        # whiskers towards the centre beneath the lips.
        wisps = Random(760 + side)
        for j in range(36):
            t = j / 35
            x = side * (0.33 + 7.29 * t)
            y = -26.57 + 5.29 * t * t
            z = 103.31 + 4.62 * t * t + wisps.uniform(-0.54, 0.88)
            card(
                part,
                locks,
                [
                    (*point(x, y - 0.13, z), 0.19),
                    (*point(x - side * 0.31, y - 0.63, z - 0.78), 0.63),
                    (*point(x - side * 0.52, y - 1.65, z - 1.94), 0.69),
                    (*point(x - side * 0.24, y - 1.96, z - 3.21), 0.14),
                ],
                wisps.choice(grey),
            )
        # Two halves of the moustache sweep away from the broken nose.
        for i in range(4):
            t = i / 3
            lock(
                [
                    (side * 0.18, -26.83, 105.58 + 0.48 * t, 0.4),
                    (side * 1.55, -27.17, 104.97 + 0.56 * t, 0.65),
                    (side * 3.03, -26.54, 104.28 + 0.67 * t, 0.71),
                    (side * 4.26, -25.74, 102.6 + 1.25 * t, 0.61),
                    (side * 4.93, -25.33, 101.46 + 1.24 * t, 0.14),
                ],
                rng.choice(grey[1:]),
            )
