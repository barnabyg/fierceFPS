"""Original Oathbound plate, flanged mace, banded shield, grille and iron sounds."""

from array import array
from math import cos, exp, sin, tau, tanh
from pathlib import Path
from random import Random
import sys
import wave

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender loads the shared mesh cutters from the project script directory.
from VaultCuts import box, export, lozenge, prism, ring, solid  # noqa: E402


def plate(rows, mat, count=16):
    """Hammered elliptical shells. Each row is centre x/y/z and x/y radii."""
    points = [
        (x + rx * cos(tau * i / count), y + ry * sin(tau * i / count), z)
        for x, y, z, rx, ry in rows
        for i in range(count)
    ]
    faces = [list(range(count)), list(range(len(points) - count, len(points)))]
    for row in range(0, len(points) - count, count):
        for i in range(count):
            a, b = row + i, row + (i + 1) % count
            faces.append([a, b, b + count, a + count])
    solid(points, faces, mat, 0.35, 55)


# Forward is +X. Separate feet and overlapping greaves give the armour weight.
for side in (-1, 1):
    y = side * 15
    plate([(6, y, -96, 15, 10), (5, y, -87, 15, 11), (0, y, -80, 9, 8)], "Iron")
    plate([(0, y, -83, 8, 8), (0, y, -62, 12, 11), (1, y, -48, 9, 9)], "Iron")
    plate([(1, y, -56, 9, 10), (5, y, -47, 13, 13), (1, y, -41, 10, 10)], "Bronze")
    plate([(-2, y, -46, 10, 10), (-2, y, -18, 13, 13)], "Hide")
for z, w in ((-29, 28), (-19, 28), (-9, 26)):
    plate([(0, 0, z, 20, w + 3), (0, 0, z + 10, 17, w)], "Iron")
plate([(0, 0, -3, 17, 23), (1, 0, 24, 25, 33), (0, 0, 39, 17, 27)], "Iron")
plate([(0, 0, -3, 18, 25), (0, 0, 3, 19, 26)], "Bronze")
for side in (-1, 1):
    prism(
        20,
        2.5,
        [(side * 3, 5), (side * 5, 18), (side * 24, 29), (side * 20, 20)],
        "Bronze",
        0.3,
    )
    for i in range(3):
        z = 24 + i * 5
        plate(
            [(0, side * 32, z, 18 - i, 16 - i), (0, side * 30, z + 9, 16 - i, 13 - i)],
            "Bronze" if i == 0 else "Iron",
        )
plate([(0, 0, 38, 12, 14), (0, 0, 47, 14, 16)], "Bronze")
export("Harness")

plate(
    [
        (1, 0, 41, 11, 12),
        (1, 0, 54, 19, 17),
        (0, 0, 66, 18, 17),
        (-1, 0, 78, 10, 11),
        (-2, 0, 82, 3, 4),
    ],
    "Iron",
)
prism(15, 7, [(-15, 62), (15, 62), (12, 48), (0, 40), (-12, 48)], "Bronze", 0.6)
prism(19, 1.8, [(-14, 61), (14, 61), (11, 56), (-11, 56)], "Iron", 0.2)
for y in (-10, -5, 0, 5, 10):
    box(20, y, 58, 2, 1.2, 6, "Bronze", 0.1)
lozenge(17, 0, 70, 3, 9, 3, "Bronze")
export("Sallet")

plate([(0, 0, -28, 7, 8), (0, 0, -7, 11, 11), (0, 0, 3, 9, 10)], "Iron")
plate([(1, 0, -35, 8, 9), (3, 0, -25, 10, 10)], "Bronze")
plate([(8, 0, -50, 7, 8), (1, 0, -33, 9, 10)], "Iron")
plate([(10, 0, -54, 6, 7), (9, 0, -48, 7, 8)], "Hide")
export("Vambrace")

for i in range(7):
    y = (i - 3) * 9
    h = 36 - abs(i - 3) * 3
    prism(
        0,
        5.5,
        [
            (y - 4.4, h),
            (y + 4.4, h + 1),
            (y + 4.4, -46 + abs(i - 3) * 7),
            (y - 4.4, -45 + abs(i - 3) * 7),
        ],
        "Oak",
        0.4,
    )
