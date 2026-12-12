"""Fitted face, eyes, brows and tied hair."""

from math import sin, cos, tau, exp
from random import Random

import numpy as np
from mathutils import Vector
from Humans import age, coil, millinery, ferryman
from Humans.body import blend, cm, source, weights, obj
from Humans.textures import load, save


def proxy(figure, name):
    base = figure.base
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
    if len(fitted) != len(points):
        raise ValueError(f"Missing fitted vertices for {name}")
    return [figure.face(cm(p)) for p in fitted], faces


def complexion(part):
    settings = part.spec["skin"]
    # The face island in the hm08 atlas runs left to right from crown to chin.
    rgba = load(source, "young_lightskinned_female_diffuse")
    region = np.s_[740:1240, 1500:2000]
    skin = rgba[region][:, :, :3]
    y, x = np.mgrid[-250:250, 1500:2000]

    def wash(u, v, w, h):
        return np.exp(-(((x - u) / w) ** 2 + ((abs(y) - v) / h) ** 2))

    eye = wash(1720, 66, 22, 40)
    cheek = wash(1770, 91, 35, 44)
    nose = wash(1786, 0, 22, 27)
    lips = wash(1860, 0, 20, 38)
    crease = wash(1742 - 0.006 * (abs(y) - 62) ** 2, 63, 3, 25)
    # Track the lower socket, outer canthus and folds beside the mouth.
    # Vary their depth and length slightly on the two sides of the atlas.
    lines = settings["lines"]
    fold = wash(1748 - 0.01 * (abs(y) - 65) ** 2, 65, 3.2, 34)
    fold += wash(1717 + 0.45 * (abs(y) - 96), 103, 1.8, 14)
    fold += wash(1714 - 0.16 * (abs(y) - 96), 101, 1.7, 17)
    fold += 0.63 * wash(1833, 53 + 0.45 * (x - 1833) + 0.04 * y, 35, 5.2)
    fold += 0.52 * wash(1874, 51 + 0.13 * (x - 1874), 17, 3.1)
    fold += wash(1662 - 0.0015 * y * y + 1.5 * np.sin(y / 17), 15, 2.4, 62)
    fold += 0.75 * wash(1647 - 0.001 * y * y, 20, 2.5, 57)
    crease += lines * fold
    skin *= 1 - lines * wash(1744, 68, 14, 37)[:, :, None] * [0.08, 0.12, 0.084]
    # Warm windburn, cool hollows, a slightly uneven dusting of freckles.
    rng = np.random.default_rng(61)
    spots = np.zeros_like(eye)
    for _ in range(335):
        u, v = rng.normal(1768, 17), rng.normal(0, 74)
        row, col = int(v) + 250, int(u) - 1500
        patch = np.s_[max(0, row - 8) : max(0, row + 9), col - 8 : col + 9]
        r = rng.uniform(0.6, 1.9)
        spots[patch] += np.exp(
            -((x[patch] - u) ** 2 + (y[patch] - v) ** 2) / r**2
        ) * rng.uniform(0.07, 0.36)
    skin *= (1 - np.clip(settings["freckles"] * spots, 0, 0.40) - 0.22 * crease)[
        :, :, None
    ]
    skin *= 1 - eye[:, :, None] * [0.27, 0.34, 0.25]
    skin *= 1 - settings["flush"] * (cheek + 0.75 * nose)[:, :, None] * [
        0.07,
        0.27,
        0.21,
    ]
    skin *= 1 - lips[:, :, None] * [0.15, 0.48, 0.46]
    skin *= 1 - wash(1860, 0, 5, 42)[:, :, None] * 0.53
    if part.spec["shape"]["age"]:
        crease += age.wrinkles(skin, x, y, wash, part.spec["shape"]["age"])
    save(part, "Complexion", rgba)
    # Very fine pores break up the specular lobe without imposing a cloth weave.
    grain = rng.normal(0, 1, x.shape) * wash(1760, 0, 170, 148)
    rough = np.zeros_like(rgba)
    rough[:, :, 0] = settings["roughness"]
    rough[region][:, :, 0] += 0.055 * grain - 0.13 * nose - 0.17 * lips - 0.07 * eye
    rough[:, :, 3] = 1
    save(part, "SkinRoughness", rough, True)
    normal = np.ones_like(rgba)
    normal[:, :, :2] = 0.5
    dv, du = np.gradient(settings["detail"] * (0.045 * grain - 0.065 * crease))
    normal[region][:, :, 0] -= du
    normal[region][:, :, 1] += dv
    save(part, "SkinNormal", normal, True)


