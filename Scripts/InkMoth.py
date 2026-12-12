"""A Registry moth. Centimetres, +X along the body, +Y out from each wing hinge."""

from math import cos, sin, tau
from pathlib import Path
import sys

from mathutils import Vector
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
from Humans.textures import save_rgb, wrapped_noise  # noqa: E402
from Plate.metalwork import Foundry  # noqa: E402
import VaultCuts as cuts  # noqa: E402

shop = Foundry(Path(sys.argv[-1]))
shop.material("Scales", "ScaleRoughness", 0.08, "WingDye", "ScaleNormal")
shop.material("Down", 0.87, texture="Fluff")
shop.material("Chitin", 0.36, 0.15)
shop.material("Honey", 0.22)
shop.material("Ink", 0.75, texture="Fluff")
shop.scales["Ink"] = 52
for slot, fill in (
    ("Scales", 0.058),
    ("Down", 0.041),
    ("Chitin", 0.026),
    ("Honey", 0.165),
    ("Ink", 0.022),
):
    shop.slots[slot]["fill"] = fill

# Lateral veins in plan, from the hooked leading tip to the torn trailing edge.
fore = [
    (45, 71),
    (39, 76),
    (32, 71),
    (25, 68),
    (17, 62),
    (10, 55),
    (4, 48),
    (-1, 40),
    (-4, 31),
]
hind = [
    (5, 39),
    (-3, 48),
    (-11, 52),
    (-19, 54),
    (-26, 53),
    (-33, 54),
    (-48, 62),
    (-40, 41),
    (-39, 32),
    (-34, 23),
    (-26, 15),
]


def membrane(edge, t, u):
    # t runs across cells and u from socket to margin. The pleats carry the
    # pigment continuously onto the underside, even with the wings closed.
    front = edge is fore
    cell = t * (len(edge) - 1)
    x, y = (
        np.interp(cell, np.arange(len(edge)), axis) for axis in zip(*edge, strict=True)
    )
    root = (15 - 14 * t) if front else (1 - 10 * t)
    scallop = np.sin(cell * tau / 2) ** 2
    reach = u * (1 - 0.034 * scallop * u**2)
    x = root + (x - root) * reach + (3 if front else -3) * np.sin(u * tau / 2)
    y *= reach
    z = (
        (2 if front else -2.5)
        + 4 * np.sin(u * tau / 2)
        - (1.2 + 4 * t) * u * u
        - scallop * u * 0.68
    )
    return x, y, z


