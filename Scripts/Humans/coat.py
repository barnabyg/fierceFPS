"""Fitted coat with raised seams, linen stock and a clerk's chain. All sizes in cm."""

from math import cos, sin, tau
from mathutils import Vector


def stitch(part, path, cloth, thread, bone, step=0.87):
    """Running stitches of constant length around a curved facing."""
    count = 0.0
    for a, b in zip(path, path[1:]):
        direction = (b - a).normalized()
        length = (b - a).length
        while count + step * 0.56 <= length:
            start = a + direction * count
            end = start + direction * (step * 0.56)
            part.tube([start, end], [0.088, 0.093], cloth, thread, bone, 6)
            count += step
        count = max(0, count - length)


def stud(part, brass, center, normal, bone, size=1.0):
    """Crimped rim over a darkened seat with a worn, convex centre."""
    normal = Vector(normal).normalized() * size
    for depths, radii, tint in [
        ((-0.52, 0, 0.12), (1.24, 1.36, 1.19), "765035"),
        ((0.1, 0.22, 0.38, 0.41), (1.16, 1.22, 1.1, 0.94), "f5cc7c"),
        ((0.39, 0.45, 0.64, 0.72), (0.87, 0.81, 0.61, 0.29), "c68d4f"),
    ]:
        part.tube(
            [Vector(center) + d * normal for d in depths],
            [size * r for r in radii],
            brass,
            tint,
            bone,
            20,
        )


def shoulder_seam(part, cloth, rows, side, bone):
    # Raise a narrow ridge from the shoulder cap into the elbow gathers.
    path = [Vector(row[(2 if side > 0 else 22)]) for row in rows]
    part.tube(path, [0.21] * len(path), cloth, "68382d", bone, 8)
    stitch(
        part, [p + Vector((side * 0.2, -0.04, 0)) for p in path], cloth, "d59d70", bone
    )


def collar(part, cloth):
    # A pale turned edge around the throat. The two layers wrap in opposite
    # directions and tuck behind the points of the lapels above the fastener.
    for layer, width, depth, height, tilt, color in [
        (0, 12.6, 11.5, 91.5, 2.2, "a49378"),
        (1, 11.86, 11.26, 94.77, -1.05, "dcc99e"),
        (2, 10.54, 10.32, 96.92, 0.5, "f0dfbd"),
    ]:
        rows = []
        for dh, dr in [
            (-4.6, -0.8),
            (-2.1, 0.4),
            (-1.2, 0.68),
            (0, 0.56),
            (0.49, 0.74),
            (0.78, 0.42),
            (0.93, -1.6),
        ]:
            row = []
            for i in range(64):
                a = tau * i / 64
                r = dr + 0.27 * sin(7 * a + layer) + 0.18 * sin(11 * a - 0.42 * dh)
                z = height + dh + tilt * sin(a) + 0.34 * sin(5 * a + 0.48 * layer)
                row.append(
                    (
                        (width + r) * sin(a),
                        -9.7 - (depth + r) * cos(a),
                        z - (3.2 - layer) * max(0, cos(a)) ** 3,
                    )
                )
            rows.append(row)
        part.rings(rows, cloth, color, "neck")


def lapel(part, cloth, side):
    # Double the wool back on itself. A lighter rolled edge and a line
    # of topstitching follow the notch, then turn behind the neck.
    rows = []
    for x, y, z, w in [
        (1, -21.6, 80, 0.8),
        (3, -21.9, 84, 3.3),
        (7, -20.2, 88, 4.9),
        (9, -18.8, 90, 4.7),
        (8, -18.1, 91, 2.7),
        (9, -16.8, 92, 5),
        (10, -14.4, 94, 4),
        (9, -9, 96, 3.5),
        (6, -5, 97, 2),
    ]:
        row = []
        for i in range(40):
            a = tau * i / 40
            u = w * cos(a)
            row.append(
                Vector(
                    (x * side + u, y + side * 0.38 * u + sin(a), z - 0.25 * side * u)
                )
            )
        rows.append(row)
    part.rings(rows, cloth, "85402d", "chest")

    def edge(idx):
        return [row[idx if side > 0 else (20 - idx) % 40] for row in rows]

    for idx, r, c in [(0, 0.31, "c48b55"), (36, 0.21, "573733"), (20, 0.24, "ac6241")]:
        part.tube(edge(idx), [r] * len(rows), cloth, c, "chest", 8)
    stitch(
        part, [p + Vector((0, -0.09, 0.06)) for p in edge(35)], cloth, "f2cd92", "chest"
    )


