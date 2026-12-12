"""Wrist pose, finger skinning, cuffs and wound dressing."""

from math import sin, cos, tau
import bpy
import numpy as np
from mathutils import Matrix, Vector
from Runa.body import base, cm, hand_point, joint, skin_faces, weights


def grip(side):
    """Pose the original weighted skin by aiming each phalanx in turn."""
    # Palm at rest, then three directions per digit, thumb through little finger.
    if side == "L":
        wrist = Vector((4.1, -19.7, 64.25))
        palm = Matrix.Rotation(0.38, 3, "Z")
        palm = Matrix.Rotation(-0.26, 3, "Y") @ Matrix.Rotation(-0.23, 3, "X") @ palm
        fingers = [
            [(0.8, -2.6, 0.5), (-0.75, -2.55, 2.1), (-1.75, 0.35, 2.6)],
            [(-1.15, -1.4, 1.75), (-1.3, -0.32, 2), (-1.25, 0.8, 2)],
            [(-1.25, -2.2, 1.8), (-1.4, -0.84, 2.2), (-1.4, 0.62, 2.3)],
            [(-1.6, -2.2, 1.2), (-1.5, -1.32, 1.45), (-1.5, -0.35, 1.9)],
            [(-1.3, -1.6, 0.45), (-1.1, -1.3, 0.85), (-1.2, -1.1, 1.25)],
        ]
    else:
        wrist = Vector((4, -25, 72))
        palm = Matrix.Rotation(-0.08, 3, "Z") @ Matrix.Rotation(0.11, 3, "Y")
        fingers = [
            [(1.8, 2, 0.3), (2.2, 1.9, -1.3), (1.6, 1.1, -1.75)],
            [(2.2, 0.3, -1.2), (1.4, 1.3, -1.15), (0.9, 2.2, -1.35)],
            [(2.8, 0.3, -0.85), (2, 1.0, -0.7), (1.0, 2.2, -0.75)],
            [(2.6, 0.15, -0.7), (1.7, 0.65, -0.76), (0.85, 1.55, -0.67)],
            [(1.7, 0.1, -0.65), (1.1, 0.34, -0.5), (0.95, 1.25, -0.64)],
        ]
    rest = hand_point(side, joint("wrist." + side))
    transforms = {"hand_" + side: (rest, wrist, palm)}
    for digit, directions in enumerate(fingers, 1):
        rotation = palm
        old, new = rest, wrist
        for segment, direction in enumerate(directions, 1):
            key = f"finger{digit}-{segment}.{side}"
            root = hand_point(side, joint(key))
            tip = hand_point(side, joint(key, "tail"))
            new = new + rotation @ (root - old)
            axis = rotation @ (tip - root)
            rotation = (
                axis.rotation_difference(Vector(direction)).to_matrix() @ rotation
            )
            transforms[key.replace("-", "_").replace(".", "_")] = (root, new, rotation)
            old = root

    def deform(i, binding):
        point = hand_point(side, cm(base[i]))
        result = Vector()
        for key, weight in binding.items():
            start, end, rotation = transforms[key]
            result += weight * (end + rotation @ (point - start))
        result /= sum(binding.values())
        if side == "L":
            center, radius = forearm(result.x)
            radial = result - center
            # Turn the palm up and flatten only the soft pads against the linen.
            radial.rotate(Matrix.Rotation(-0.23, 3, "X"))
            radial += radial.normalized() * max(0, (radius - radial.length) * 0.8)
            # Set the thumb pad onto the tapered end.
            radial.y *= 1 - 0.24 * max(0, min(1, (result.z - 66.8) / 2)) * max(
                0, min(1, (result.x - 1.5) / 2.7)
            )
            result = center + radial
            # Raise the palm pad under the wrap without moving the wrist.
            result.z += max(0, 0.55 - (result.x / 5) ** 2) * max(
                0, min(1, (67 - result.z) / 2)
            )
        return result

    return deform


def settle_palm(points, faces):
    # Relax the web of the thumb where the opposing rotations meet.
    neighbors: list[set[int]] = [set() for _ in points]
    for ring, _ in faces:
        for a, b in zip(ring, ring[1:] + ring[:1]):
            neighbors[a].add(b)
            neighbors[b].add(a)
    for _ in range(3):
        adjusted = points.copy()
        for i, p in enumerate(points):
            t = min(1, max(0, 3.8 - (p - Vector((3.6, -27, 66.8))).length))
            if t > 0:
                nearby = neighbors[i]
                average = sum((points[j] for j in nearby), Vector()) / len(nearby)
                adjusted[i] = p.lerp(average, t * 0.7)
        points[:] = adjusted


def cloth_point(x, angle, lift):
    center, radius = forearm(x)
    # The wrist flattens just beyond the supporting thumb.
    taper = max(0, min(1, (x - 1.5) / 2.7))
    r = radius + lift
    return center + Vector(
        (0, cos(angle) * (r - 1.35 * taper), sin(angle) * (r - 0.57 * taper))
    )


