"""Turkish singing, lip shapes, and word timings share a score clock."""

from pathlib import Path

import numpy as np
import pyworld as pw
from phon import rate, say
from scipy.io.wavfile import write
from scipy.ndimage import gaussian_filter1d as gauss
from scipy.signal import butter, sosfilt
from score import DURATION, UNIT, song, vowels

ROOT = 116.54


def renderline(row):
    start, text, mel, attacks, stop, lead = row
    x, ph = say(text.replace(",", ""), 129)
    phon = [(a.strip("'"), t) for a, t in ph]
    vs = [(t, phon[i + 1][1]) for i, (a, t) in enumerate(phon) if a in "aeEioO&uWy@UIY"]
    assert len(vs) == len(attacks), (text, vs, attacks)
    f, t = pw.dio(x, rate, frame_period=5, f0_floor=65, f0_ceil=400)
    f = pw.stonemask(x, f, t, rate)
    sp = pw.cheaptrick(x, f, t, rate)
    ap = pw.d4c(x, f, t, rate)
    # Keep consonants short. Extend the middle of the vowel, preserving its attack and release.
    ons = np.array(attacks) * UNIT
    begin = ons[0] - min(0.113, vs[0][0]) - 0.012
    end = stop * UNIT
    wall = [begin]
    src = [0.0]
    for k, ((a, b), on) in enumerate(zip(vs, ons)):
        if k < len(vs) - 1:
            nxt = ons[k + 1]
            conson = max(0, vs[k + 1][0] - b)
        else:
            nxt = end
            conson = phon[-2][1] - b
        dur = nxt - on
        cons = min(conson * 0.91, dur * 0.52)
        if k == len(vs) - 1:
            cons = min(0.14, cons)
        sustain = dur - cons
        hold = min(0.045, sustain * 0.29)
        wall += [on, on + hold, nxt - cons - hold, nxt - cons]
        src += [a, a + 0.32 * (b - a), a + 0.67 * (b - a), b]
    wall.append(end + 0.02)
    src.append(phon[-1][1])
    ts = np.arange(begin, end + 0.019, 0.005)
    times = np.interp(ts, wall, src)
    k = np.minimum((times / 0.005).astype(int), len(f) - 2)
    frac = (times / 0.005 - k).clip(0, 1)[:, None]
    sp = sp[k] * (1 - frac) + sp[k + 1] * frac
    ap = ap[k] * (1 - frac) + ap[k + 1] * frac
    # Correct the continuous pitch between syllables. Slides are in log frequency.
    idx = (
        np.searchsorted(np.array([a * UNIT for a, n in mel]), ts + 0.016, side="right")
        - 1
    )
    pitch = np.array([v for a, v in mel])[idx.clip(0)]
    pitch = gauss(pitch.astype(float), 3.2, mode="nearest")
    amt = np.min(np.abs(ts[:, None] - ons[None, :]), axis=1)
    pitch += (
        0.093
        * np.sin(2 * np.pi * (5.25 * ts + 0.11 * np.sin(4 * ts)))
        * np.minimum(1.0, amt / 0.145)
    )
    pitch += 0.036 * np.sin(2 * np.pi * ts * 2.03) - 0.49 * np.exp(
        -np.square(amt / 0.026)
    )
    freq = ROOT * 2 ** (pitch / 12)
    voiced = np.interp(times, t, f) > 52
    # Shift the formant envelope only, keeping all three voices in tune.
    form = [1.055, 0.965, 1.114, 1][lead]
    if form != 1:
        idx = np.clip(np.arange(sp.shape[1]) / form, 0, sp.shape[1] - 1.01)
        ip = idx.astype(int)
        w = idx - ip
        sp = sp[:, ip] * (1 - w) + sp[:, ip + 1] * w
    wave = pw.synthesize(
        np.ascontiguousarray(voiced * freq),
        np.ascontiguousarray(sp),
        np.ascontiguousarray(ap),
        rate,
        frame_period=5,
    )
    wave = sosfilt(butter(2, 74, fs=rate, btype="highpass", output="sos"), wave)
    # Moderate local compression. Preserve the unvoiced consonants and ends of syllables.
    N = round(0.015 * rate)
    power = np.sqrt(
        gauss(np.mean(np.pad(wave**2, (0, -len(wave) % N)).reshape(-1, N), axis=1), 2.8)
    )
    wtime = np.arange(len(wave)) / rate + begin
    wave *= np.interp(
        wtime - begin, np.arange(len(power)) * 0.015, (0.09 / (power + 0.012)) ** 0.65
    )
    wave *= np.clip(
        np.minimum((wtime - begin) / 0.009, (end + 0.016 - wtime) / 0.024), 0, 1
    )
    wave /= np.sqrt(np.mean(wave * wave) + 1e-9)
    wave = np.tanh(0.215 * wave)
    lip = np.interp(wtime[::110], np.arange(len(power)) * 0.015 + begin, power)
    lip = np.clip(lip / max(0.001, np.percentile(lip, 82)), 0, 1) ** 0.72
    formants = np.array(
        [0.58 if a in "oöuü" else (0.86 if a in "iı" else 1.0) for a in vowels(text)]
    )
    shape = np.interp(wtime[::110], ons, formants)
    # The first consonant belongs to its word, even if it precedes the notated vowel.
    wordtimes = []
    k = 0
    for word in text.split():
        shift = min(0.078, max(0.0, vs[k][0] - (vs[k - 1][1] if k else 0)) * 0.62)
        wordtimes.append((start + ons[k] - shift, word))
        k += len(vowels(word))
    return start + begin, wave, wtime[::110] + start, lip, shape, wordtimes


