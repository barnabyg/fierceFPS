"""The fare clerk's soft peaked cap and wire frames, rigid to the skull."""

from math import cos, sin, tau
from mathutils import Vector
from Humans.surfaces import finish


def spectacles(part):
    brass = finish(part, "brass")
    tint = "ffd578"
    # Start at the eye sockets. The nose bridge and the temples share this
    # plane, then curve out around the cheeks and back over each ear.
    eye = part.figure.joint("eye.L") - part.figure.pivot

    def point(x, y, z):
        return part.figure.face(part.figure.pivot + Vector((x, eye.y + y, eye.z + z)))

    def wire(points, r=0.14):
        part.tube(points, [r] * len(points), brass, tint, "head", 12)

    for s in (-1, 1):
        points = []
        for i in range(65):
            a = tau * i / 64
            points.append(
                point(
                    s * (eye.x + 0.38 + 2.53 * cos(a)),
                    -4 + 0.5 * cos(a),
                    -0.18 + 1.92 * sin(a),
                )
            )
        wire(points)
        wire(
            [
                point(s * x, y, z)
                for x, y, z in [
                    (5.67, -3.52, 0.36),
                    (6.45, -3.27, 0.43),
                    (6.87, -2.81, 0.49),
                    (7.58, 1, 0.59),
                    (7.76, 5.8, 0.42),
                    (7.8, 7.5, -0.8),
                ]
            ]
        )
        wire([point(s * 5.65, -3.53, 0.35), point(s * 6.32, -3.32, 0.39)], 0.23)
        wire([point(s * 0.89, -4.42, -0.77), point(s * 0.97, -3.72, -1.2)], 0.2)
    wire(
        [
            point(x, -4.54 + 0.19 * x * x, 0.98 - 0.56 * x * x)
            for x in [i / 10 for i in range(-8, 9)]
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
            r = 1 + fullness * (0.024 * cos(8 * a) + 0.016 * sin(15 * a + z))
            row.append(
                (
                    w * sin(a) * r,
                    -12.4 - r * d * cos(a) - peak * front**3,
                    z
                    + (0.56 * sin(a) + 2.7 * front) * min(1, d / 11)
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
        part.tube(seam, [0.12] * len(seam), wool, "b09068", "head", 8)
    band = [
        loop(*row)
        for row in [
            (114.8, 8.55, 9.55),
            (115, 9.54, 11.16, 0, 3.64),
            (115.45, 9.62, 11.28, 0, 3.73),
            (115.74, 9.57, 11.25, 0, 3.32),
            (116, 9.54, 11.15),
            (117.3, 10.4, 11.8),
            (117.55, 10.17, 11.68),
        ]
    ]
    part.rings(band, hide, "7d5033", "head")
    hem = band[2] + [band[2][0]]
    part.tube(hem, [0.105] * len(hem), wool, "e4ad66", "head", 8)


def build(part):
    if "spectacles" in part.spec["accessories"]:
        spectacles(part)
    if "cap" in part.spec["layers"]:
        cap(part)