def chain(part, brass, torso, hook, button):
    # Space the interleaved links by arc length, not evenly along X. Lift
    # the chain over the convex chest and let it sag below both fasteners.
    def drape(t):
        return hook.lerp(button, t) + Vector((0, -1.84, -8.4)) * (4 * t * (1 - t))

    points = [drape(i / 100) for i in range(101)]
    lengths = [0.0]
    for a, b in zip(points, points[1:]):
        lengths.append(lengths[-1] + (b - a).length)
    n = round(lengths[-1] / 1.32)
    for i in range(n + 1):
        distance = (i / n) * lengths[-1]
        j = next(k for k in range(1, 101) if lengths[k] >= distance)
        tangent = (points[j] - points[j - 1]).normalized()
        p = points[j - 1] + tangent * (distance - lengths[j - 1])
        across = Vector((0, -1, 0)).cross(tangent).normalized()
        normal = tangent.cross(across)
        tilt = -0.36 if i % 2 else 1.21
        minor = cos(tilt) * across + sin(tilt) * normal
        loop = [
            p + 1.04 * cos(a) * tangent + 0.62 * sin(a) * minor
            for a in [tau * k / 16 for k in range(17)]
        ]
        part.tube(
            loop, [0.197] * len(loop), brass, "ffda8c" if i % 2 else "dca256", torso, 8
        )

    # A notched fare token hangs from the lowest link. Its cuts echo the
    # boarding tally on the counter. The strap remains free of the belt.
    low = min(points, key=lambda p: p.z)
    loop = [
        low + Vector((0.52 * cos(a), 0, 0.88 * sin(a) - 0.95))
        for a in [tau * k / 16 for k in range(17)]
    ]
    part.tube(loop, [0.17] * len(loop), brass, "ecc572", torso, 8)
    rows = []
    for z, w in [(-6.25, 0.74), (-5.9, 1.14), (-2.34, 1.14), (-1.4, 0.49)]:
        rows.append(
            [
                low + Vector((x * w, y - 0.39 * (z + 2), z))
                for x, y in [
                    (-0.84, -0.28),
                    (0.84, -0.28),
                    (1, -0.13),
                    (1, 0.13),
                    (0.84, 0.28),
                    (-0.84, 0.28),
                    (-1, 0.13),
                    (-1, -0.13),
                ]
            ]
        )
    part.rings(rows, brass, "f2c579", torso)
    for j in range(3):
        z = -3.12 - 0.91 * j
        part.tube(
            [
                low + Vector((x, -0.28 - 0.39 * (z + 2), z + 0.14 * x))
                for x in (-0.96, 0.44)
            ],
            [0.17, 0.12],
            brass,
            "533626",
            torso,
            6,
        )


def build(part, cloth, hide, brass, torso):
    path = [
        (0, -17, 61),
        (0, -17.8, 67),
        (0, -20.5, 74),
        (0, -21.8, 81),
        (0, -21.8, 85),
    ]
    part.tube(path, [(2.85, 1.4)] * len(path), cloth, "813725", torso, 36)
    for side in (-1, 1):
        lapel(part, cloth, side)
        binding = [Vector((side * 2.26, y - 0.87, z)) for _, y, z in path]
        part.tube(binding, [0.18] * len(binding), cloth, "502f2d", torso, 8)
        stitch(
            part, [p + Vector((0, -0.16, 0)) for p in binding], cloth, "cf9263", torso
        )
    for x, y, z in path[1:]:
        stud(part, brass, (x, y - 1.44, z), (0, -1, 0), torso)

    if "tally-chain" in part.spec["accessories"]:
        # Leather tab returns over the shoulder. The outer edge drops
        # toward the sleeve and the button pulls the tab into the chest.
        hook = Vector((-17.2, -14.37, 85))
        profile = [
            (-13.58, 82.93, 0.74),
            (-13.82, 83.85, 1.87),
            (-13.97, 85.85, 2.05),
            (-13.43, 88, 2.08),
            (-13.34, 90, 2.08),
            (-12.54, 91.52, 2.13),
            (-11.14, 92.64, 2.13),
            (-9.4, 93.51, 2.18),
            (-6, 94.19, 2.18),
            (-4, 94.12, 2.14),
            (-2, 93.76, 2.14),
            (0, 93.03, 2.11),
            (2, 91.55, 2.1),
            (3, 89.28, 1.87),
        ]
        strap = [Vector((hook.x, y, z)) for y, z, _ in profile]
        part.tube(strap, [(r, 0.52) for _, _, r in profile], hide, "75422c", torso, 24)
        for side in (-1, 1):
            seam = []
            for j, p in enumerate(strap):
                tangent = strap[min(j + 1, len(strap) - 1)] - strap[max(j - 1, 0)]
                normal = Vector((1, 0, 0)).cross(tangent).normalized()
                seam.append(
                    p + Vector((side * profile[j][2] * 0.81, 0, 0)) + normal * 0.34
                )
            stitch(part, seam, cloth, "daab73", torso)
        stud(part, brass, hook, (-0.45, -1, 0.3), torso)
        chain(
            part,
            brass,
            torso,
            hook + Vector((0, -0.37, -0.52)),
            Vector((0, -23.43, 81)),
        )
