"""Halvar's shop in centimetres, +X facing the square. The sill is at X=360."""

from random import Random
from Village.joinery import block, cuts, roof, shaft, tint

rng = Random(95)
sides = (-1, 1)
oak = "935d42"
gold = "eba947"
pine = "165455"
cream = "ffdfa8"


def lantern(x, y, z):
    for end in (-16, 16):
        block(x, y, z + end, 26, 26, 4, "Iron")
    for a in sides:
        for b in sides:
            block(x + 10 * a, y + 10 * b, z, 3, 3, 32, "Iron")
    block(x, y, z, 19, 19, 29, "Glow")
    shaft((x, y, z + 17), (x, y, z + 24), 18, "Bronze", n=8, tip=4)


def frontage():
    # Support the painted shop board on pegs below the projecting truss.
    block(397, 0, 365, 15, 407, 14)
    for side in sides:
        y = 151 * side
        block(390, y, 365, 100, 13, 15)
        shaft((427, y, 364), (427, y, 306), 2.3, "Iron", n=8)
        shaft((350, y, 331), (416, y, 362), 6)
        block(388, y, 222, 95, 10, 10)
        shaft((422, y, 222), (422, y, 204), 2, "Iron", n=8)
        lantern(422, y, 180)
    block(427, 0, 291, 10, 354, 76, "Timber", oak)
    block(433, 0, 291, 3, 341, 64, "Paint", pine)
    for s in sides:
        block(435, 0, 291 + 30 * s, 3, 338, 3, "Paint", gold)
        block(435, 168 * s, 291, 3, 3, 62, "Paint", gold)
        cuts.lozenge(436, 148 * s, 291, 9, 19, 3, "Paint")
        tint(gold)
        # Light through the leaded panes on both sides of the shopfront.
        for x, face in ((362, 1), (338, -1)):
            for y in [s * 223, s * 331]:
                block(x, y, 149, 7, 107, 141, "Timber", oak)
                block(x + face * 4, y, 149, 2, 94, 127, "Glow")
                for k in range(-2, 3):
                    block(x + 6 * face, y + 23 * k, 149, 5, 3, 127, "Iron")
                    block(x + 6 * face, y, 149 + 31 * k, 5, 96, 3, "Iron")
            block(x + face * 6, 277 * s, 74, 36, 236, 14)
        for y in [143 * s, 410 * s]:
            for k in (-1, 0, 1):
                block(365, y + 15 * k, 149, 9, 14, 143, "Timber", "719683")
            for z in (102, 195):
                block(372, y, z, 8, 46, 9)
        for y in [108 * s, 276 * s, 440 * s]:
            block(350, y, 169, 36, 15, 338, "Timber", oak)


def shell():
    # A tight plank floor, warm plaster and a heavy timber collar above the door.
    for i in range(-13, 14):
        block(
            0,
            i * 33,
            0,
            712,
            33,
            8,
            "Timber",
            rng.choice(["b58464", "c49776", "ca936a"]),
        )
    block(0, 0, 321, 707, 895, 13, "Timber", "b57656")
    block(-350, 0, 160, 20, 890, 320, "Lime", cream)
    block(350, 0, 279, 20, 179, 86, "Lime", cream)
    for s in sides:
        block(350, s * 266, 160, 20, 358, 320, "Lime", cream)
        block(0, s * 440, 160, 722, 20, 320, "Lime", cream)
        block(0, s * 440, 32, 748, 40, 78, "Slate", "8d8981")
        block(350, s * 266, 32, 30, 358, 78, "Slate", "99928b")
        for x in range(-340, 341, 170):
            block(x, 440 * s, 160, 18, 37, 320, "Timber", oak)
            shaft((x, 420 * s, 211), (x, 344 * s, 303), 9)
        for z in [72, 229, 314]:
            block(0, s * 440, z, 733, 30, 14, "Timber", oak)
            block(-350, s * 265, z, 40, 383, 14, "Timber", oak)
            block(350, s * 265, z, 40, 383, 14, "Timber", oak)
        cuts.prism(350 * s, 20, [(-444, 317), (444, 317), (0, 549)], "Lime", 1, 300)
        tint(cream)
        block(358 * s, 0, 321, 22, 894, 22, "Timber", oak)
        for j in range(-3, 4):
            h = 223 - abs(j) * 54
            block(366 * s, 108 * j, 321 + h / 2, 17, 12, h, "Timber", oak)
        for y in (-415, 415):
            shaft((368 * s, y, 330), (368 * s, 0, 540), 13)
        for x in [160 * s, 330 * s]:
            block(x, 0, 304, 18, 862, 22, "Timber", oak)
    roof(461, 394, 318, 241, "68879b")
    frontage()


