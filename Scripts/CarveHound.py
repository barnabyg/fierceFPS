"""Hound authoring. Centimetres, +X forward, Z up, one export per moving pivot."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
from random import Random
import json
import sys
import wave

import bpy
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from Humans.surfaces import finish  # noqa: E402
from Humans.textures import wrapped_noise, save_rgb  # noqa: E402
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[sys.argv.index("--") + 1])
rng_hair = Random(183)


class Swatches:
    output = cuts.out
    recipes: dict = {}

    def material(
        self, label, roughness, metallic=0, texture=None, normal=None, fill=0.025
    ):
        cuts.materials[label] = bpy.data.materials.new(label)
        self.recipes[label] = dict(
            roughness=roughness,
            metallic=metallic,
            texture=texture,
            normal=normal,
            fill=fill,
            masked=False,
        )
        return label


def brindle(part):
    """One 46 cm repeat. Cool charcoal roots break through a coppery undercoat."""
    size = 512
    v, u = np.indices((size, size)) / size
    noise = wrapped_noise(u, v, 419)
    lock = noise(25, 112)
    fibres = noise(82, 480)
    nap = 0.6 * lock + 0.45 * fibres + 0.28 * noise(134, 240)
    stripe = np.sin(
        tau * (4 * u + 1.7 * np.sin(tau * v) / tau + 0.075 * noise(6, 7)) + 0.4 * nap
    )
    bands = np.clip(0.72 * stripe + 0.65 + 0.25 * noise(7, 5), 0, 1)
    hairs = 0.105 * nap + 0.07 * noise(32)
    save_rgb(
        part,
        "Brindle",
        [
            0.62 + 0.28 * bands + hairs,
            0.62 + 0.23 * bands + hairs,
            0.62 + 0.18 * bands + hairs,
        ],
    )
    relief = 0.19 * lock + 0.08 * fibres + 0.055 * bands
    x = np.roll(relief, 1, 1) - np.roll(relief, -1, 1)
    y = np.roll(relief, -1, 0) - np.roll(relief, 1, 0)
    k = 0.5 / np.sqrt(1 + x * x + y * y)
    save_rgb(part, "GuardHairNormal", [0.5 + x * k, 0.5 + y * k, 0.5 + k])
    part.material("Pelt", 0.83, texture="Brindle", normal="GuardHairNormal", fill=0.053)


part = Swatches()
brindle(part)
finish(part, "brass", dict(wear=0.83, detail=1.3, roughness=0.34, tint="e7b364"))
part.material("Sable", 0.43, fill=0.022)
part.material("Amber", 0.21, fill=0.87)
v, u = np.indices((256, 256)) / 256
noise = wrapped_noise(u, v, 518)
bone = (
    0.91 + 0.064 * noise(20, 88) + 0.045 * noise(120) - 0.13 * np.maximum(noise(7), 0)
)
save_rgb(part, "Marrow", (bone, bone, bone))
part.material("Ivory", 0.42, texture="Marrow", fill=0.024)
meshes: list[str] = []

oak = "aa7857"
ash = "f4d6ac"
charcoal = "5b5051"
black = "251c21"
bone_tip = "fee6bc"
gold = "fff1cf"


def export(name):
    # Tints are sRGB paint chips. Unreal reads the FBX vertex channels as linear.
    cuts.export(name, colors_type="LINEAR")
    meshes.append(name)


def skin(rows, color=oak, material="Pelt", vertical=False, n=20):
    """Loft closed sections. One longitudinal UV island keeps hairs aligned around curves."""
    points = []
    faces = [list(range(n))]
    distance = [0.0]
    for i, (x, y, z, a, b) in enumerate(rows):
        if i:
            px, py, pz = rows[i - 1][:3]
            distance.append(
                distance[-1] + ((x - px) ** 2 + (y - py) ** 2 + (z - pz) ** 2) ** 0.5
            )
        for j in range(n):
            c, s = cos(tau * j / n), sin(tau * j / n)
            points.append(
                (x + a * c, y + b * s, z) if vertical else (x, y + a * c, z + b * s)
            )
    for start in range(0, len(points) - n, n):
        for j in range(n):
            p = start + j
            q = start + (j + 1) % n
            faces.append([p, q, q + n, p + n])
    faces.append(list(range(len(points) - n, len(points))))
    cuts.solid(points, faces, material, 0, 18)
    mesh = cuts.parts[-1].data
    tint = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
    for i, point in enumerate(points):
        shade = color(*point) if callable(color) else color
        tint.data[i].color_srgb = tuple(k / 255 for k in bytes.fromhex(shade)) + (1,)
    offset = rng_hair.random()
    circumference = tau * max(0.5 * (a + b) for x, y, z, a, b in rows)
    for face in mesh.polygons:
        if len({i // n for i in face.vertices}) == 1:
            continue
        face.use_smooth = True
        if material != "Pelt":
            continue
        seam = any(i % n == n - 1 for i in face.vertices)
        for loop, i in zip(face.loop_indices, face.vertices, strict=True):
            j = i % n or (n if seam else 0)
            mesh.uv_layers.active.data[loop].uv = (
                offset + distance[i // n] / 46,
                j / n * circumference / 46,
            )


def oval(x, y, z, w, d, h, color, material="Pelt", n=14):
    skin(
        [
            (
                x + w * cos(i * tau / 16),
                y,
                z,
                d * sin(i * tau / 16),
                h * sin(i * tau / 16),
            )
            for i in range(1, 8)
        ],
        color,
        material,
        n=n,
    )


def lock(x, y, z, length, spread, lift, r, color):
    """Tapered guard locks split the long silhouette at the mane, cheek and brush."""
    skin(
        [
            (x, y, z, r * 0.64, r),
            (x - length * 0.42, y + 0.56 * spread, z + lift * 0.6, r * 0.75, r * 0.89),
            (x - length * 0.83, y + spread, z + lift * 0.88, r * 0.35, r * 0.44),
            (x - length, y + spread, z + lift, 0.16, 0.17),
        ],
        color,
        n=8,
    )


# Rib cage, narrow loin, high scapular ridge and a low keel between the shoulders.
skin(
    [
        (-56, 0, 7, 4, 6),
        (-53, 0, 9, 11, 12),
        (-48, 0, 10, 16, 17),
        (-40, 0, 11, 18, 19),
        (-32, 0, 12, 17, 18),
        (-20, 0, 11, 14, 16),
        (-12, 0, 8, 14, 18),
        (-2, 0, 6, 17, 22),
        (10, 0, 6, 19, 25),
        (19, 0, 7, 20, 27),
        (25, 0, 10, 19, 27),
        (32, 0, 14, 17, 23),
        (39, 0, 18, 15, 19),
        (45, 0, 20, 13, 15),
        (48, 0, 21, 8, 11),
    ],
    lambda x, y, z: charcoal if z > 24 else (ash if z < -7 else oak),
    n=32,
)

# Long dorsal mantle, swept cheek ruff and lighter bib. Overlap shingled locks.
for i in range(12):
    x = 39 - 6.7 * i
    z = 35 - 0.19 * (39 - x) + max(0, -x - 10) * 0.17
    for j in range(-2, 3):
        spread = j * 1.5
        lock(
            x,
            4.1 * j,
            z - 1.35 * abs(j),
            rng_hair.uniform(14, 21),
            spread,
            8 - i * 0.55 + rng_hair.uniform(-1, 2) - abs(j),
            4.8,
            rng_hair.choice([charcoal, "786057", "615451", "423a3c"]),
        )
for side in (-1, 1):
    for i in range(8):
        for j in range(3):
            x = 30 - 3 * j + 1.7 * sin(i)
            y = side * (14 + 5 * sin(tau * i / 15) + j)
            z = 33 - 5 * i - j * 1.7
            lock(
                x,
                y,
                z,
                14 + 4 * j + rng_hair.uniform(-1, 3),
                side * 4,
                8 - i * 2,
                5.6 - j * 0.4,
                rng_hair.choice(
                    [ash, "edd1ad", "be956d"] if i >= 4 else [oak, "996341", charcoal]
                ),
            )
    for i in range(6):
        lock(42, side * (4 + i * 1.4), 4 + i * 2, 8, side * 4, -14, 4.7, ash)
# Dark leather neck band with rolled edges, brass nail heads and the hanging bell.
skin(
    [
        (29, 0, 15, 19, 23),
        (30, 0, 15, 21, 25),
        (36, 0, 16, 20, 24),
        (37, 0, 16, 18, 22),
    ],
    "67392c",
    "Sable",
    n=32,
)
for x, z in [(30, 15), (36, 16)]:
    skin(
        [(x - 0.8, 0, z, 20, 24), (x, 0, z, 21.5, 25.5), (x + 0.8, 0, z, 20, 24)],
        gold,
        "Brass",
        n=32,
    )
for i in range(14):
    t = tau * i / 14
    oval(33, 20.7 * cos(t), 15.5 + 24.5 * sin(t), 1.55, 1.3, 1.5, gold, "Brass", n=8)
skin([(37, 0, -10, 1.8, 2), (37, 0, -5, 2, 2)], black, "Sable", True)
skin(
    [
        (37, 0, -19, 5.6, 5.6),
        (37, 0, -18, 6, 6),
        (37, 0, -16.8, 5.1, 5.1),
        (37, 0, -13, 3.9, 3.9),
        (37, 0, -11, 3.6, 3.6),
        (37, 0, -9, 1.5, 1.5),
    ],
    gold,
    "Brass",
    True,
)
oval(37, 0, -19, 1.8, 1.8, 2.6, black, "Sable")
export("Flank")

skin(
    [
        (2, 0, 0, 6, 6),
        (-9, 0, -1, 7, 7),
        (-17, 0, -7, 8, 10),
        (-27, 0, -20, 8, 11),
        (-35, 0, -28, 7, 8),
        (-44, 0, -30, 5, 6),
        (-52, 0, -28, 0.5, 0.7),
    ],
    lambda x, y, z: ash if x < -38 else charcoal,
)
for i in range(6):
    for side in (-1, 1):
        lock(-7 - 5 * i, side * 5, -i * 5, 15, side * 2, -7, 5.4, oak if i < 4 else ash)
export("Tail")

# Skull, whisker pads and dark nose bridge sit under a separate bone mask.
skin(
    [
        (-13, 0, 1, 8, 10),
        (-7, 0, 3, 15, 15),
        (1, 0, 3, 18, 17),
        (10, 0, 3, 16, 15),
        (17, 0, 2, 13, 12),
        (21, 0, 0, 11, 9),
        (30, 0, -1, 9, 7),
        (38, 0, -2, 8, 6),
        (41, 0, -3, 6, 4),
    ],
    lambda x, y, z: ash if z < -2 else charcoal,
)
oval(40, 0, 0, 5, 8, 4.4, "392c30", "Sable", 20)
for side in (-1, 1):
    oval(43.4, side * 3.6, 0.7, 1, 2, 1.3, "120f14", "Sable")
    oval(33, side * 5, -4, 9, 5, 4.6, ash)
    for i in range(3):
        oval(30 + 3 * i, side * 9.8, -4 + (i % 2), 0.55, 0.46, 0.55, black, "Sable", 8)
    # Broad pricked ears with a folded inner flange.
    for inner in (False, True):
        dx = 4.9 if inner else 0
        skin(
            [
                (-3 + dx, side * 12, 12, 8 - dx, 8 - dx * 0.45),
                (-4 + dx, side * 14, 21, 7 - dx, 7 - dx * 0.45),
                (-7 + dx, side * 17, 31, 4 - dx * 0.65, 4 - dx * 0.55),
                (-10 + dx, side * 19, 39 - dx, 0.45, 0.46),
            ],
            "9e6652" if inner else charcoal,
            vertical=True,
        )
    for i in range(5):
        lock(
            8 - i,
            side * (14 + i),
            9 - i * 3,
            17,
            side * 3,
            3 - i * 2,
            4.5,
            ash if i > 1 else oak,
        )
    # Dark sockets and amber irises peek between the upturned cheek and brow.
    skin(
        [
            (7, side * 15, 8, 2, 3),
            (13, side * 14, 8, 5, 6),
            (18, side * 11, 7, 5, 5),
            (23, side * 8, 6, 2, 2),
        ],
        black,
        "Sable",
    )
    skin(
        [
            (12, side * 17, 9, 1, 1),
            (15, side * 16, 8, 3, 2.9),
            (19, side * 13, 7, 3, 2.2),
            (22, side * 10, 6, 1, 0.6),
        ],
        "ff820e",
        "Amber",
    )
    oval(18.8, side * 15.7, 7.8, 1.38, 1.3, 2.17, black, "Sable")
    oval(19.3, side * 15.7, 8.7, 0.44, 0.44, 0.44, "ffebbd", "Amber")
    skin(
        [
            (-4, side * 14, 11, 2, 2),
            (5, side * 16, 14, 4, 3.8),
            (11, side * 15, 14, 4, 3),
            (17, side * 11, 12, 4, 2.5),
            (23, side * 7, 7, 2.4, 2),
        ],
        bone_tip,
        "Ivory",
    )
    skin(
        [
            (-6, side * 16, 2, 2.1, 3),
            (2, side * 17, 0, 2.8, 5),
            (10, side * 16, 0, 3, 4),
            (17, side * 12, 1, 3, 2.2),
            (24, side * 8, 3, 1.8, 1.3),
        ],
        "d6b388",
        "Ivory",
    )
    for x in (1, 8):
        oval(x, side * 19.1, 1, 1.65, 1.45, 1.6, gold, "Brass")
    # Hooked upper teeth.
    for x in (24, 28, 32, 37):
        tip = -16 if x == 37 else -11
        skin(
            [
                (x - 2, side * 7, tip, 0.19, 0.19),
                (x, side * 7.6, -9, 1.4, 1.2),
                (x, side * 7, -6, 1.85, 1.38),
            ],
            bone_tip,
            "Ivory",
            True,
            10,
        )

# Split the face with a raised central ridge and tapering inlaid chevrons.
skin(
    [
        (-4, 0, 16, 8, 3),
        (4, 0, 16, 13, 5.6),
        (10, 0, 15, 12, 5),
        (17, 0, 11, 9, 5),
        (22, 0, 7, 7, 4),
        (31, 0, 4, 7.4, 3),
        (36, 0, 3, 6.6, 2),
    ],
    bone_tip,
    "Ivory",
)
skin(
    [
        (-2, 0, 20, 0.8, 0.7),
        (4, 0, 21, 2, 1.4),
        (11, 0, 19, 1.7, 1.5),
        (18, 0, 15, 1, 1.1),
        (24, 0, 10, 0.8, 0.75),
        (33, 0, 6.4, 0.25, 0.3),
    ],
    gold,
    "Brass",
)
for side in (-1, 1):
    for i in (0, 5):
        skin(
            [
                (4 + i, side * 10, 19.6 - 0.25 * i, 1, 0.7),
                (8 + i, side * 6, 20 - 0.44 * i, 1.4, 1),
                (13 + i, side * 1, 18.3 - 0.7 * i, 1, 1),
            ],
            "7e4827",
            "Brass",
            n=10,
        )
export("Mask")

skin(
    [
        (-4, 0, -1, 8, 6),
        (7, 0, -3, 10, 6),
        (15, 0, -5, 8, 4),
        (28, 0, -5, 7, 3.5),
        (33, 0, -4, 5, 2),
    ],
    charcoal,
)
oval(17, 0, -1.5, 15, 6, 1.6, "963f3a", "Sable")
for side in (-1, 1):
    skin(
        [
            (28, side * 5, -5, 1.65, 1.4),
            (28, side * 5, -2, 1.5, 1),
            (27, side * 5, 3, 0.21, 0.21),
        ],
        bone_tip,
        "Ivory",
        True,
    )
export("Jaw")

# Keep the load-bearing masses round at each pivot. PlaceLink fits -Z down the limb.
for rear in (False, True):
    length = 24 if rear else 22
    skin(
        [
            (0, 0, -length - 4, 2, 2),
            (0, 0, -length, 6.8, 5.8),
            (1, 0, -length + 6, 9, 7),
            (1, 0, -5, 12 if rear else 10, 9),
            (0, 0, 4, 13 if rear else 10, 10),
            (-1, 0, 10, 10, 8),
            (0, 0, 16, 6, 5),
            (0, 0, 18, 2, 2),
        ],
        oak,
        vertical=True,
    )
    for side in (-1, 1):
        for i in range(3):
            lock(0, side * 6, 8 - 4 * i, 12, side * 2, -9, 4, "966541")
    export("Haunch" if rear else "Foreleg")
    heel = -8 if rear else -0.8
    length = 30 if rear else 28
    skin(
        [
            (0, 0, 5, 2, 2),
            (0, 0, 0, 6.9, 5.8),
            (heel * 0.45, 0, -7, 6, 5),
            (heel, 0, -15, 4.6, 4.2),
            (heel, 0, -18, 4.2, 3.8),
            (heel * 0.3, 0, -length + 4, 3.3, 3.5),
            (0, 0, -length, 4, 4),
            (0, 0, -length - 2, 2.7, 3.4),
        ],
        lambda x, y, z: ash if z < -17 else oak,
        vertical=True,
    )
    export("Hock" if rear else "Shank")

skin(
    [
        (0, 0, 0.2, 4, 4),
        (1, 0, 1.2, 6, 6),
        (1, 0, 4.3, 6.8, 6.3),
        (0, 0, 7, 5.5, 5.3),
        (0, 0, 9, 3.4, 3.5),
    ],
    ash,
    vertical=True,
)
for j in (-3, -1, 1, 3):
    x = 7 - abs(j) * 0.8
    y = j * 1.78
    oval(x, y, 3, 4.7, 2.24, 3.14, "ffe2bd")
    skin(
        [
            (x + 2.6, y, 3, 1.39, 1.7),
            (x + 5.2, y, 2.1, 1, 1.15),
            (x + 6.7, y, 0.45, 0.21, 0.2),
        ],
        bone_tip,
        "Ivory",
        n=10,
    )
export("Paw")
(cuts.out / "materials.json").write_text(
    json.dumps(dict(folder="Hound", meshes=meshes, slots=part.recipes))
)

# Two accelerating strokes across grit with a pitched iron rasp on the second.
rng = Random(193)
rate = 44100
samples = array("h")
grain = phase = 0.0
for frame in range(round(rate * 0.74)):
    t = frame / rate
    grain = 0.55 * grain + 0.45 * rng.uniform(-1, 1)
    envelope = sum(
        sin(min(1, max(0, (t - at) / length)) * tau / 2) ** 2
        for at, length in ((0, 0.22), (0.24, 0.43))
    )
    phase += tau * (280 + 950 * t + 65 * grain) / rate
    rasp = (
        grain * (0.6 + 0.4 * sin(phase * 0.11))
        + 0.28 * sin(phase)
        + 0.12 * sin(phase * 2.73)
    )
    click = exp(-80 * abs(t - 0.66)) * sin(tau * 154 * t)
    samples.append(round(27700 * (rasp * envelope + 0.28 * click)))
with wave.open(str(cuts.out / "ClawScrape.wav"), "wb") as out:
    out.setparams((1, 2, rate, 0, "NONE", ""))
    out.writeframes(samples.tobytes())
