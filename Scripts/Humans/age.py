"""Mature profile and worn skin in the shared hm08 bind pose and UV atlas."""

from math import exp
import numpy as np
from Humans.textures import save


def profile(p, x, z, age):
    # Millimetres of change. Keep the nose root and lid margins fixed.
    def field(cx, cz, w, h):
        return exp(-(((x - cx) / w) ** 2 + ((z - cz) / h) ** 2))

    tip = field(0, 65, 1.42, 1.26)
    mouth = field(0, 62.1, 2.45, 1.15)
    jowl = field(3.9, 60.8, 1.7, 1.5)
    jaw = field(0, 59.1, 2.1, 1.35)
    fold = field(1.85 + (64.5 - z) * 0.38, 63, 0.51, 1.84)
    bag = field(3.35, 66.77, 1.62, 0.41)
    hollow = field(3.46, 66.27, 1.82, 0.45)
    # Narrow and draw back the lips. Lift the point of the chin and let
    # the tip of the nose and tissue below the cheeks settle lower.
    p.x *= 1 + age * (0.075 * jowl + 0.15 * tip - 0.06 * mouth)
    p.y += age * (3.1 * jaw - 4.8 * tip - 5.3 * jowl - 3.6 * mouth * (z - 62.1)) / 100
    p.z += (
        age
        * (
            6.8 * jaw
            + 2.1 * bag
            - 2.2 * hollow
            + 3.8 * tip
            - 4.6 * mouth
            - 3.2 * fold
            + 1.4 * jowl
        )
        / 100
    )


def mottling(skin, amount, seed):
    rng = np.random.default_rng(seed)
    h, w = skin.shape[:2]
    y, x = np.mgrid[-10:11, -10:11]
    for _ in range(w * h // 620):
        i, j = rng.integers(11, h - 11), rng.integers(11, w - 11)
        diameter = rng.uniform(1.2, 4.6)
        spots = np.exp(-(x * x * 1.28 + y * y) / diameter**2)
        skin[i - 10 : i + 11, j - 10 : j + 11] *= 1 - (
            spots * amount * rng.uniform(0.1, 0.38)
        )[:, :, None] * [0.62, 0.85, 0.84]


def wrinkles(skin, x, y, wash, age):
    # Interrupt creases on the bridge, then let them fan out towards
    # the temples and turn around the corners of the compressed mouth.
    v = abs(y)
    shift = np.sin(0.26 * y) + 0.65 * np.cos(0.07 * y)
    lines = wash(1635 - 0.0014 * y * y + shift, 17, 1.91, 64)
    lines += wash(1683, 9 + 0.27 * (1683 - x), 14, 2.3)
    lines += wash(1698 + 0.18 * (v - 77) + shift, 90, 2.4, 22)
    lines += wash(1757 - 0.007 * (v - 62) ** 2 + shift, 64, 2.7, 35)
    for slope in (-0.63, 0.18, 0.76):
        lines += wash(1718 + slope * (v - 92) + shift, 110, 1.91, 21)
    lines += wash(1835, 48 + 0.37 * (x - 1835) + 0.019 * y, 32, 3.7)
    lines += 0.58 * wash(1872, 65 + 0.2 * (x - 1872) + shift, 28, 2.4)
    lines += 0.65 * wash(1763 - 0.14 * (v - 65) + shift, 94, 2.21, 27)
    lines += wash(1886, 52 + 0.28 * (x - 1886), 26, 3.3)
    lines += wash(1903 - 0.006 * y * y + shift, 5, 3, 29)
    lines += wash(1845, 19, 10, 21) * np.cos(y * 0.49) ** 6
    skin *= 1 + age * wash(1860, 0, 21, 40)[:, :, None] * [0.03, 0.24, 0.22]
    # Cool shadows below the zygoma. Warm, speckled high spots.
    skin *= 1 - age * wash(1825, 95, 38, 23)[:, :, None] * [0.22, 0.18, 0.09]
    skin *= 1 + age * (0.21 * np.roll(lines, 3, axis=1) - 0.33 * lines)[:, :, None]
    mottling(skin, age, 75)
    return lines * age


def hands(part, rgba):
    # In the atlas the backs of the hands are mirrored. Follow each tendon
    # from the wrist to the knuckle, then lay short folds across each joint.
    area = np.s_[0:276, 805:1498]
    skin = rgba[area][:, :, :3]
    y, x = np.mgrid[:276, 805:1498]
    x = 1151.5 + abs(x - 1151.5)
    age = part.spec["shape"]["age"]
    mottling(skin, age, 165)
    line = np.zeros_like(x)
    for u, v, du, dv in (
        (1231, 174, -16, -37),
        (1304, 111, -10, -32),
        (1349, 120, 24, -39),
        (1382, 147, 34, -23),
        (1405, 184, 28, -10),
    ):
        length = np.hypot(du, dv)
        along = ((x - u) * du + (y - v) * dv) / length
        across = ((y - v) * du - (x - u) * dv) / length
        for joint in (0, length, 1.69 * length):
            for fold in (-3.8, 0, 4.1):
                depth = along - joint + fold + 0.036 * across**2
                line += np.exp(-((depth / 1.65) ** 2) - (across / 12) ** 2)
        hollow = across + 0.14 * along + 3 * np.sin(0.11 * along)
        tendon = np.exp(-(((along + 35) / 35) ** 2))
        skin *= (
            1
            + age
            * (
                tendon
                * (
                    0.135 * np.exp(-((hollow / 4.1) ** 2))
                    - 0.135 * np.exp(-(((hollow + 6) / 4.3) ** 2))
                )
            )[:, :, None]
        )
    skin *= 1 - age * line[:, :, None] * 0.32
    # Keep the hand islands and the narrow strips of wrist. Repack into
    # the unused margins of a half-width atlas at the original density.
    packed = rgba[:512, 640:1664].copy()
    packed[:192, :80] = rgba[1600:1792, :80]
    packed[:192, -80:] = rgba[1600:1792, 1488:1568]
    save(part, "Knuckles", packed)
    return part.material("Skin", part.spec["skin"]["roughness"], texture="Knuckles")


def hand_uv(uv):
    for u, v in uv:
        x, y = u * 2048, v * 2048
        if y > 512:
            x, y = (x if x < 80 else x - 1488 + 944), y - 1600
        else:
            x -= 640
        if not (0 < x < 1024 and 0 < y < 512):
            raise ValueError("Hand UV outside the packed skin atlas")
        yield x / 1024, y / 512