def pot(x, y, z, r, h, c):
    # Tapered body and shoulder, contrasting lip, cork and paper band.
    def turn(base, top, lower, upper, colour):
        shaft(
            (x, y, z + h * base),
            (x, y, z + h * top),
            lower * r,
            "Paint",
            colour,
            10,
            upper * r,
        )

    turn(0, 0.64, 0.79, 1, c)
    turn(0.64, 0.8, 1, 0.5, c)
    turn(0.8, 0.95, 0.5, 0.47, c)
    turn(0.9, 0.96, 0.56, 0.56, gold)
    turn(0.96, 1, 0.41, 0.5, "c78f5b")
    turn(0.24, 0.52, 0.89, 0.98, "f5dfae")


def stock():
    # Open-backed shelves around the merchant and along the two side walls.
    colours = ("a84527", "18454c", "306d63", "d18f28", "506391")
    for side in sides:
        for x, y in [
            (-310, side * 165),
            (-310, side * 338),
            (-22, side * 396),
            (150, side * 396),
        ]:
            wall = x != -310

            def panel(dy, z, w, h):
                if wall:
                    block(x + dy, y, z, w, 51, h)
                else:
                    block(x, y + dy, z, 51, w, h)

            for edge in (-81, 81):
                panel(edge, 124, 9, 245)
            for row, z in enumerate([23, 74, 127, 178, 230]):
                panel(0, z, 165, 7)
                if row == 4:
                    continue
                r = rng.choice([9, 12, 16])
                c = rng.choice(colours)
                for offset in range(-69 + r, 70 - r, r * 2 + 4):
                    if rng.random() < 0.16:
                        continue
                    pot(
                        x + offset * wall,
                        y + offset * (not wall),
                        z + 3.5,
                        r,
                        rng.uniform(25, 42),
                        c,
                    )
    # Walnut counter and a raised seat. Leave the centre clear for the trader's pan.
    block(-260, 0, 17, 160, 191, 34)
    block(-160, 0, 84, 60, 470, 8, "Timber", "e5af75")
    block(-160, 0, 43, 54, 461, 76, "Timber", oak)
    for k in range(-2, 3):
        y = k * 90
        block(-131, y, 44, 6, 80, 64, "Timber", "b47a57")
        block(-127, y, 44, 4, 67, 52, "Timber", pine)
        cuts.lozenge(-124, y, 44, 14, 22, 4, "Paint")
        tint(gold)
    for side in sides:
        block(-161, side * 332, 47, 65, 192, 91, "Timber", oak)
        block(-161, side * 332, 94, 70, 194, 7)
        for i in range(7):
            block(-153, side * (273 + i * 19), 124, 6, 17, 51, "Timber", "d3ab82")
        for z in [105, 142]:
            block(-147, side * 330, z, 6, 139, 8)
        for i in range(4):
            pot(
                -170 + rng.randint(-9, 9),
                side * (82 + i * 34),
                88,
                rng.randint(8, 14),
                rng.randint(21, 36),
                rng.choice(colours),
            )
        shaft((-100, side * 144, 308), (-100, side * 144, 221), 2, "Iron", n=8)
        lantern(-100, side * 144, 197)
    # A runner leads from the threshold to the counter.
    block(85, 0, 4.6, 373, 173, 1, "Paint", "932f24", 0)
    for s in sides:
        for y in (71, 80):
            block(85, s * y, 5.3, 366, 3, 0.7, "Paint", gold, 0)
        for i in range(-5, 6):
            block(85 + 32 * i, s * 63, 5.4, 10, 6, 0.8, "Paint", "eaba79", 0)


def build():
    shell()
    stock()
    cuts.export("Provisions")
