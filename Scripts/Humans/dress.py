"""Seated work dress. Keep the lap planted and blend the yoke into a bowed back."""

from math import sin, cos, tau, exp
from mathutils import Vector
from Humans.coat import stitch, stud

from Humans.surfaces import indigo


def skirt(part, cloth):
    # Carry the two high points of the lap out to the knees. Let the
    # middle drop and the lower hems hang clear of the boot toes.
    left, right = part.spec["pose"]["knees"]
    mid = (left + right) / 2
    rows = []
    for front, rear, width, z, sag in [
        (mid - 13, mid + 16, 29, 13, 0),
        (mid - 14, mid + 17, 30, 13.8, 0),
        (mid - 13.6, mid + 17, 30, 15.4, 0),
        (mid - 13.7, mid + 17, 29.7, 19, 0),
        (mid - 12.7, -17, 28, 34, 0),
        (mid - 12.3, 9, 27, 41, 0),
        (mid - 11.8, 15, 26.5, 46, 1),
        (mid - 10, 16, 26, 50, 3.2),
        (mid - 6, 16, 25, 54, 4.1),
        (mid - 1, 16, 24, 56.25, 4.6),
        (mid + 6, 16, 23.2, 56.86, 4.3),
        (mid + 11, 16, 22, 57.44, 3.4),
        (-20, 15, 20, 58.6, 1.3),
        (-15, 13, 18, 60, 0),
    ]:
        row = []
        for i in range(128):
            a = tau * i / 128
            side = sin(a)
            facing = cos(a)
            s = side / ((0.037 + side**2) ** 0.23)
            c = facing / ((0.037 + facing**2) ** 0.37)
            crease = (
                sin(13 * a + 0.08 * z)
                + 0.49 * sin(23 * a - 0.05 * z)
                + 0.28 * cos(37 * a + 0.07 * z)
            )
            sway = max(0, (55 - z) / 45)
            x = (width + crease * sway) * s
            edge = front + (left - right) * 0.5 * x / 17
            y = rear + (edge - rear) * (0.5 + 0.5 * c) - crease * c * (sway + 0.43)
            drape = (1 - min(1, (x / 16) ** 2)) ** 2 * max(0, c)
            h = z - sag * drape + 0.28 * crease + 0.9 * sway * sin(5 * a)
            if x > 0:
                h -= 0.72 * exp(
                    -(((x - 11.7) / 2.6) ** 2)
                    - ((y - left) / 4) ** 2
                    - ((z - 55) / 4) ** 2
                )
            row.append(Vector((x, y, h)))
        rows.append(row)

    def dye(i, p):
        # Fade the ridges running out of the tucked hem and darken the
        # pressure creases beneath the hands.
        t = tau * (i % 128) / 128
        fade = 1 + 0.086 * sin(13 * t + 0.08 * p.z) + 0.045 * sin(23 * t - 0.05 * p.z)
        knee = left if p.x > 0 else right
        fade -= 0.33 * exp(
            -(((abs(p.x) - 16) / 5) ** 2)
            - ((p.y - knee) / 8.3) ** 2
            - ((p.z - 55) / 4.5) ** 2
        )
        return "".join(f"{round(value * fade):02x}" for value in bytes.fromhex(indigo))

    part.rings(rows, cloth, dye, "pelvis")
    for row, r, shade in [(rows[1], 0.22, "c69c62"), (rows[3], 0.17, "927344")]:
        part.tube(row + row[:1], [r] * 129, cloth, shade, "pelvis", 8)


def yoke(part, cloth, brass):
    # A scalloped linen shoulder cape. The piping, darts
    # and repair stitching all follow its uneven lower edge.
    rows = []
    for width, depth, z, scallop in [
        (31.6, 19.5, 79.7, 1),
        (32.1, 20.2, 80, 1),
        (31.8, 20, 81.6, 0.94),
        (31.5, 19.7, 82.7, 0.89),
        (30, 19.2, 86, 0.62),
        (28.1, 18.2, 90, 0.41),
        (24, 16.7, 94, 0.15),
        (17, 14.1, 96, 0.1),
        (12, 11.4, 97, 0),
        (10, 10.4, 98, 0),
        (9.3, 9.8, 98.35, 0),
    ]:
        row = []
        for i in range(128):
            a = tau * i / 128
            r = 0.54 * sin(15 * a + 0.11 * z) + 0.35 * cos(23 * a - 0.07 * z)
            reach = max(0, cos(a))
            row.append(
                Vector(
                    (
                        (width + r) * sin(a),
                        -5 - (depth + r) * cos(a) - 3 * reach**3 * (1 - scallop),
                        z
                        + scallop * (1.64 * cos(9 * a) - 2.6 * reach)
                        + 0.43 * sin(5 * a),
                    )
                )
            )
        rows.append(row)
    part.rings(rows, cloth, "e4d2af", "chest", caps=False)
    for j, r, shade in [
        (1, 0.32, "d6b367"),
        (2, 0.68, indigo),
        (3, 0.17, "b58a45"),
        (9, 0.41, "fff4d2"),
    ]:
        part.tube(rows[j] + rows[j][:1], [r] * 129, cloth, shade, "chest", 8)
    edge = [p + Vector((0, -0.66, 0.16)) for p in rows[2]]
    stitch(part, edge + edge[:1], cloth, "f7dab1", "chest", 1.14)
    for i in (-15, 15):
        path = [row[i] for row in rows[3:9]]
        part.tube(path, [0.16] * len(path), cloth, "c3aa82", "chest", 8)

    # Trace the cord across the same cloth loops as the cape. Keep it
    # on the surface all the way from the collar to the button seat.
    button = rows[4][0].lerp(rows[5][0], 0.5)
    for side in (-1, 1):
        path = [
            rows[8][side * 18],
            rows[7][side * 14],
            rows[6][side * 10],
            rows[5][side * 6].lerp(rows[6][side * 6], 0.25),
        ]
        path.extend(
            rows[5][side * j].lerp(rows[4][side * j], 0.5 - (j / 6) ** 2)
            for j in range(5, -1, -1)
        )
        # Round the corners, keeping the eyelet and collar ends fixed.
        for _ in range(3):
            rounded = [
                a.lerp(b, t) for a, b in zip(path, path[1:]) for t in (0.25, 0.75)
            ]
            path = [path[0], *rounded, path[-1]]
        part.tube(path, [0.79] * len(path), cloth, indigo, "chest", 12)
        seam = [p + Vector((0, -0.63, 0.43)) for p in path]
        part.tube(seam, [0.141] * len(path), cloth, "d9ae60", "chest", 8)
    stud(part, brass, button + Vector((0, -0.95, 0.42)), (0, -1, 0.21), "chest", 1.43)
    path = [
        (0, -27.1, z)
        for z in (78.78, 79.4, 79.74, 80, 80.46, 82, 83.75, 84.3, 84.84, 85.2, 86.64)
    ]
    part.tube(
        path,
        [0.38, 0.68, 0.42, 2.57, 2.83, 1.77, 1.52, 1.19, 0.49, 0.67, 0.44],
        brass,
        "efb557",
        "chest",
        36,
    )
    part.tube(
        [(0, -27.1, 80.8), (0, -27.1, 81.21)],
        [2.66, 2.42],
        brass,
        "9b5d33",
        "chest",
        36,
    )