def wings():
    # One atlas with padding on both long edges for filtered samples.
    v, s = np.indices((1024, 1024)) / 1024
    t = np.clip((s - 0.02) / 0.96, 0, 1)
    u = np.clip((v % 0.5 - 0.01) / 0.48, 0, 1)
    noise = wrapped_noise(s, v, 82)
    powder = noise(512) + noise(889) * 0.65
    fleck = noise(182, 388)
    wash = noise(17, 29) + noise(39, 66) * 0.64
    cell = t * np.where(v < 0.5, len(fore) - 1, len(hind) - 1)
    fold = np.sin(cell * tau / 2) ** 2
    grain = 0.003 * powder + 0.004 * fleck + 0.006 * wash
    vein = abs(np.sin((cell + grain) * tau / 2))
    wave = u + grain + 0.042 * fold + 0.048 * np.cos(8 * t + u * 2)
    dye = np.zeros((*v.shape, 3))

    def paint(mask, hex_color):
        pigment = np.asarray(list(bytes.fromhex(hex_color))) / 255.0
        dye[:] += (pigment - dye) * np.clip(mask, 0, 1)[:, :, None]

    paint(1.0 + u, "162634")
    paint(np.clip(1.38 - 1.46 * u, 0, 1) + 0.11 * wash, "4aa39d")
    paint((wave - 0.24) * 10, "bf7951")
    paint((wave - 0.33) * 16, "ecd39b")
    paint((wave - 0.69) * 19, "876046")
    paint((wave - 0.76) * 45, "202e37")
    paint((0.15 - abs(wave - 0.5)) * 4 + fleck * 0.15, "fff8de")
    paint((0.016 - abs(wave - 0.39)) * 120, "563634")
    paint((0.01 - abs(wave - 0.735)) * 120, "ffe1a1")
    paint((0.08 - abs(u + grain - 0.85) - 0.14 * (1 - fold)) * 90, "68ada7")
    paint((0.037 - abs(u + grain - 0.91) - 0.044 * (1 - fold)) * 90, "fce4aa")
    paint((0.024 - abs(u + grain - 0.987)) * 55, "ca9160")
    # Branch strokes taper outwards. The eyespots interrupt the vein pattern.
    branch = abs(np.sin((cell + 0.81 * np.maximum(0, 0.72 - u) + grain) * tau / 2))
    paint((0.115 - branch) * 9, "724e39")
    paint((0.34 - vein) * 11, "efd69f")
    paint((0.25 - vein) * 16, "1e222a")
    paint((0.081 - vein) * 14, "664633")
    paint((0.026 - np.minimum(t, 1 - t)) * 85, "172c30")
    for i, (edge, cx, cy, size) in enumerate(
        ((fore, 22, 47, 10.7), (hind, -19, 35, 8.7))
    ):
        x, y, _ = membrane(edge, t, u)
        r = np.hypot((x - cx) * 1.08, (y - cy) * 0.87) / size
        r += grain * 1.45
        for radius, tint in (
            (1.16, "152831"),
            (1.02, "84b2a4"),
            (0.93, "1b2a30"),
            (0.77, "bc652e"),
            (0.655, "ffcb62"),
            (0.50, "482532"),
            (0.385, "111627"),
        ):
            paint(np.where((v >= 0.5) == i, (radius - r) * 68, 0), tint)
        glint = np.hypot((x - cx - 2.4), (y - cy + 2.8))
        paint(np.where((v >= 0.5) == i, (1.6 - glint) * 3, 0), "fff4cb")
    dust = 0.96 + 0.08 * wash + 0.1 * fleck + 0.12 * powder
    save_rgb(shop, "WingDye", (dye * dust[:, :, None]).transpose(2, 0, 1))
    # Keep the granular colour at full resolution, use half-size detail maps.
    rough = (0.56 + 0.09 * powder + 0.06 * wash + 0.11 * vein)[::2, ::2]
    save_rgb(shop, "ScaleRoughness", (rough,) * 3)
    relief = 0.13 * powder + 0.25 * fleck + 1.65 * np.exp(-vein * 6.0)
    dy, dx = np.gradient(relief[::2, ::2])
    h = 0.5 / np.sqrt(1 + dx * dx + dy * dy)
    save_rgb(shop, "ScaleNormal", (0.5 - dx * h, 0.5 + dy * h, 0.5 + h))

    for k, edge in enumerate((fore, hind)):
        steps = 6 * (len(edge) - 1)
        # Closed cross sections run out across the dorsal face and back underneath.
        across = np.linspace(0, 1, steps + 1)
        across = np.r_[across, across[::-1]]
        thick = np.repeat([0.48, -0.48], steps + 1)
        rows = []
        uv: list[tuple[float, float]] = []
        for radial in np.linspace(0, 1, 29):
            x, y, z = membrane(edge, across, radial)
            rows.append(list(zip(x, y, z + thick * (1 - 0.58 * radial), strict=True)))
            uv.extend((0.02 + 0.96 * a, 0.01 + 0.5 * k + 0.48 * radial) for a in across)
        shop.solid(rows, "Scales", "ffffff")
        mesh = cuts.parts[-1].data
        for loop in mesh.loops:
            mesh.uv_layers.active.data[loop.index].uv = uv[loop.vertex_index]
    shop.export("Wing")


wings()


def spine(path, tint, material="Chitin", sides=8):
    """Sweep a tapering round section along a bent leg, comb tooth or lock of down."""
    points = [Vector(p[:3]) for p in path]
    rows = []
    up = Vector((0, 0, 1))
    for i, (_, _, _, radius) in enumerate(path):
        axis = (points[min(i + 1, len(path) - 1)] - points[max(0, i - 1)]).normalized()
        width = axis.cross(up).normalized()
        up = width.cross(axis)
        rows.append(
            [
                points[i]
                + radius * (width * cos(j * tau / sides) + up * sin(j * tau / sides))
                for j in range(sides)
            ]
        )
    shop.solid(rows, material, tint)


