"""Original mono stone scrapes. Python 3, no sample inputs."""

from array import array
import math
import random
import wave

rng = random.Random(725)
rate = 44100
for name, duration in (("Grind", 0.46), ("Lift", 1.65)):
    samples = array("h")
    bass = grit = impact = 0.0
    stop = duration - (0.06 if name == "Grind" else 0.64)
    for i in range(round(duration * rate)):
        t = i / rate
        noise = rng.uniform(-1, 1)
        grit += 0.16 * (noise - grit)
        bass += 0.009 * (noise - bass)
        if rng.random() < 0.001:
            impact = rng.random()
        impact *= 0.997
        pressure = min(1, t * 24, max(0, (stop - t) * 16))
        pulse = 0.6 + 0.2 * math.sin(40 * t) + 0.2 * math.sin(83 * t)
        v = pressure * (bass * 4 + grit * (pulse + impact) + 0.08 * math.sin(355 * t))
        if t >= stop:
            dt = t - stop
            v += math.exp(-11 * dt) * (0.6 * math.sin(390 * dt) + 3 * bass + grit)
        samples.append(int(31000 * math.tanh(v) * min(1, (duration - t) * 30)))
    with wave.open("Saved/" + name + ".wav", "wb") as output:
        output.setparams((1, 2, rate, 0, "NONE", ""))
        output.writeframes(samples.tobytes())