def build(part):
    skin = part.material("Skin", 0.55, texture="young_lightskinned_female_diffuse")
    for side in ("L", "R"):
        ids: dict[int, int] = {}
        faces: list = []
        wrist = joint("wrist." + side)
        axis = (joint("finger3-1." + side) - wrist).normalized()

        def visible(i, axis=axis, wrist=wrist, side=side):
            v = base[i]
            return (
                (v.x if side == "L" else -v.x) > 3.78
                and v.z > 0.78
                and (cm(v) - wrist).dot(axis) > -2.4
            )

        for indices, uv in skin_faces:
            if all(visible(i) for i in indices):
                faces.append(([ids.setdefault(i, len(ids)) for i in indices], uv))
        original = list(ids)

        bindings = []
        for i in original:
            result: dict[str, float] = {}
            for bone, w in weights[i].items():
                key = (
                    bone.replace("-", "_").replace(".", "_")
                    if bone.startswith("finger")
                    else "hand_" + side
                )
                result[key] = result.get(key, 0) + w
            bindings.append(result)

        posed = grip(side)
        points = [posed(i, binding) for i, binding in zip(original, bindings)]
        if side == "L":
            settle_palm(points, faces)
        part.surface(
            points,
            faces,
            skin,
            "ac9586",
            lambda i, p: bindings[i],
        )

    bracer(part)
    dressing(part)


def bracer(part):
    hide = part.material("Bracer", 0.67)
    rows = []
    tints = []
    # Flared elbow, compressed leather and a turned edge at the wrist.
    for x, y, z, radius, tint in [
        (22, -12, 64, 5.9, "422817"),
        (19, -16.5, 63.3, 5.8, "67422e"),
        (17, -17.5, 63.8, 5.5, "744c33"),
        (15, -17.8, 63.8, 4.86, "583727"),
        (13, -18.5, 64, 4.71, "734931"),
        (10, -19.2, 63.9, 4.28, "84523a"),
        (8.3, -19.7, 63.8, 4.04, "472d22"),
        (8, -19.8, 63.8, 4.35, "714329"),
        (7.7, -19.9, 63.8, 4.38, "a5734e"),
        (7.35, -20, 63.75, 4.24, "543125"),
        (7, -20, 63.75, 4.23, "805437"),
        (5.5, -20.4, 63.5, 3.97, "8d5834"),
        (5.2, -20.5, 63.5, 3.93, "523023"),
        (4.9, -20.6, 63.5, 4.01, "976448"),
        (4.45, -20.8, 63.5, 3.97, "ae815a"),
        (4.2, -20.8, 63.5, 3.75, "603a29"),
        (4.1, -20.8, 63.5, 2.9, "382117"),
    ]:
        row = []
        for i in range(48):
            a = tau * i / 48
            r = radius + 0.09 * sin(6 * a + x * 0.25) + 0.06 * sin(11 * a + x * 0.7)
            row.append((x + 0.12 * sin(a * 5), y - r * cos(a), z + r * sin(a)))
            tints.append(tint)
        rows.append(row)
    part.rings(rows, hide, lambda i, p: tints[i], "forearm_L")
    for i in range(24):
        part.tube(
            [
                (6.24, -20.23 - r * cos(a), 63.65 + r * sin(a))
                for t, r in [(0, 3.9), (0.05, 4.23), (0.15, 4.23), (0.2, 3.9)]
                for a in [tau * i / 24 + t]
            ],
            [0.095] * 4,
            hide,
            "cca477",
            "forearm_L",
            6,
        )


def forearm(x):
    """Centre and outer cloth radius on the taper from elbow to wrist."""
    t = (x + 20) / 24
    return Vector((x, -25 + 8 * (1 - t) ** 4, 67 + 5 * t)), 5.8 - 1.9 * t


