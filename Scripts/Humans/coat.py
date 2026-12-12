"""Folded lapels and buttoned front of the clerk's coat."""

from math import cos, sin, tau
from mathutils import Vector


def build(part, cloth, brass, torso):
    # A doubled facing runs down to the waist. Give its outer edge a raised welt.
    path = [
        (0, -17, 61),
        (0, -17.8, 67),
        (0, -20.5, 74),
        (0, -21.8, 81),
        (0, -21.8, 85),
    ]
    part.tube(path, [(2.6, 1.4)] * len(path), cloth, "93432a", torso, 36)
    for x, y, z in path[1:]:
        part.tube(
            [(x, y + v, z) for v in (-1, -1.35, -1.5, -1.8, -2)],
            [0.66, 1.1, 1.15, 0.95, 0.58],
            brass,
            "e8b15a",
            torso,
            24,
        )
    for side in (-1, 1):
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
            for i in range(32):
                a = tau * i / 32
                u = w * cos(a)
                row.append(
                    Vector(
                        (
                            x * side + u,
                            y + side * 0.38 * u + sin(a),
                            z - 0.25 * side * u,
                        )
                    )
                )
            rows.append(row)
        part.rings(rows, cloth, "bd6841", "chest")
        welt = [row[0 if side > 0 else 16] for row in rows]
        part.tube(welt, [0.19] * len(rows), cloth, "e4ac6a", "chest", 8)
