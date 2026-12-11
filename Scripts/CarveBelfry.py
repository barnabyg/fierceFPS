"""Cast the bell, striker automaton, floor wave and carved fare-counter fittings."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
import sys
import wave

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultCuts import box, export, lozenge, materials, prism, solid  # noqa: E402

for name in ("Amber", "Paper", "CastBronze", "Wave"):
    materials[name] = bpy.data.materials.new(name)


def turning(x, y, profile, finish, sides=40, stretch=1):
    rows = [
        [
            (x + r * cos(a * tau / sides), y + stretch * r * sin(a * tau / sides), z)
            for a in range(sides)
        ]
        for z, r in profile
    ]
    faces = [
        list(range(sides)),
        list(range((len(rows) - 1) * sides, len(rows) * sides)),
    ]
    for j in range(len(rows) - 1):
        for i in range(sides):
            a = j * sides + i
            b = j * sides + (i + 1) % sides
            faces.append([a, b, b + sides, a + sides])
    solid([p for row in rows for p in row], faces, finish, 0, 100)


# Bell metal is thick at the lip and hollows out around the hanging clapper.
turning(
    0,
    0,
    [
        (-52, 57),
        (-53, 67),
        (-47, 70),
        (-39, 63),
        (-20, 52),
        (23, 41),
        (45, 34),
        (53, 20),
        (54, 6),
        (46, 6),
        (34, 31),
        (0, 39),
        (-38, 54),
    ],
    "CastBronze",
)
for z, r in ((-43, 65), (-35, 61), (30, 39)):
    turning(0, 0, [(z - 2, r), (z, r + 1.5), (z + 2, r)], "Bronze")
turning(0, 0, [(-73, 5), (-65, 10), (-58, 7), (-55, 3), (48, 3)], "Iron")
turning(0, 0, [(50, 10), (68, 6)], "Iron")
for i in range(12):
    a = i * tau / 12
    turning(49 * cos(a), 49 * sin(a), [(-19, 2), (-14, 3), (-7, 1)], "Bronze", 8)
export("BurialBell")

# The Warden stands on split feet; its bell-shaped cuirass has riveted ribs and a narrow lit visor.
for y in (-27, 27):
    box(-6, y, 10, 57, 31, 20, "Iron", 4)
    turning(4, y, [(17, 14), (32, 11), (47, 15), (68, 12), (90, 18)], "CastBronze", 12)
turning(
    0,
    0,
    [
        (54, 36),
        (59, 45),
        (67, 42),
        (91, 32),
        (118, 33),
        (145, 44),
        (162, 48),
        (174, 31),
    ],
    "CastBronze",
    24,
    1.22,
)
for z, r in ((63, 45), (91, 33), (144, 45), (161, 48)):
    turning(0, 0, [(z - 2, r), (z, r + 1), (z + 2, r)], "Bronze", 24, 1.22)
for y in (-24, 0, 24):
    for z in (76, 100, 116, 132):
        lozenge(-30 if y else -35, y, z, 3, 4, 6, "Bronze")
turning(
    0, 0, [(169, 18), (178, 24), (193, 30), (213, 27), (228, 12), (241, 3)], "Iron", 16
)
prism(
    -26,
    6,
    [(-22, 198), (-3, 194), (22, 198), (20, 203), (0, 200), (-20, 204)],
    "Amber",
    0.4,
)
for y in (-45, 45):
    turning(0, y, [(137, 15), (145, 24), (158, 24), (168, 12)], "CastBronze", 16)
box(-4, 56, 121, 22, 21, 46, "Iron", 5)
export("BellWarden")
# Arm and the square-headed bell hammer rotate together at the shoulder.
box(0, 0, -20, 24, 21, 44, "Iron", 4)
box(-16, 0, -40, 46, 22, 19, "CastBronze", 4)
box(-43, 0, -67, 8, 9, 91, "Oak")
box(-44, 0, -109, 47, 28, 23, "Iron", 3)
for x in (-62, -26):
    box(x, 0, -109, 5, 30, 25, "Bronze", 1)
export("TollHammer")

# A low hollow ring of light moves across the flags. The mesh radius is 100 cm.
for i in range(80):
    a, b = i * tau / 80, (i + 1) * tau / 80
    verts = [
        (r * cos(t), r * sin(t), z)
        for z in (0, 1.5)
        for t, r in ((a, 94), (b, 94), (b, 100), (a, 100))
    ]
    solid(
        verts,
        [
            (0, 1, 2, 3),
            (4, 5, 6, 7),
            (0, 1, 5, 4),
            (1, 2, 6, 5),
            (2, 3, 7, 6),
            (3, 0, 4, 7),
        ],
        "Wave",
        0,
    )
export("TollWave")

# Casting pattern of rope mouldings and a passenger tablet at each pier's capital.
for z, r in ((39, 54), (63, 49), (255, 48), (482, 50), (506, 55), (530, 62)):
    box(0, 0, z, 2 * r, 2 * r, 7, "Bronze" if z in (63, 255, 506) else "Granite", 1)
for y in (-32, 0, 32):
    prism(
        -48,
        7,
        [(y - 6, 432), (y - 6, 474), (y, 482), (y + 6, 474), (y + 6, 432)],
        "Bronze",
        1,
    )
export("PierCollar")

# Clerk's pigeonholes, rolled receipts, and the key rail on the back wall.
box(0, 0, 0, 16, 142, 111, "Oak", 2)
for z in (-54, -20, 14, 53):
    box(-10, 0, z, 23, 149, 5, "Oak", 1)
for y in (-71, -24, 24, 71):
    box(-10, y, 0, 23, 4, 108, "Oak", 1)
for y, z in ((-46, -14), (0, -14), (47, 20), (-47, 20), (4, -47)):
    for i in range(3):
        box(-17, y + i, z + 3 * i, 17, 30, 2, "Paper", 0.4)
export("ClerkShelves")


# A struck bronze partial series and a shorter dry hammer warning, at game-safe levels.
def sound(name, duration, pitch, taps):
    rate = 44100
    samples = array("h")
    for i in range(int(duration * rate)):
        t = i / rate
        attack = min(1, t * 130)
        tail = min(1, (duration - t) * 12)
        value = sum(g * sin(tau * pitch * f * t) * exp(-t / d) for f, g, d in taps)
        samples.append(int(24500 * attack * tail * value))
    with wave.open(str(Path.cwd() / "Saved" / (name + ".wav")), "wb") as f:
        f.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        f.writeframes(samples.tobytes())


sound(
    "BurialPeal",
    3.5,
    147,
    [
        (0.5, 0.25, 1.6),
        (1, 0.31, 1.25),
        (1.2, 0.13, 0.85),
        (2.41, 0.13, 0.55),
        (3.03, 0.08, 0.35),
    ],
)
sound(
    "HammerCall",
    1.3,
    199,
    [(1, 0.30, 0.55), (1.48, 0.21, 0.35), (2.77, 0.23, 0.22), (5.13, 0.10, 0.1)],
)
