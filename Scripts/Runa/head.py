"""Runa's face, eyes, brows and tied hair."""

from math import sin, cos, tau
from mathutils import Vector
from Runa.body import base, blend, face, skin_faces, source, weights, obj


def proxy(name):
    points, faces = obj(name)
    rows = (source / (name + ".mhclo")).read_text(encoding="utf8").splitlines()
    scale = Vector((1, 1, 1))
    for row in rows:
        if "_scale " in row:
            axis, a, b, den = row.split()
            i = "xyz".index(axis[0])
            scale[i] = abs(base[int(a)][i] - base[int(b)][i]) / float(den)
    fitted = []
    for row in rows[rows.index("verts 0") + 1 :]:
        data = row.split()
        if not data:
            continue
        if len(data) == 1:
            fitted.append(base[int(data[0])])
        else:
            p = sum(
                (base[int(data[k])] * float(data[k + 3]) for k in range(3)), Vector()
            )
            fitted.append(p + scale * Vector(tuple(map(float, data[6:9]))))
        if len(fitted) == len(points):
            break
    assert len(fitted) == len(points)
    return list(map(face, fitted)), faces


def build(part):
    skin = part.material("Skin", 0.54, texture="young_lightskinned_female_diffuse")
    eye = part.material("Eye", 0.21, texture="bluegreen_eye")
    brow = part.material("Brow", 0.72, texture="eyebrow001", masked=True)
    hair = part.material("Hair", 0.48)
    brass = part.material("Ferrule", 0.35, 0.77)
    ids: dict[int, int] = {}
    faces = []
    for indices, uv in skin_faces:
        if all(base[i].y > 4.95 for i in indices):
            faces.append(([ids.setdefault(i, len(ids)) for i in indices], uv))
    original = list(ids)

    def bind(i, p):
        data = weights[original[i]]
        side = "L" if p.x > 0 else "R"
        for bone, key in (("upper", "orbicularis03."), ("lower", "orbicularis04.")):
            if key + side in data:
                return blend("head", bone + "_" + side, data[key + side])
        return blend("neck", "head", (p.z - 95) / 8)

    part.surface([face(base[i]) for i in original], faces, skin, "dfc4b5", bind)
    part.surface(
        *proxy("low-poly"),
        eye,
        "ffffff",
        lambda i, p: {"eye_L" if p.x > 0 else "eye_R": 1},
    )
    part.surface(*proxy("eyebrow001"), brow, "955539", "head")
    for s in (-1, 1):
        for j in range(9):
            part.tube(
                [
                    (s * (0.5 + j * 0.55), -17, 121),
                    (s * (3 + j * 0.57), -19.4, 119),
                    (s * (6.1 + j * 0.38), -20.1, 115),
                    (s * (7.3 + j * 0.29), -19.5, 110),
                    (s * (7.7 + j * 0.27), -18.7, 105),
                    (s * (7.2 + j * 0.37), -19, 100 + 1.3 * cos(j)),
                ],
                [0.84, 0.92, 0.85, 0.77, 0.63, 0.13],
                hair,
                ["723e27", "562919", "904b2d"][j % 3],
                "head",
                10,
            )

    def braid(i, p):
        return blend("chest", "head", (p.z - 95) / 13)

    for strand, shade in enumerate(("683321", "85462b", "673626")):
        path = []
        for j in range(52):
            t = j / 51
            twist = tau * (2.45 * t + strand / 3)
            path.append(
                (
                    8.7 + 4 * t + 1.15 * cos(twist),
                    -19 - 5 * t + 0.84 * sin(twist),
                    108 - 19 * t,
                )
            )
        part.tube(
            path, [1.14 - 0.34 * j / 51 for j in range(52)], hair, shade, braid, 12
        )
    part.tube(
        [(12.7, -24, 88.2), (12.7, -24, 90.8)], [1.6, 1.82], brass, "d8a051", "chest"
    )
    part.tube(
        [(12.7, -24, 89), (13, -24.5, 87), (11.7, -24, 84.5)],
        [1.2, 1.75, 0.18],
        hair,
        "813c20",
        "chest",
    )