for z in (-10, 19):
    box(3.5, 0, z, 2, 63, 4, "Iron", 0.4)
    for y in (-28, -19, 19, 28):
        lozenge(5, y, z, 1.2, 1.2, 2, "Bronze")
ring(5, 3, 12, 3, 4, 24, "Bronze", True, 0.2)
lozenge(8, 0, 3, 12, 18, 9, "Iron")
for s in (-1, 1):
    prism(4, 2, [(0, -22), (s * 24, -5), (s * 24, 1), (0, -16)], "Bronze", 0.35)
export("WatchShield")

plate([(0, 0, -13, 3, 3), (0, 0, 44, 3, 3)], "Hide", 10)
plate([(0, 0, 42, 4, 4), (0, 0, 68, 5, 5)], "Bronze", 12)
for i in range(6):
    a = tau * i / 6
    points = [
        (r * cos(a) - w * sin(a), r * sin(a) + w * cos(a), z)
        for w in (-1.7, 1.7)
        for r, z in [(3, 40), (12, 48), (15, 66), (4, 72)]
    ]
    solid(
        points,
        [[0, 1, 2, 3], [4, 5, 6, 7]]
        + [[j, (j + 1) % 4, (j + 1) % 4 + 4, j + 4] for j in range(4)],
        "Iron",
        0.6,
        48,
    )
export("FlangedMace")

for x in range(-135, 136, 18):
    box(x, 0, 117, 5, 6, 234, "Iron", 0.5)
for z in (12, 88, 175, 230):
    box(0, 0, z, 284, 8, 8, "Bronze", 0.6)
export("RackGrille")

# A working forge with an ash door, corbelled smoke hood, riveted lip and tools.
for course in range(3):
    for block in range(5):
        x = -78 + 39 * block
        box(x, 0, 14 + 27 * course, 38, 112, 26, "Ashlar", 1.3)
box(0, -58, 40, 48, 6, 45, "Iron", 0.8)
for x in range(-18, 19, 9):
    box(x, -62, 40, 3, 4, 32, "Bronze", 0.25)
box(0, 0, 84, 208, 126, 9, "Iron", 1.0)
for x in range(-88, 89, 22):
    box(x, -64, 84, 4, 4, 4, "Bronze", 0.5)
for side in (-1, 1):
    for z in (99, 123, 147, 171):
        box(side * 85, 38, z, 27, 58, 23, "Granite", 1.6)
for tier in range(4):
    box(
        0,
        26 + tier * 3,
        196 + tier * 16,
        210 - 28 * tier,
        113 - 13 * tier,
        17,
        "Ashlar",
        1.5,
    )
box(0, 40, 329, 71, 64, 166, "Granite", 1.5)
for z in (275, 368):
    box(0, 40, z, 76, 69, 8, "Iron", 0.7)
# Charred split billets lean against the flank. Two loose iron blanks cool on the lip.
for i in range(4):
    box(-110, -6 + i * 14, 11, 36, 13, 19, "Oak", 1.2)
for x in (44, 61):
    box(x, -34, 90, 8, 34, 3.5, "Iron", 0.6)
export("Forge")

# Two unequal chain knocks and a longer drawn-metal warning, synthesised locally.
rng = Random(240)
for name, strikes, duration in [
    ("IronWatch", (0, 0.19), 1.05),
    ("IronDraw", (0, 0.31, 0.49), 0.93),
]:
    samples = array("h")
    for i in range(round(duration * 44100)):
        t = i / 44100
        value = 0.0
        for start in strikes:
            a = t - start
            if a >= 0:
                value += exp(-a * 12) * (
                    0.3 * sin(289 * tau * a)
                    + 0.24 * sin(743 * tau * a)
                    + 0.19 * sin(1183 * tau * a)
                )
                value += 0.35 * exp(-a * 49) * rng.uniform(-1, 1)
        if name == "IronDraw":
            value += (
                0.2
                * sin(tau * t * (130 + 100 * t))
                * sin(tau * t * 1013)
                * sin(tau * t / duration / 2) ** 2
            )
        samples.append(round(27500 * tanh(value)))
    with wave.open(str(Path.cwd() / "Saved" / (name + ".wav")), "wb") as out:
        out.setparams((1, 2, 44100, 0, "NONE", ""))
        out.writeframes(samples.tobytes())
