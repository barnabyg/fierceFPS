"""Tileable texture fields and PNG output for Blender-authored materials."""

import bpy
import numpy as np


def load(source, name):
    image = bpy.data.images.load(str(source / (name + ".png")))
    rgba = np.empty((image.size[1], image.size[0], 4), dtype=np.float32)
    image.pixels.foreach_get(rgba.ravel())
    return rgba


def wrapped_noise(u, v, seed):
    """Sample repeatable dye pools with interpolation across each tile edge."""
    rng = np.random.default_rng(seed)

    def noise(cells, height=None):
        grid = rng.standard_normal((height or cells, cells))
        x, y = u * cells, v * len(grid)
        i, j = x.astype(int), y.astype(int)
        a, b = x - i, y - j
        right = (i + 1) % cells
        below = (j + 1) % len(grid)
        return (1 - b) * ((1 - a) * grid[j, i] + a * grid[j, right]) + b * (
            (1 - a) * grid[below, i] + a * grid[below, right]
        )

    return noise


def save(part, name, rgba, data=False, alpha=True):
    h, w = rgba.shape[:2]
    image = bpy.data.images.new(name, w, h, alpha=alpha, is_data=data)
    image.pixels.foreach_set(np.clip(rgba, 0, 1).astype(np.float32).ravel())
    image.filepath_raw = str(part.output / (name + ".png"))
    image.file_format = "PNG"
    image.save()


def save_rgb(part, name, rgb, data=True):
    rgba = np.stack((*rgb, np.ones_like(rgb[0])), axis=-1)
    save(part, name, rgba, data, alpha=False)
