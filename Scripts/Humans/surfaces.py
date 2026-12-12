"""Local, tileable wool, leather and brass. Use the same swatch for different parts."""

from math import tau
import numpy as np
from Humans.textures import save_rgb, wrapped_noise


indigo = "445983"


def garment_dye(part, default):
    # Each fitted sleeve crosses the outfit and hand meshes.
    layers = part.spec["layers"]
    if "oilskin" in layers:
        return "39615a"
    if "dress" in layers:
        return indigo
    if "coat" in layers:
        return "a8563a"
    return default


def finish(part, kind, settings=None, *, label="Brass"):
    """Bake seamless colour, DX tangent normals and roughness per 18 cm swatch."""
    if settings is None:
        settings = part.spec["finishes"]["wool" if kind == "embroidery" else kind]
    wear = settings["wear"]
    size = 512
    v, u = np.indices((size, size)) / size
    noise = wrapped_noise(u, v, 63)

    def swatch(label, color, relief, roughness, metal=0):
        def slope(axis):
            return np.roll(relief, 1, axis) - np.roll(relief, -1, axis)

        relief = relief * settings["detail"]
        x, y = slope(1), -slope(0)
        k = 0.5 / np.sqrt(1 + x * x + y * y)
        rgb = color.transpose(2, 0, 1) if color.ndim == 3 else (color, color, color)
        tint = bytes.fromhex(settings["tint"])
        save_rgb(
            part, label + "Dye", [c * (t / 255) for c, t in zip(rgb, tint, strict=True)]
        )
        save_rgb(part, label + "Normal", (0.5 + x * k, 0.5 + y * k, 0.5 + k))
        save_rgb(part, label + "Roughness", (roughness, roughness, roughness))
        return part.material(
            label,
            label + "Roughness",
            metal,
            texture=label + "Dye",
            normal=label + "Normal",
        )

    nap = noise(145) * 0.9 + noise(370) * 0.6
    clouds = noise(7) * 0.7 + noise(34) * 0.5
    scuff = np.maximum(0, noise(15, 180) + noise(39) - 1.1) * wear
    creases = np.exp(-abs(noise(6, 12) + 0.09 * noise(20)) * 8)
    warp = np.sin(tau * 64 * u + 0.5 * noise(20, 10))
    weft = np.sin(tau * 64 * v + 0.5 * noise(10, 20))
    yarn = warp * weft + 0.2 * np.cos(tau * 128 * (u - v))
    if kind == "oilskin":
        # Rain trails break through the wax. Dry salt blooms along the
        # exposed folds, leaving the low spots darker and slicker.
        run = np.maximum(0, noise(59, 5) + 0.37 * noise(18, 3) - 0.44)
        salt = wear * (scuff + 0.74 * creases + 0.28 * np.maximum(0, clouds))
        return swatch(
            "Oilskin",
            0.79 + 0.21 * salt + 0.12 * clouds - 0.14 * run + 0.045 * yarn,
            0.079 * yarn + 0.084 * nap + 0.17 * salt - 0.36 * creases,
            settings["roughness"] + 0.17 * salt + 0.064 * clouds - 0.12 * run,
        )
    if kind == "wool":
        return swatch(
            "Wool",
            0.79
            + 0.135 * nap
            + 0.1 * clouds
            + 0.14 * yarn
            + 0.18 * scuff
            - 0.12 * creases,
            0.28 * yarn + 0.15 * nap + 0.18 * clouds - 0.4 * creases,
            settings["roughness"] + 0.07 * nap + 0.06 * clouds,
        )
    grain = noise(64) + 0.7 * nap
    if kind == "leather":
        return swatch(
            "Leather",
            0.74 + 0.08 * grain + 0.13 * clouds + 0.22 * scuff - 0.14 * creases,
            0.1 * grain + 0.25 * scuff - 0.52 * creases,
            settings["roughness"] + 0.06 * grain + 0.11 * clouds - 0.12 * scuff,
        )
    tarnish = wear * np.maximum(0, clouds + 0.5 * nap)
    if kind == "brass":
        return swatch(
            label,
            0.98 - 0.22 * tarnish - 0.08 * nap,
            0.046 * nap + 0.08 * scuff,
            settings["roughness"] + 0.17 * tarnish + 0.06 * nap,
            0.84,
        )
    if kind != "embroidery":
        raise ValueError(f"Unknown finish {kind}")
    # The folded mantle hem occupies the bottom quarter of each swatch.
    # Closely spaced diagonal dashes fill each chevron with gold thread.
    x = (u * 12) % 1
    y = 18 * v
    d = abs((u * 4) % 1 - 0.72 + 0.234 * abs(y - 2.78))
    stripe = np.clip((0.079 - d) * 60, 0, 1) * np.clip(
        (1.47 - abs(y - 2.78)) * 24, 0, 1
    )
    thread = np.clip((0.105 - abs(x - 0.34 - 0.26 * y)) * 44, 0, 1) * np.clip(
        (1.04 - y) * 32, 0, 1
    )
    floss = (stripe + thread) * (0.9 + 0.1 * np.sin(tau * (u * 112 + v * 24)))
    edge = np.exp(-(((y - 0.38) / 0.16) ** 2))
    fray = wear * np.exp(-y) * (0.36 * clouds + 0.35 * nap)

    def rgb(hex_color):
        return np.array([int(hex_color[i : i + 2], 16) / 255 for i in (0, 2, 4)])

    teal = rgb("3b6d80")
    gold = rgb("f1c984")
    dye = (teal + (gold - teal) * floss[:, :, None]) * (
        0.85
        + 0.14 * nap
        + 0.1 * clouds
        + 0.16 * yarn
        + 0.17 * scuff
        - 0.1 * creases
        + 0.3 * edge
        + fray
    )[:, :, None]
    return swatch(
        "Embroidery",
        dye,
        0.26 * yarn + 0.145 * nap + 0.2 * clouds + 1.3 * floss + 0.68 * edge,
        (settings["roughness"] - 0.01) + 0.08 * clouds - 0.13 * floss,
    )