def body():
    dome, rng = shop.dome, shop.rng
    v, u = np.indices((256, 256)) / 256
    noise = wrapped_noise(u, v, 992)
    fluff = 0.91 + 0.09 * noise(12, 36) + 0.16 * noise(52, 210) + 0.11 * noise(228)
    save_rgb(shop, "Fluff", (fluff,) * 3)
    ink, tea, straw, pearl = "1c2634", "9d5336", "ebb96a", "ffebbe"
    dome((5, 0, 0), (17, 11.4, 11.8), "Down", tea, 24)
    dome((20, 0, 1.4), (10, 10.5, 9.7), "Down", straw, 24)
    # The ventral half stays dark. Pale tips on overlapping tergites break up
    # the abdomen and pick up the cool overhead light as the moth turns.
    for i, r in enumerate((8.8, 9.2, 8.6, 7.8, 6.6, 5.2, 3.4)):
        x, z = -6 - 5 * i, -1 - i * 1.05
        dome((x, 0, z), (6, r, r), "Chitin", ink, 16)
        dome(
            (x - 0.6, 0, z + 1),
            (4, r * 0.98, r * 0.96),
            "Down",
            tea if i % 2 else "49616a",
            16,
        )
        dome((x - 2, 0, z + 1.6), (1.9, r * 0.89, r * 0.89), "Down", straw, 16)
        for side in (-1, 1):
            spine(
                [
                    (x, 0, z + r, 1.4),
                    (x - 2, side * r * 0.35, z + r + 0.6, 1.25),
                    (x - 6, side * r * 0.64, z + r - 0.4, 0.12),
                ],
                pearl,
                "Down",
            )
    for x, r, color in ((0, 11, ink), (6, 12, tea), (12, 11, straw), (16, 10, pearl)):
        for j in range(19):
            a = (j - 9) * 0.22
            y, z = r * sin(a), r * cos(a)
            lift = rng.uniform(1.14, 1.42)
            length = rng.uniform(6, 13)
            spine(
                [
                    (x + 2, y * 0.66, z * 0.66, 2.8),
                    (x, y, z, 2.3),
                    (x - 4, y * 1.14, z * 1.14, 1.7),
                    (x - length, y * lift, z * lift, 0.14),
                ],
                color,
                "Down",
            )
    for side in (-1, 1):
        dome((23, side * 7.9, 3.1), (6.5, 4, 6), "Chitin", ink, 20)
        dome((24, side * 8.5, 3.3), (5.6, 3.8, 5.3), "Honey", "ff8125", 20)
        dome((26, side * 9.4, 3.3), (4.5, 3.4, 4.6), "Chitin", "251929", 20)
        dome((28.5, side * 11.1, 5.7), (1.1, 1.1, 1.1), "Honey", pearl)
        spine(
            [(24, side * 4, -3, 2), (32, side * 5, -5, 1.6), (35, side * 4, -1, 0.4)],
            pearl,
            "Down",
        )

        # Each comb follows the arched stem. Shorter tines curl toward the tip.
        def stem(t):
            return Vector(
                (
                    22 + 28 * t,
                    side * (4 + 24 * t * t),
                    6 + 14 * t + 5 * sin(t * tau * 0.58),
                )
            )

        spine([(*stem(j / 18), 1.3 - j * 0.06) for j in range(19)], straw)
        for j in range(3, 18):
            t = j / 18
            p = stem(t)
            span = 6 * sin(t * tau / 2)
            for d in (-1, 1):
                end = p + Vector((1.6 - d * span * t, side * d * span * 0.78, 2.3))
                spine(
                    [(*p, 0.62), (*((p + end) * 0.5), 0.56), (*end, 0.11)],
                    straw if d > 0 else tea,
                    sides=6,
                )
        # The pivot is 26 cm above the stones at impact.
        for x, reach, y in ((13, 32, 20), (6, 8, 29), (-2, -22, 26)):
            knee = (x * 0.5 + reach * 0.5, side * y * 0.71, -6)
            ankle = (reach, side * y, -23)
            spine([(x, side * 5, -4, 2.5), (*knee, 1.9), (*ankle, 0.8)], ink)
            dome(knee, (2, 2, 2), "Chitin", straw)
            spine([(*knee, 1.15), (reach + 1, side * (y + 1), -20, 0.42)], tea)
            spine(
                [
                    (*ankle, 0.94),
                    (reach, side * (y + 2), -25.2, 0.82),
                    (reach + 5, side * (y + 5), -25.6, 0.35),
                ],
                straw,
            )
    shop.export("Body")


def shadow():
    # Each layer has a separate depth at the small overlap of fore and hind wings.
    for side in (-1, 1):
        for edge, height in ((fore, 0), (hind, 0.12)):
            t = np.linspace(0, 1, 6 * (len(edge) - 1) + 1)
            x, y, _ = membrane(edge, t, 1)
            contour = [(13, 0), *zip(x, (y + 5) * side, strict=True), (-10, 0)]
            for scale, offset, tint in ((1, 0, "ffbc68"), (0.935, 0.3, "081119")):
                shop.solid(
                    [
                        [
                            (x * scale, y * scale, z + height + offset)
                            for x, y in contour
                        ]
                        for z in (0, 0.08)
                    ],
                    "Ink",
                    tint,
                )
        spine(
            [
                (19, side * 2, 0.9, 1.1),
                (40, side * 12, 0.9, 0.9),
                (46, side * 22, 0.9, 0.3),
            ],
            "fac680",
            "Ink",
        )
    shop.dome((-5, 0, 0.7), (36, 7, 0.28), "Ink", "081119", 20)
    shop.export("Shadow")


body()
shadow()
shop.save()
