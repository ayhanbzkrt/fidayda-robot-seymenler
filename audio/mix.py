import numpy as np
from saz import SR, N, tonefilter
from scipy.io.wavfile import write
from scipy.ndimage import gaussian_filter1d, maximum_filter1d
from scipy.signal import fftconvolve, resample_poly

v = np.load("vocals.npy")
with np.load("saz.npz") as b:
    lead, rhythm, drums = [b[k].astype(float) for k in ("solo", "strum", "drums")]
left, centre, right = resample_poly(v, 160, 147, axis=1).astype(float)[:, :N]
rng = np.random.default_rng(370)


def room(x, j):
    t = np.arange(int(0.9 * SR)) / SR
    ir = rng.normal(size=t.size) * np.exp(-t * 6.78) * 0.0034
    ir[: round(SR * 0.023)] = 0
    for s, g in [
        (0.029, 0.104),
        (0.056, 0.082),
        (0.077, 0.058),
        (0.126, 0.041),
        (0.252, 0.049),
    ]:
        ir[round((s + j * 0.009) * SR)] += g
    return fftconvolve(x, ir)[: len(x)]


out = []
for j in range(2):
    voice = (
        centre + left * (0.93 if j == 0 else 0.78) + right * (0.78 if j == 0 else 0.93)
    )
    voice += tonefilter(voice, 1760) * 0.097
    music = lead * (0.465 if j == 0 else 0.371) + rhythm * (0.32 if j == 0 else 0.43)
    y = voice + music + 0.85 * drums
    y += room(voice + music * 0.83 + drums * 0.16, j) * 1.10
    out.append(y)
mix = np.array(out).T
mix = tonefilter(mix.T, 39).T
mix = np.tanh(mix * 1.14)
peak = maximum_filter1d(np.max(abs(mix), axis=1), size=2400)
levels = gaussian_filter1d(np.maximum(0.68, peak[::96]), 15)
mix /= np.interp(np.arange(len(mix)) / 96, np.arange(len(levels)), levels)[:, None]
mix *= 0.555 / max(abs(mix).max(), 0.0001)
mix[-9000:] *= np.linspace(1, 0, 9000)[:, None]
audio = resample_poly(mix, 2, 1, axis=0)
write("mix.wav", 48000, (audio.clip(-0.96, 0.96) * 32767).astype("int16"))