def captions(records):
    path = Path("Fidayda.srt")

    def stamp(s, sub=False):
        q = round(s * (1000 if sub else 100))
        den = 1000 if sub else 100
        return ("%02d:%02d:%02d,%03d" if sub else "%d:%02d:%02d.%02d") % (
            q // den // 3600,
            q // den // 60 % 60,
            q // den % 60,
            q % den,
        )

    with open("Fidayda.ass", "w") as f, path.open("w") as g:
        f.write("""[Script Info]
ScriptType: v4.00+
PlayResX: 1920
PlayResY: 1080
WrapStyle: 2
ScaledBorderAndShadow: yes
YCbCr Matrix: TV.709
[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: L,DejaVu Sans,79,&H001B1620,&H001B1620,&H00EDFAFF,&H801B1432,-1,0,0,0,100,100,0,0,1,5.6,1.7,2,40,40,47,1
[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
""")
        for i, ((start, words, n, a, stop, lead), rec) in enumerate(zip(song, records)):
            end = min(
                start + stop * UNIT + 0.061,
                records[i + 1][0][0] if i + 1 < len(records) else DURATION,
            )
            g.write(
                f"{i + 1}\n{stamp(rec[0][0], True)} --> {stamp(end, True)}\n{words}\n\n"
            )
            for j, (tm, word) in enumerate(rec):
                close = rec[j + 1][0] if j + 1 < len(rec) else end
                tag = r"{\1c&H2022A4&\3c&H86E6FF&}"
                text = " ".join(
                    tag + wd + r"{\r}" if j == k else wd
                    for k, (_, wd) in enumerate(rec)
                )
                f.write(f"Dialogue: 0,{stamp(tm)},{stamp(close)},L,,0,0,0,,{text}\n")


def main():
    bus = np.zeros((3, rate * DURATION))
    tt = np.arange(DURATION * 120) / 120
    cues = np.zeros((len(tt), 6))
    records = []
    for i, row in enumerate(song):
        st, y, t, lip, shape, times = renderline(row)
        print(i, row[1], flush=True)
        records.append(times)
        lead = row[-1]
        for j in range(3):
            if lead != j and lead != 3:
                continue
            delay = [0.022, 0, 0.034][j] if lead == 3 else 0
            z = y
            gain = 1.0
            if lead == 3:
                gain = [0.47, 0.73, 0.42][j]
                if j != 1:
                    from scipy.signal import resample

                    z = resample(y, round(len(y) * [1.004, 1, 0.996][j]))
            k = round((st + delay) * rate)
            bus[j, k : k + len(z)] += z * gain
            cues[:, j] += np.interp(tt - delay + 0.021, t, lip, left=0, right=0)
            cues[:, j + 3] += np.interp(tt - delay + 0.021, t, shape, left=0, right=0)
    cues.clip(0, 1).astype("<f4").tofile("cue.dat")
    captions(records)
    write(
        "vokal.wav",
        rate,
        (np.clip(bus.sum(axis=0) * 0.68, -0.995, 0.995) * 32767).astype("int16"),
    )
    np.save("vocals.npy", bus.astype("f4"))


if __name__ == "__main__":
    main()