def eyes(part):
    # Keep the fitted eye sockets and the original UVs. Deepen the limbal
    # rings and dilate the pupils for a traveller sitting in a dark vault.
    rgba = load(source, "bluegreen_eye")
    v, u = np.mgrid[:1024, :1024]
    tint = np.array(list(bytes.fromhex(part.spec["skin"]["iris"]))) / 255
    for cx, cy in ((722, 719), (300, 307)):
        x, y = u - cx, v - cy
        r = np.hypot(x, y)
        iris = np.clip((125 - r) / 14, 0, 1)
        pupil = np.clip((r - 46) / 8, 0, 1)
        rim = np.clip((r - 97) / 16, 0, 0.72)
        rgb = rgba[:, :, :3]
        rgb *= 1 - iris[:, :, None] * [0.05, 0.16, 0.22]
        rgb *= 1 - iris[:, :, None] * (1 - tint)
        rgb *= (1 - iris * (1 - pupil * (1 - rim)))[:, :, None]
        # A small painted catchlight remains legible below the hood at 720p.
        rgb += np.exp(-((x - 29) ** 2 + (y - 19) ** 2) / 21**2)[:, :, None]
    save(part, "Iris", rgba)
    eye = part.material("Eye", 0.18, texture="Iris")
    part.surface(
        *proxy(part.figure, "low-poly"),
        eye,
        "ffffff",
        lambda i, p: {"eye_L" if p.x > 0 else "eye_R": 1},
    )
    if part.spec["hair"]["style"] == "beard":
        # The beard style supplies its own bushier, greying brows.
        return
    brow = part.material("Brow", 0.72, texture="eyebrow001", masked=True)
    points, faces = proxy(part.figure, "eyebrow001")
    for p in points:
        lift = part.spec["shape"]["brows"][0 if p.x > 0 else 1] * exp(
            -(((abs(p.x) - 1.8) / 1.2) ** 2)
        )
        p.z += lift
        p.y -= lift * 0.52
    part.surface(points, faces, brow, part.spec["hair"]["brow"], "head")


