"""Lift cage for the Oathbound rack. Local +X faces the aisle. Units are cm."""

from array import array
from math import asin, cos, exp, sin, tau
from pathlib import Path
from random import Random
import sys
import wave

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the local mesh cutters on the module path until packaged.
import VaultCuts as cut  # noqa: E402
from VaultCuts import box, export, lozenge, prism, solid  # noqa: E402

cut.out = Path(sys.argv[-1])


def link(y, z, turn, finish):
    # Interlock successive oval links through their eyes, alternating the weld seam.
    vertices = []
    faces = []
    for i in range(16):
        a = i * tau / 16
        for j in range(8):
            b = j * tau / 8
            r = 1.38
            depth = r * sin(b)
            half = (4.9 + r * cos(b)) * cos(a)
            vertices.append(
                (
                    14 + half * sin(turn) + depth * cos(turn),
                    y + half * cos(turn) - depth * sin(turn),
                    z + (7.85 + r * cos(b)) * sin(a),
                )
            )
            edge = [8 * i + j, 8 * i + (j + 1) % 8]
            faces.append(edge + [(v + 8) % 128 for v in reversed(edge)])
    solid(vertices, faces, finish, 0, 55)


def wheel(x, y, z, radius):
    # Echo the watch shield's sun wheel on the central lock plate and winding gear.
    for i in range(12):
        a = i * tau / 12
        for depth, r, material in [
            (x, 1, "Iron"),
            (x + 1, 0.82, "Bronze"),
            (x + 2, 0.63, "Iron"),
        ]:
            prism(
                depth,
                2,
                [(y, z)]
                + [
                    (y + radius * r * cos(t), z + radius * r * sin(t))
                    for t in (a, a + tau / 12)
                ],
                material,
                0.12,
            )
        prism(
            x + 3,
            1.4,
            [
                (y + radius * r * cos(a + t), z + radius * r * sin(a + t))
                for r, t in [
                    (0.15, 0),
                    (0.46, -0.14),
                    (1 if i % 3 == 0 else 0.72, 0),
                    (0.46, 0.14),
                ]
            ],
            "Bronze",
            0.15,
        )
    lozenge(x + 4, y, z, radius * 0.25, radius * 0.25, 3, "Bronze")


# Square-section uprights taper into faceted shoes below the first cross rail.
for y in range(-132, 133, 22):
    box(0, y, 124, 8, 6.8, 206, "Iron", 0.75, 100)
    prism(0, 7, [(y - 6, 18), (y, 0), (y + 6, 18), (y, 32)], "Iron", 0.5)
    for face in (-1, 1):
        lozenge(face * 3.5, y, 18, 2.8, 10, 1.5, "Bronze")
    for h in (24, 202):
        box(0, y, h, 9, 9, 4, "Bronze", 0.5)

for z in (36, 76, 116, 156, 192, 221):
    box(0, 0, z, 11, 280, 11 if z in (36, 221) else 7, "Iron", 0.75, 85)
    for y in range(-132, 133, 22):
        box(0, y, z, 13, 10, 11, "Iron", 0.95, 85)
        for side in (-1, 1):
            lozenge(side * 6.8, y, z, 2.6, 3.2, 2.1, "Bronze")

wheel(8, 0, 116, 26)
for sign in (-1, 1):
    for dz in (-1, 1):
        prism(
            6,
            3,
            [
                (sign * y, 116 + dz * z)
                for y, z in ((14, 12), (45, 39), (68, 39), (68, 43), (43, 43), (10, 16))
            ],
            "Iron",
            0.6,
        )
    y = sign * 100
    box(10, y, 36, 17, 14, 12, "Iron", 1)
    lozenge(19, y, 36, 5, 5, 2, "Bronze")
    for i in range(16):
        link(
            y, 43 + i * 12, 0.3 + (i % 2) * tau / 4, "Bronze" if i % 5 == 0 else "Iron"
        )
export("RackGrille")

# The chains feed behind a fixed oak head case. The tips remain visible once raised.
box(0, 0, 0.1, 55, 318, 1.5, "Granite", 0.6)
for d in (-21, 21):
    box(d, 0, 0.9, 3, 282, 0.6, "Bronze", 0.15)
for side in (-1, 1):
    y = 151 * side
    for d in (12, -12):
        box(d, y, 220, 10, 33, 440, "Iron", 1)
        box(d * 1.48, y - 12 * side, 112, 3, 3, 222, "Bronze", 0.4)
    for h in (15, 114, 214, 320, 422):
        box(18, y, h, 6, 34, 17, "Iron", 1)
        for offset in (-10, 10):
            lozenge(21, y + offset, h, 3, 4, 2, "Bronze")
    for i in range(5):
        box(26, side * (15 + 30 * i), 332, 9, 29.7, 216, "Oak", 0.8)
    box(32, side * 100, 330, 6, 18, 210, "Iron", 0.8)
    wheel(36, side * 100, 251, 20)
for h in (227, 285, 421):
    box(32, 0, h, 9, 338, 13, "Iron", 1)
    box(36, 0, h, 2, 336, 3, "Bronze", 0.4)
    for y in range(-150, 151, 30):
        lozenge(37, y, h, 3, 5, 2, "Bronze")
export("RackGuides")


def render(name, duration, knocks, drag):
    # Damped inharmonic modes over short broadband impacts and a sliding rail.
    rate = 48000
    rng = Random(91)
    samples = [0.0] * round(rate * duration)
    for start, hz, decay, gain in knocks:
        first = round(start * rate)
        for i in range(first, min(len(samples), first + round(7 * rate * decay))):
            age = (i - first) / rate
            phase = tau * hz * age
            samples[i] += (
                gain
                * exp(-age / decay)
                * (
                    sin(phase)
                    + 0.53 * sin(phase * 1.71)
                    + 0.41 * sin(phase * 3.31)
                    + rng.uniform(-1, 1) * exp(-age * 120)
                )
            )
    if drag:
        for i in range(len(samples)):
            t = i / rate
            f = t / duration
            travel = f * f * (3 - 2 * f)
            samples[i] += sin(f * tau / 2) ** 2 * (
                0.27 * sin(74 * tau * t + 33 * travel)
                + 0.18 * sin(95 * tau * t)
                + 0.11 * rng.uniform(-1, 1)
            )
    scale = 25000 / max(map(abs, samples))
    data = array("h", (round(v * scale) for v in samples))
    with wave.open(str(cut.out / (name + ".wav")), "wb") as audio:
        audio.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        audio.writeframes(data.tobytes())


# Invert the door's smoothstep to time the paired rattles to each 12 cm of travel.
ticks = [(0, 219, 0.06, 1.2), (0.055, 690, 0.068, 0.7)]
for i in range(18):
    f = 0.5 - sin(asin(1 - 2 * (i + 0.5) / 18) / 3)
    for delay, pitch in [(0, 590), (0.019, 938)]:
        ticks.append((f * 2.6 + delay, pitch + 31 * (i % 4), 0.036, 0.67))
render("RackChain", 2.6, ticks, True)
render(
    "RackStop",
    1.15,
    [
        (0, 82, 0.098, 1.2),
        (0.026, 240, 0.158, 0.83),
        (0.062, 734, 0.085, 0.69),
        (0.15, 596, 0.04, 0.33),
        (0.27, 894, 0.06, 0.18),
    ],
    False,
)
