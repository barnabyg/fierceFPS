"""Aim and skin the hm08 fingers for either hand in the chosen pose."""

from mathutils import Vector
from Humans.body import cm, weights, source
from Humans import age
from Humans.textures import load


def grip(figure, side):
    wrist, palm, fingers = figure.arms.grip(figure, side)
    hand_point, joint = figure.hand_point, figure.joint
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
        point = hand_point(side, cm(figure.base[i]))
        result = Vector()
        for key, weight in binding.items():
            start, end, rotation = transforms[key]
            result += weight * (end + rotation @ (point - start))
        result /= sum(binding.values())
        return figure.arms.correct(side, result)

    return deform


def build(part):
    figure = part.figure
    joint = figure.joint
    if part.spec["shape"]["age"]:
        skin = age.hands(part, load(source, "young_lightskinned_female_diffuse"))
    else:
        skin = part.material("Skin", 0.55, texture="young_lightskinned_female_diffuse")
    for side in ("L", "R"):
        ids: dict[int, int] = {}
        faces: list = []
        wrist = joint("wrist." + side)
        axis = (joint("finger3-1." + side) - wrist).normalized()

        def visible(i, axis=axis, wrist=wrist, side=side):
            v = figure.base[i]
            return (
                (v.x if side == "L" else -v.x) > 3.78
                and v.z > 0.78
                and (cm(v) - wrist).dot(axis) > -2.4
            )

        for indices, uv in figure.skin_faces:
            if all(visible(i) for i in indices):
                if part.spec["shape"]["age"]:
                    uv = list(age.hand_uv(uv))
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

        posed = grip(figure, side)
        points = [posed(i, binding) for i, binding in zip(original, bindings)]
        if side == "L" and figure.pose["arms"] == "supported":
            figure.arms.settle_palm(points, faces)
        part.surface(
            points,
            faces,
            skin,
            part.spec["skin"]["hands"],
            lambda i, p: bindings[i],
        )

    figure.arms.dress(part)