def portrait(part):
    complexion(part)
    skin = part.material(
        "Skin", "SkinRoughness", texture="Complexion", normal="SkinNormal"
    )
    ids: dict[int, int] = {}
    faces = []
    figure = part.figure
    base = figure.base
    for indices, uv in figure.skin_faces:
        if all(base[i].y * 10 > figure.neck for i in indices):
            faces.append(([ids.setdefault(i, len(ids)) for i in indices], uv))
    original = list(ids)

    def bind(i, p):
        data = weights[original[i]]
        side = "L" if p.x > 0 else "R"
        upper = data.get("orbicularis03." + side, 0)
        lower = data.get("orbicularis04." + side, 0)
        if upper + lower > 0:
            return {
                "head": max(0, 1 - upper - lower),
                "upper_" + side: upper,
                "lower_" + side: lower,
            }
        return blend("neck", "head", (p.z - 95) / 8)

    points = []
    shape = part.spec["shape"]
    for i in original:
        p = base[i].copy()
        x, z = abs(p.x) * 10, p.y * 10 - figure.pivot.z + 65.1145
        if p.z > 0.8:
            # Prominent cheekbones, hollow cheeks and a lopsided set to the mouth.
            p.z += (
                shape["cheeks"]
                * 0.026
                * exp(-(((x - 4.6) / 1.8) ** 2) - ((z - 65.4) / 1.1) ** 2)
            )
            p.z -= (
                shape["cheeks"]
                * 0.034
                * exp(-(((x - 4.2) / 1.6) ** 2) - ((z - 62.7) / 1.6) ** 2)
            )
            p.y -= (
                shape["mouth"]
                * (0.009 if p.x > 0 else 0.021)
                * exp(-((x - 2.2) ** 2) - (z - 62) ** 2)
            )
        # Broaden the jaw and bring the chin forward. Keep both jaw and
        # nasal bridge offsets clear of the eyelid loops.
        p.z += (
            (shape["jaw"] - 1)
            * 0.18
            * exp(-((x / 2.6) ** 2) - ((z - 59.6) / 1.4) ** 2)
            * max(0, min(1, p.z))
        )
        p.x *= 1 + (shape["jaw"] - 1) * exp(-(((z - 61) / 2.9) ** 2))
        p.z += (
            (shape["nose"] - 1)
            * 0.22
            * exp(-((x / 1.4) ** 2) - ((z - 64.2) / 2.2) ** 2)
            * max(0, min(1, p.z))
        )
        if shape["age"] and p.z > 0.8:
            age.profile(p, x, z, shape["age"])
        if shape["crook"] and p.z > 0.8:
            # Healed bridge with a displaced ridge and a slight counterturn
            # at the tip. Leave both inner eye corners on the original rim.
            ridge = exp(-((x / 1.42) ** 2) - ((z - 66.13) / 1.24) ** 2)
            tip = exp(-((x / 1.88) ** 2) - ((z - 64.1) / 0.99) ** 2)
            p.x += shape["crook"] * (0.094 * ridge - 0.035 * tip)
            p.z += abs(shape["crook"]) * 0.086 * ridge
        points.append(figure.face(cm(p)))
    part.surface(points, faces, skin, part.spec["skin"]["face"], bind)
    # The lash roots follow the same lid edge and weights through a blink.
    lash = part.material("Lashes", 0.63)
    for sign in (-1, 1):
        # hm08 left upper lid. The mirrored edge has a fixed index offset.
        rim = [6844, 6841, 6838, 6785, 6784, 6790, 6793, 6796, 6799, 6802, 6805]
        roots = [ids[j if sign > 0 else j - 6784] for j in rim]
        lashes = []
        for j, i in enumerate(roots):
            fullness = sin((j + 0.5) * tau / (2 * len(roots)))
            lashes.append(points[i])
            lashes.append(points[i] + Vector((sign * 0.21, -0.25, 0.09)) * fullness)
        quads = [
            ([j, j + 1, j + 3, j + 2], [(0, 0), (1, 0), (1, 1), (0, 1)])
            for j in range(0, len(lashes) - 2, 2)
        ]
        if sign > 0:
            quads = [(idx[::-1], uv) for idx, uv in quads]
        part.surface(lashes, quads, lash, "3b211e", lambda i, p: bind(roots[i // 2], p))
    eyes(part)


def strands(part):
    # A continuous, tileable colour and tangent normal field on the plait.
    # Use the alpha channel to separate fine fibres along the edges of cards.
    y, x = np.mgrid[0:512, 0:256]
    u, v = x / 256, y / 512
    flow = u + 0.015 * np.sin(tau * (v + 2 * u)) + 0.005 * np.cos(tau * (2 * v - u))
    fibres = (
        np.sin(tau * flow * 53)
        + 0.7 * np.cos(tau * flow * 91)
        + 0.6 * np.sin(tau * flow * 22)
    )
    shade = (
        0.76
        + 0.23 * fibres
        + 0.19 * np.sin(tau * flow * 9)
        + 0.09 * np.sin(tau * (3 * flow + v))
    )
    edge = np.minimum(u, 1 - u)
    coverage = np.clip((edge - 0.085 - 0.095 * v**3) * 6 + 0.3 * fibres, 0, 1)
    rgba = np.ones((512, 256, 4))
    tint = np.array(list(bytes.fromhex(part.spec["hair"]["tint"]))) / 255
    base = (
        [0.91, 0.94, 1.0]
        if part.spec["hair"]["style"] in {"coil", "beard"}
        else [0.49, 0.60, 0.68]
    )
    rgba[:, :, :3] = shade[:, :, None] * base * tint
    rgba[:, :, 3] = coverage
    save(part, "Strands", rgba)
    rgba[:, :, 0] = 0.5 + 0.14 * np.gradient(fibres, axis=1)
    rgba[:, :, 1] = 0.5
    rgba[:, :, 2:] = 1
    save(part, "StrandsNormal", rgba, True)
    swept = part.spec["hair"]["style"] == "swept"
    return (
        part.material(
            "Hair", 0.73 if swept else 0.57, texture="Strands", normal="StrandsNormal"
        ),
        part.material(
            "Locks",
            0.72 if swept else 0.56,
            texture="Strands",
            normal="StrandsNormal",
            masked=True,
        ),
    )


def smooth(knots, steps=4):
    # Interpolate the centre and width together so narrow tips still curl.
    path = list(map(Vector, knots))
    path = [path[0], *path, path[-1]]
    result = []
    for a, b, c, d in zip(path, path[1:], path[2:], path[3:]):
        for i in range(steps):
            t = i / steps
            result.append(
                b
                + 0.5
                * t
                * (
                    (c - a)
                    + t * ((2 * a - 5 * b + 4 * c - d) + t * (3 * (b - c) + d - a))
                )
            )
    return result + [path[-1]]


def card(part, mat, knots, color, bind="head"):
    path = smooth(knots)
    points: list = []
    quads = []
    # Arch each strip across its width and tilt it with the sweep of the lock.
    for j, p in enumerate(path):
        tangent = path[min(j + 1, len(path) - 1)] - path[max(0, j - 1)]
        side = Vector((-tangent.z, 0, tangent.x)).normalized()
        for i in range(5):
            u = i / 4
            a = len(points)
            points.append(
                p.xyz
                + side * ((u - 0.5) * p.w)
                + Vector((0, 0.55 * p.w * (u - 0.5) ** 2, 0))
            )
            if j and i:
                v0, v1 = (j - 1) / (len(path) - 1), j / (len(path) - 1)
                quads.append(
                    (
                        [a - 6, a - 5, a, a - 1],
                        [(u - 0.25, v0), (u, v0), (u, v1), (u - 0.25, v1)],
                    )
                )
    if part.spec["hair"]["style"] == "swept" and "cap" not in part.spec["layers"]:
        # Move the parting forward with the brow of an upright head.
        shift = part.figure.face(part.figure.joint("eye.L")).y + 18.0
        for point in points:
            point.y += shift * min(1, max(0, (point.z - 103) / 12))
    if "cap" in part.spec["layers"] and part.spec["hair"]["style"] == "plait":
        for point in points:
            # Pin back the temple locks clear of the frames and tuck the
            # parting under the band of the cap.
            point.y += 3.1 * min(1, abs(point.x) / 6)
            fall = min(1, max(0, (108 - point.z) / 11))
            point.y += 2 * fall
            point.x *= 1 + 0.085 * sin(point.z * 0.7) * fall
            point.z = min(point.z, 118.3)
    part.surface(points, quads, mat, color, bind)


def crown(part, hair):
    # A fitted foundation under the swept front, high at the temples,
    # falling into the nape. Derive its depth from the actual skull.
    figure = part.figure
    skull = [figure.face(cm(v)) for v in figure.base if v.y * 10 > figure.pivot.z + 5]
    front = min(p.y for p in skull)
    back = max(p.y for p in skull)
    centre = (front + back) / 2
    depth = (back - front) / 2 + 1.0
    top = max(p.z for p in skull) + 1.2
    rows = []
    for j in range(17):
        row = []
        t = j / 16
        for i in range(72):
            a = tau * i / 72
            fall = max(0, cos(a))
            start = 104 + 12 * fall**1.4 + 0.52 * sin(4 * a)
            if "cap" in part.spec["layers"]:
                # Keep the opaque hairline behind the finer swept locks.
                start += 3.3 * min(1, 2.6 * fall) * (1.25 - 0.73 * fall)
            z = start + t * (top - start)
            taper = (1 - max(0, (z - 114) / (top - 114)) ** 2) ** 0.5
            r = max(0.03, taper) * (1 + 0.012 * sin(21 * a + 3 * t))
            row.append((8.55 * r * sin(a), centre - depth * r * cos(a), z))
        rows.append(row)
    part.rings(rows, hair, "783e27", "head", caps="cap" not in part.spec["layers"])


def pinned(part, hair, locks):
    """Sweep a deep part behind the temples. Leave loose curls at the jaw."""
    rng = Random(72)
    # Sweep the part from one side under the band, above the brows.
    for side in (-1, 1):
        for j in range(12):
            t = j / 11
            shade = rng.choice(("8e543a", "b9764d", "673f32", "915742", "c18a56"))
            card(
                part,
                locks,
                [
                    (2.65, -20, 118.1, 1.6),
                    (2.5 + side * (1.4 + t), -21.75, 117.4 + 0.38 * t, 2.1),
                    (
                        side * (4.1 + 0.65 * t),
                        -21.48 + 0.4 * t,
                        116.36 + 1.2 * t + side * 0.3,
                        2.5,
                    ),
                    (side * (6.21 + t), -19.82 + 1.36 * t, 114.8 + 1.1 * t, 2.29),
                    (side * (7.35 + t), -17.65 + 1.12 * t, 112.42 + 1.37 * t, 1.7),
                    (side * 8.2, -15.3, 111, 0.38),
                ],
                shade,
            )
        # Solid curved locks give a silhouette from the counter aisle too.
        # The varying widths tuck in at the ear, then fan back out.
        for j in range(6):
            t = j / 5
            path = smooth(
                [
                    (side * 7.8, -15 + 5 * t, 114.7),
                    (side * (7.7 + t), -16.5 + 6 * t, 110),
                    (side * (7.26 + 1.4 * t), -17.45 + 8 * t, 106.7 + 0.6 * sin(j)),
                    (side * (7.75 + t), -16.7 + 7 * t, 103.4 + 0.78 * cos(j)),
                    (side * (6.26 + 1.4 * t), -15.65 + 5 * t, 100 + 0.76 * sin(j)),
                    (side * (6.56 + t), -15.9 + 5 * t, 99 + 0.75 * cos(j)),
                ]
            )
            radii = [
                max(0.09, min(1.12, (len(path) - i) * 0.15)) for i in range(len(path))
            ]
            part.tube(
                path,
                radii,
                hair,
                ("754230", "8c5339", "764635")[j % 3],
                "head",
                12,
                0.048,
            )
        for j in range(13):
            t = j / 12
            shade = rng.choice(("8b4d36", "c77a51", "784631", "a15b39", "ca9464"))
            card(
                part,
                locks,
                [
                    (side * (6.35 + t), -19.45, 115.8, 0.9),
                    (side * (6.6 + 1.82 * t), -18.7 + 0.45 * t, 112.2, 1.64),
                    (
                        side * (6.55 + 2.4 * t),
                        -18.9 + 1.33 * t,
                        109 + 0.58 * cos(j),
                        2.04,
                    ),
                    (
                        side * (5.8 + 2.46 * t),
                        -19.7 + 1.31 * t,
                        106.5 + 0.88 * sin(j),
                        1.84,
                    ),
                    (side * (6.19 + 2.78 * t), -19.3 + 1.36 * t, 104 + sin(j), 1.51),
                    (
                        side * (5.41 + 2.86 * t),
                        -18.5 + 0.71 * t,
                        102 + 1.24 * cos(j),
                        0.95,
                    ),
                    (
                        side * (5.95 + 1.7 * t),
                        -17.74 + 0.57 * t,
                        100.5 + 2.1 * cos(j),
                        0.07,
                    ),
                ],
                shade,
            )

        # Silver wisps at the temples break the edge of the thicker curls.
        for j in range(8):
            t = j / 7
            shade = rng.choice(("ecd6b8", "e0b989", "af8e73", "d3a16d"))
            card(
                part,
                locks,
                [
                    (side * (5.7 + 0.52 * t), -20.49, 116.6, 0.26),
                    (side * (6.4 + 1.42 * t), -19.99, 114 + 0.24 * sin(j), 0.61),
                    (side * (6.61 + 1.67 * t), -19.31, 111.3, 0.52),
                    (side * (6.1 + 2.24 * t), -19.52 + 0.48 * t, 109.1 + sin(j), 0.4),
                    (
                        side * (5.95 + 1.91 * t),
                        -20.06 + 0.43 * t,
                        106 + 0.81 * cos(j),
                        0.28,
                    ),
                    (side * (6.94 + 1.73 * t), -19.5, 103.4 + 1.4 * sin(j), 0.06),
                ],
                shade,
            )


def fringe(part, locks):
    rng = Random(61)
    # Broad cards fill the crown. Finer, staggered strips describe a side part.
    for s in (-1, 1):
        for j in range(15):
            t = j / 14
            edge = 6.35 + 3.4 * t
            depth = 20.9 - 2.5 * t + rng.uniform(-0.36, 0.36)
            color = rng.choice(("8e4929", "904b30", "733621", "99522e", "7b3b28"))
            card(
                part,
                locks,
                [
                    (1.45, -18.6, 117.65, 0.65),
                    (1.45 + s * (1 + 1.1 * t), -20.45 + t, 119.5 + 2.2 * t, 4.2),
                    (s * (3.45 + 2.6 * t), -depth - 0.9, 116.8 + 3.55 * t, 4.3),
                    (s * (edge - 0.55), -depth, 113.9 + 2.65 * t, 3.8),
                    (s * (edge + 0.42), -depth + 0.2, 110.1 + 1.5 * t, 3.6),
                    (
                        s * (edge + 0.8 + 0.65 * sin(j)),
                        -depth + 1.65,
                        106 + sin(j),
                        2.7,
                    ),
                    (
                        s * (edge + 0.73 * cos(j)),
                        -depth + 4.2,
                        101 + 3 * sin(2 * j),
                        1.5,
                    ),
                    (s * (edge + 0.4), -depth + 6, 94 + 1.9 * cos(j), 0.24),
                ],
                color,
            )
    # A few flyaways cross the part and break the straight hairline.
    for j in range(5):
        t = j / 4
        card(
            part,
            locks,
            [
                (2.5, -19, 118, 0.5),
                (1.2, -21.6, 118.8 + 1.7 * t, 1.15),
                (-1.8, -22.3, 116.4 + 2.6 * t, 0.94),
                (-4.45 - t, -22.1, 114.95 + 2 * t, 0.71),
                (-5.35 - t, -22.45, 112.4 + t, 0.43),
                (-5.05 - t, -22.6, 109.3 + 1.7 * t, 0.07),
            ],
            rng.choice(("985136", "b96b3e", "733e2c")),
        )
    # Gather the temple hair under tension at the start of the plait.
    for j in range(11):
        t = j / 10
        card(
            part,
            locks,
            [
                (2, -18.5, 117.7, 1),
                (4 + t, -21, 118.5 + t, 3.1),
                (6 + 2 * t, -21.55, 115.5 + 1.25 * t, 3.1),
                (7 + 2.8 * t, -21.65, 111.5 + 1.9 * t, 2.9),
                (7.2 + 1.85 * t, -22.1, 109.3 + 1.3 * t, 2.6),
                (8.5 + 1.1 * t, -22.95, 107.4 + t, 1.9),
                (9.8, -21, 105.5, 0.56),
            ],
            rng.choice(("80462f", "9c5738", "844328", "794128")),
        )
    for j in range(9):
        t = j / 8
        card(
            part,
            locks,
            [
                (1.4, -19.4, 117.4, 0.5),
                (0.1, -21, 118.4 + t, 2.35),
                (-3.7, -21.8, 115.7 + 2.6 * t, 1.9),
                (-6.2 - t, -21.35, 113.5 + 2.3 * t, 1.55),
                (-5.65 - 2 * t, -21.4 + 0.25 * t, 109 + 0.6 * cos(j), 1.05),
                (-6.8 - 1.8 * t, -21.6, 106 + 1.4 * sin(j), 0.54),
                (-6.2 - 2 * t, -21.5, 100.5 + 2 * cos(j), 0.08),
            ],
            rng.choice(("8b4526", "aa5830", "853821", "a95c36")),
        )
    for s in (-1, 1):
        for j in range(6):
            t = j / 5
            card(
                part,
                locks,
                [
                    (s * 4, -20.35, 117.8, 1.3),
                    (s * (5.4 + t), -21.1, 115 + t, 1.2),
                    (s * (6.5 + 0.4 * t), -21.8, 112.35, 1.4),
                    (s * (4.91 + 1.7 * t), -21.97, 108 + sin(j), 0.7),
                    (s * (5.66 + 1.5 * t), -22.9, 105 + 1.2 * cos(j), 0.4),
                    (s * (4.95 + 1.4 * t), -22.5, 101 + 2 * sin(j), 0.09),
                ],
                rng.choice(("77321e", "a14e29", "9c4926")),
            )


def plait(part, hair, locks):
    def braid(i, p):
        return blend("chest", "head", (p.z - 96) / 12)

    # A three-strand braid alternates over and under at each crossing.
    centre = smooth(
        [
            (8, -16, 110),
            (8.5, -21.8, 105),
            (8.9, -23, 100),
            (10, -23.3, 96),
            (12.3, -22.5, 90),
            (13, -23, 85),
        ],
        16,
    )
    for strand, shade in enumerate(("904e32", "ad603e", "80462f")):
        path = []
        radii = []
        wisps = []
        for j, p in enumerate(centre):
            t = j / (len(centre) - 1)
            twist = tau * (2.25 * t + strand / 3)
            taper = (1 - 0.2 * t) * min(1, 1.5 * (1 - t) + 0.77)
            offset = Vector((1.34 * sin(twist), 0.72 * sin(2 * twist), 0)) * taper
            path.append(p + offset)
            radii.append((1.3 * taper, 1.19 * taper))
            if j % 4 == 0:
                wisps.append(
                    (*(p + offset + Vector((0, -taper * 1.21, 0))), 1.77 * taper)
                )
        part.tube(path, radii, hair, shade, braid, 18, 0.038)
        card(part, locks, wisps, shade, braid)
    brass = part.material("Ferrule", 0.34, 0.8)
    part.tube(
        [(13, -23, z) for z in (84, 84.25, 84.47, 85.9, 86.2, 86.45)],
        [1.41, 1.58, 1.36, 1.5, 1.76, 1.69],
        brass,
        "daa452",
        "chest",
        32,
    )
    for j in range(16):
        a = tau * j / 16
        x, y = 13 + cos(a), -23 + sin(a)
        card(
            part,
            locks,
            [
                (x, y, 85, 1.65),
                (x, y, 83, 2.2),
                (x + 0.68 * cos(a) - 0.5, y + 0.5 * sin(a), 81, 1.58),
                (x - 1.3, y + 0.45, 79 + 1.7 * sin(a), 0.25),
            ],
            ("93472c", "b15a33", "713420")[j % 3],
            "chest",
        )


def build(part):
    portrait(part)
    millinery.build(part)
    if "storm-brim" in part.spec["layers"]:
        ferryman.brim(part)
    style = part.spec["hair"]["style"]
    if style == "none":
        return
    hair, locks = strands(part)
    if style == "beard":
        ferryman.beard(part, hair, locks, card, smooth)
        return
    if style == "coil":
        coil.build(part, hair, locks, card)
        return
    if "hood" not in part.spec["layers"]:
        crown(part, hair)
    if style == "swept" and "cap" in part.spec["layers"]:
        pinned(part, hair, locks)
    else:
        fringe(part, locks)
    if style == "plait":
        plait(part, hair, locks)
