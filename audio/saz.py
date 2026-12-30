"""Bağlama simulation and folk accompaniment for the Fidayda arrangement.
The scale is shared with vocals.py. This module uses physical string partials,
a pick transient, two lightly detuned strings plus an octave string, and
resonances of a wood soundboard. No external recordings are required.
"""

from functools import lru_cache

import numpy as np
import scipy.signal as sig
from score import DURATION, UNIT, instruments, notes, song

SR = 24000
N = SR * DURATION
root = 116.54
rng = np.random.default_rng(1973)


def tonefilter(y, hz, mode="highpass"):
    return sig.sosfilt(sig.butter(2, hz, fs=SR, btype=mode, output="sos"), y)


def modal(y, f, q):
    b, a = sig.iirpeak(f, q, fs=SR)
    return sig.lfilter(b, a, y)


def shape(y, ms=9):
    return y * np.minimum(1, np.arange(len(y))[::-1] / (ms * 0.001 * SR))


def add(dst, y, t, a=1):
    k = round(SR * t)
    if k < 0:
        y = y[-k:]
        k = 0
    n = min(len(y), len(dst) - k)
    if n > 0:
        dst[k : k + n] += y[:n] * a


@lru_cache(maxsize=256)
def course(n, variant):
    f = root * 2 ** (n / 12)
    t = np.arange(round(SR * 1.44)) / SR
    y = np.zeros_like(t)
    gen = np.random.default_rng(int((n + 32) * 500) + 39 * variant)
    # Two thin strings on the same course and one lower wound string.
    for ix, (cents, octave, vol) in enumerate(
        [(-6.3, 2, 0.76), (6.9, 2, 0.60), (1.7, 1, 0.66)]
    ):
        hz = f * octave * 2 ** ((cents + gen.uniform(-0.55, 0.55)) / 1200)
        z = np.maximum(0, t - (0.0038 * ix if variant % 2 else 0.0042 * (2 - ix)))
        p = 0.146 + gen.uniform(-0.027, 0.032)
        nn = min(47, int(8600 / hz))
        attack = 1 - np.exp(-z / 0.00049)
        # The strings sharpen very briefly as they leave the plectrum.
        phase = (
            2
            * np.pi
            * hz
            * (
                z
                + 0.000355 * (1 - np.exp(-z / 0.019))
                + 0.00004 * np.sin(2 * np.pi * 5.2 * z)
            )
        )
        v = np.zeros_like(t)
        for i in range(1, nn + 1):
            a = np.sin(np.pi * i * p) / i**0.955
            a *= 0.83 + 0.19 * np.sin(i * 3.824 + variant) + 0.14 * gen.random()
            ring = np.exp(-z * (3.19 + 0.40 * i + 0.025 * i * i + 0.00033 * hz))
            v += (
                a
                * ring
                * np.sin(
                    phase * i * np.sqrt(1 + 0.000019 * i * i) + gen.uniform(-0.25, 0.25)
                )
            )
        y += vol * v * attack
    pick = tonefilter(gen.standard_normal(len(t)), 2100)
    y += pick * np.exp(-t / 0.004) * 0.51 + gen.normal(0, 0.016, len(t)) * np.exp(
        -t / 0.064
    )
    y = tonefilter(y, 125)
    y += 0.34 * modal(np.tanh(2.1 * y), 2650, 1.7) * np.exp(-t * 22)
    q = y * 0.57
    for freq, Q, g in [
        (178, 6, 0.93),
        (341, 9, 0.72),
        (580, 7, 0.85),
        (848, 8, 0.96),
        (1240, 6, 0.69),
        (2280, 3, 0.94),
        (3100, 5, 0.58),
        (4750, 3, 0.35),
    ]:
        q += g * modal(y, freq, Q)
    q = tonefilter(q, 8650, "lowpass")
    return q / max(0.1, np.sqrt(np.mean(q[:1500] ** 2))) * 0.22


def strike(dest, tm, pitch, gain, hold, up):
    a = course(round(pitch, 3), up % 4)
    t = np.arange(min(len(a), max(1, round(SR * (hold + 0.138))))) / SR
    z = np.maximum(t - hold, 0.0)
    add(dest, a[: len(t)] * np.exp(-z * 37), tm, gain)


def pattern(dest, when, lines, stop, volume, inst=False):
    ext = lines + [(stop, 0)]
    for i, (at, n) in enumerate(lines):
        dt = ext[i + 1][0] - at
        if dt <= 0:
            continue
        # Repeated down and up strokes on long notes. The rapid ornament groups
        # change left-hand position with a softer attack.
        offsets = [0]
        if dt >= 3.95:
            offsets += [2]
        if dt >= 5.95:
            offsets += [4]
        if dt >= 7.95:
            offsets += [6]
        if inst and dt == 3:
            offsets += [2]
        if not inst and at >= 28 and i == len(lines) - 1:
            offsets = [0]
        for j, b in enumerate(offsets):
            dur = (offsets[j + 1] if j + 1 < len(offsets) else dt) - b
            amp = volume * (1.18 if (at + b) % 4 == 0 else (0.67 if dt < 0.8 else 0.92))
            if j:
                amp *= 0.65
            delay = 0.003 * rng.standard_normal()
            strike(
                dest,
                when + (at + b) * UNIT + delay,
                n,
                amp * rng.uniform(0.9, 1.08),
                dur * UNIT * 0.93,
                int((at + b) * 2) // 2 + int(when),
            )