def linen(part):
    """Bake a continuous stain across the overlapping turns, in arm coordinates."""
    size = 512
    v, u = (np.indices((size, size)) + 0.5) / size
    rng = np.random.default_rng(62)

    def noise(count):
        field = rng.normal(size=(count, count))
        x, y = u * count, v * count
        i, j = x.astype(int), y.astype(int)
        a, b = x - i, y - j
        right, above = (i + 1) % count, (j + 1) % count
        return (1 - b) * ((1 - a) * field[j, i] + a * field[j, right]) + b * (
            (1 - a) * field[above, i] + a * field[above, right]
        )

    def save(name, rgb, data=True):
        image = bpy.data.images.new(name, size, size, is_data=data)
        pixels = np.stack((*rgb, np.ones_like(u)), axis=-1)
        image.pixels.foreach_set(pixels.astype(np.float32).ravel())
        image.filepath_raw = str(part.output / (name + ".png"))
        image.file_format = "PNG"
        image.save()

    # Flax yarn with irregular spacing and alternating warp and weft.
    mottling, fibres, fuzz = noise(12), noise(76), noise(340)
    warp = tau * u * 88 + 0.58 * mottling
    weft = tau * v * 80 + 0.43 * noise(17)
    relief = (
        0.07 * (np.cos(warp) + np.cos(weft))
        + 0.055 * np.cos(warp / 2) * np.cos(weft / 2)
        + 0.034 * fuzz
    )
    dy, dx = np.gradient(relief)
    save("LinenNormal", (0.5 - dx, 0.5 + dy, np.ones_like(u)))

    # A dark centre, a rusty tide mark and smaller patches of seepage.
    x, y = 28 * v - 22, 31 * (u - 0.47)
    distance = (
        np.minimum.reduce(
            [
                np.hypot((x + 11.5) / 3.5, y / 3.4),
                np.hypot((x + 8.4) / 2.1, (y - 1.6) / 1.6),
                np.hypot((x + 14.4) / 1.7, (y + 1.6) / 1.4),
                np.hypot((x + 5.3) / 1.0, (y + 1.2) / 0.85),
                np.hypot((x + 10.4) / 1.2, (y - 4.0) / 1.3),
            ]
        )
        + 0.13 * mottling
        + 0.14 * fibres
        + 0.11 * fuzz
    )
    stain = np.clip(2.7 - 1.95 * distance, 0, 1)
    dark = np.clip(1.45 - 1.4 * distance, 0, 1)
    dye = 0.89 + relief + 0.048 * mottling + 0.07 * fibres
    save(
        "Linen",
        [
            np.clip(dye * ((1 - stain) * flax + stain * rust * (1 - 0.54 * dark)), 0, 1)
            for flax, rust in zip((0.89, 0.76, 0.61), (0.62, 0.2, 0.13))
        ],
        False,
    )
    rough = 0.85 - 0.21 * dark + 0.048 * fibres + 0.24 * relief
    save("LinenRoughness", (rough, rough, rough))
    return part.material(
        "Bandage", "LinenRoughness", texture="Linen", normal="LinenNormal"
    )


def dressing(part):
    wrap = linen(part)
    # Each seam has a position along the arm and its own bias across the front.
    edges = [
        (-20, -0.5),
        (-17.8, 0.8),
        (-14.1, 1.35),
        (-11.3, 0.45),
        (-8.2, -1.25),
        (-5.5, -1.8),
        (-2.5, -0.15),
        (0.6, 1.3),
        (4.3, 0.23),
    ]
    # Enclose the wrist and elbow beneath the strips.
    n = 64
    lining = []
    for x in [-19.8, -18, -16, -14, -11, -8, -5, -2, 1, 3.7]:
        lining.append(
            [cloth_point(x, a, -0.29) for a in [tau * i / n for i in range(n)]]
        )
    part.rings(lining, wrap, "856544", "forearm_R")
    for j, ((start, left), (end, right)) in enumerate(zip(edges, edges[1:])):
        points, heights, faces, tints = [], [], [], []
        # The leading lip turns under the wrap. The opposite edge is buried
        # under the lip of the previous turn, leaving a narrow contact shadow.
        profile = [
            (0, -0.23, "635141"),
            (0, -0.17, "806857"),
            (0.03, -0.11, "b39979"),
            (0.22, 0.02, "e2ccaf"),
            (0.52, 0.06, "f7ebd9"),
            (0.67, 0.035, "e8d7bc"),
            (0.84, 0.095, "faf5df"),
            (0.94, 0.17, "f5e5cb"),
            (0.99, 0.16, "fff9e3"),
            (1, 0.04, "b89d79"),
            (0.99, -0.21, "715941"),
        ]
        for k, (t, lift, tint) in enumerate(profile):
            for i in range(n):
                a = tau * i / n
                x0 = start + left * sin(a) - (0.88 if j else 0)
                x1 = end + right * sin(a)
                x = x0 + t * (x1 - x0) + 0.15 * sin(4 * a + j) + 0.042 * sin(13 * a - j)
                ripple = 0.061 * sin(5 * a + 3 * t + j) + 0.036 * sin(13 * a - 2 * t)
                points.append(cloth_point(x, a, lift + ripple))
                heights.append((x + 22) / 28)
                tints.append(tint)
            if k:
                for i in range(n):
                    b = (k - 1) * n + i
                    c = (k - 1) * n + (i + 1) % n
                    indices = (b, c, c + n, b + n)
                    u0, u1 = i / n, (i + 1) / n
                    faces.append(
                        (
                            indices,
                            [
                                (u0, heights[b]),
                                (u1, heights[c]),
                                (u1, heights[c + n]),
                                (u0, heights[b + n]),
                            ],
                        )
                    )
        part.surface(points, faces, wrap, lambda i, p: tints[i], "forearm_R")
