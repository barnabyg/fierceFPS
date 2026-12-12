"""The fare clerk's soft peaked cap and wire frames, rigid to the skull."""

from math import cos, sin, tau
from mathutils import Vector
from Humans.surfaces import finish


def spectacles(part):
    brass = finish(part, "brass")
    tint = "edc483"
    # Start at the eye sockets. The nose bridge and the temples share this
    # plane, then curve out around the cheeks and back over each ear.
    eye = part.figure.joint("eye.L") - part.figure.pivot

    def point(x, y, z):
        return part.figure.face(part.figure.pivot + Vector((x, eye.y + y, eye.z + z)))

    def wire(points, r=0.136, shade=tint):
        part.tube(points, [r] * len(points), brass, shade, "head", 12)

    for s in (-1, 1):
        points = []
        for i in range(65):
            a = tau * i / 64
            points.append(
                point(
                    s * (eye.x + 0.39 + 2.48 * cos(a)),
                    -3.6 + 0.54 * cos(a),
                    -0.49 + 1.85 * sin(a) - 0.13 * sin(a) ** 2,
                )
            )
        wire(points)
        wire(
            [
                point(s * x, y, z)
                for x, y, z in [
                    (5.61, -3.1, 0.3),
                    (6.41, -3.02, 0.33),
                    (6.92, -2.61, 0.42),
                    (7.58, 1, 0.59),
                    (7.76, 5.8, 0.42),
                    (7.8, 7.5, -0.8),
                ]
            ]
        )
        # Oxidised hinge plates, polished pivot pins and bent saddle feet.
        wire([point(s * 5.64, -3.1, 0.3), point(s * 6.24, -3.05, 0.33)], 0.25, "b57439")
        wire([point(s * 6.2, -3.06, z) for z in (0.05, 0.61)], 0.18, "ffe4b1")
        wire(
            [
                point(s * 0.9, -4.11, -0.83),
                point(s * 1.03, -3.03, -1.04),
                point(s * 1.02, -2.32, -1.34),
            ],
            0.145,
        )
        wire(
            [point(s * 1.03, -2.1, -0.87), point(s * 1.03, -2.49, -1.56)],
            0.25,
            "c08c53",
        )
    wire(
        [
            point(x, -3.57 - 0.61 * x * x, 0.72 - 0.84 * x * x)
            for x in [i / 10 for i in range(-9, 10)]
        ],
        0.16,
    )


def cap(part):
    wool = finish(part, "wool")
    hide = finish(part, "leather")

    def loop(z, w, d, fullness=0, peak=0):
        row = []
        for i in range(96):
            a = tau * i / 96
            front = max(0, cos(a))
            # Bunch the wool between inset panel seams.
            r = 1 + fullness * (0.031 * abs(sin(4 * a)) + 0.017 * sin(15 * a + z))
            row.append(
                (
                    w * sin(a) * r,
                    -12.4 - r * d * cos(a) - peak * front**3,
                    z
                    + (0.56 * sin(a) + 3.08 * front) * min(1, d / 11)
                    - 0.09 * peak * front,
                )
            )
        return row

    crown = [
        loop(*row)
        for row in [
            (115, 8.8, 10.3),
            (116, 9.45, 10.9),
            (117, 10, 11.5, 0.4),
            (117.6, 10.5, 11.8, 1),
            (119.8, 10.9, 12.2, 1),
            (121.3, 10.3, 11.75, 1),
            (123, 9.35, 10.46, 0.7),
            (124.9, 6.8, 8, 0.62),
            (125.7, 4.4, 5, 0.25),
            (126.15, 0.86, 1),
        ]
    ]
    part.rings(crown, wool, "e7cca1", "head")
    for i in range(0, 96, 12):
        seam = [row[i] for row in crown[2:]]
        part.tube(seam, [0.15] * len(seam), wool, "996441", "head", 8)
        # A lighter thread follows one side of each raised cord.
        thread = [row[i + 1] for row in crown[2:-1]]
        part.tube(thread, [0.075] * len(thread), wool, "ffedbc", "head", 6)
    part.tube(
        [(-0.02, -12.4, z) for z in (126, 126.3, 126.59)],
        [1.36, 1.21, 0.73],
        wool,
        "ae7444",
        "head",
        20,
    )
    band = [
        loop(*row)
        for row in [
            (114.8, 8.55, 9.55),
            (115, 9.54, 11.16, 0, 3.04),
            (115.45, 9.62, 11.28, 0, 3.13),
            (115.74, 9.57, 11.25, 0, 2.72),
            (116, 9.54, 11.15),
            (117.3, 10.79, 12.25),
            (117.52, 10.52, 12.0),
        ]
    ]
    part.rings(band, hide, "7d5033", "head")
    for i in range(96):
        start = Vector(band[4][i]).lerp(Vector(band[5][i]), 0.58)
        end = Vector(band[4][(i + 1) % 96]).lerp(Vector(band[5][(i + 1) % 96]), 0.55)
        part.tube(
            [start, start.lerp(end, 0.6)], [0.084, 0.084], wool, "efc981", "head", 6
        )
    hem = band[2] + [band[2][0]]
    part.tube(hem, [0.105] * len(hem), wool, "e4ad66", "head", 8)


def build(part):
    if "spectacles" in part.spec["accessories"]:
        spectacles(part)
    if "cap" in part.spec["layers"]:
        cap(part)