def saz():
    solo = np.zeros(N)
    rhythm = np.zeros(N)
    for start, section, end in instruments:
        pattern(solo, start, section, end, 1.12, True)
    for i, (start, text, section, on, stop, lead) in enumerate(song):
        v = 0.51 if lead != 3 else 0.66
        pattern(solo, start, section, stop, v)
        if i in [1, 5, 12, 16]:
            pattern(solo, start, notes("28G 29A 30B 31C"), 32, 0.91, True)
        if i in [0, 4, 7, 8, 11, 15, 18, 19]:
            strike(solo, start + 3.777, section[-1][1], 0.48, 0.165, i)
    for bar in range(53):
        inst = bar < 3 or bar in [25, 51, 52]
        chorus = 19 <= bar < 25 or 43 <= bar < 51
        loud = 1.05 if inst else (1.1 if chorus else 0.85)
        # Plectrum brushes the open courses between the fast melody strokes.
        for j in range(16):
            if j % 2 == 1 and (j not in [3, 7, 11, 15] or bar % 3 == 0):
                continue
            t = bar * 2 + j * UNIT + (rng.random() - 0.5) * 0.008
            if bar == 52 and j > 9:
                continue
            gain = (
                (
                    [
                        0.64,
                        0.12,
                        0.33,
                        0.19,
                        0.41,
                        0.1,
                        0.37,
                        0.18,
                        0.57,
                        0.15,
                        0.36,
                        0.14,
                        0.46,
                        0.11,
                        0.28,
                        0.23,
                    ][j]
                )
                * loud
            )
            pitches = [0, 7, 12] if j % 4 == 0 else ([7, 0] if j % 2 == 0 else [12])
            if j in (6, 10, 14) and (bar % 4 == 0):
                pitches = [0, 12]
            for ix, p in enumerate(pitches):
                strike(
                    rhythm,
                    t + ix * 0.015,
                    p,
                    gain * (1 - 0.17 * ix),
                    0.26 if j % 4 == 0 else 0.116,
                    j + ix + bar,
                )
    strike(solo, 106, 0, 1.2, 0.93, 2)
    for j, n in enumerate([0, 7, 12]):
        strike(rhythm, 106 + j * 0.013, n, 0.74, 0.95, j)
    return solo, rhythm


def percussion():
    out = np.zeros(N)
    for bar in range(53):
        gain = 0.78 if bar < 2 else 1
        for j in [0, 3, 6, 8, 11, 14]:
            if j == 3 and bar % 2 == 0 or bar == 52 and j > 9:
                continue
            q = rng.uniform(0.986, 1.018)
            t = np.arange(9000) / SR
            y = np.sin(
                2 * np.pi * q * (75 * t + 0.89 * (1 - np.exp(-t * 86)))
            ) * np.exp(-t * 13)
            y += (
                0.32
                * np.sin(2 * np.pi * q * (141 * t + 0.70 * (1 - np.exp(-t * 80))))
                * np.exp(-t * 16)
            )
            y += 0.19 * rng.normal(size=len(t)) * np.exp(-t * 185)
            y *= np.minimum(1, t * 1350)
            add(out, y, bar * 2 + j * 0.125, 0.41 * gain * (1 if j % 8 == 0 else 0.49))
        for j in [2, 4, 7, 10, 12, 15]:
            if j == 7 and bar % 2 == 0 or bar == 52 and j > 9:
                continue
            t = np.arange(4400) / SR
            q = rng.uniform(0.97, 1.03)
            noise = tonefilter(rng.normal(size=len(t)), 2250)
            y = 0.3 * np.sin(
                2 * np.pi * (280 * t + 0.28 * (1 - np.exp(-t * 50)))
            ) * np.exp(-t * 25) + 0.21 * noise * np.exp(-t * 47)
            for f, g in [(1044, 0.25), (1813, 0.36), (2565, 0.16), (3581, 0.15)]:
                y += g * np.sin(2 * np.pi * q * t * f) * np.exp(-t * 93)
            y += 0.35 * np.roll(y, 207)
            add(
                out,
                y,
                bar * 2 + j * 0.125 + rng.uniform(-0.006, 0.006),
                gain * (0.31 if j % 4 == 0 else 0.15),
            )
    t = np.arange(SR) / SR
    add(
        out,
        0.42 * np.sin(2 * np.pi * (72 * t + 1 - np.exp(-t * 140))) * np.exp(-t * 8),
        106,
    )
    return out


def main():
    solo, strum = saz()
    drums = percussion()
    np.savez(
        "saz.npz",
        solo=solo.astype("f4"),
        strum=strum.astype("f4"),
        drums=drums.astype("f4"),
    )


if __name__ == "__main__":
    main()
