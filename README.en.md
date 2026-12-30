# Fidayda · Robot Seğmenler

[Türkçe](README.md) · [14-second trailer with sound](docs/media/preview.mp4) · [Build guide](docs/production.md) · [Credits](docs/credits.md)

Three moustached robots perform **Fidayda (Hüdayda)**, a folk song from Ankara, Türkiye. They wear embroidered jackets inspired by Ankara’s seğmen dancers. The green robot opens on the bağlama, a long-necked lute, before the trio trade verses and sing the chorus together.

[![Three robot dancers with Ankara Castle, the Victory Monument and Atakule behind them](docs/media/ankara.jpg)](docs/media/preview.mp4)

**Ayhan Bozkurt · AI’Han** &nbsp; | &nbsp; 1 min 47 sec &nbsp; | &nbsp; 1920 × 1080 &nbsp; | &nbsp; 24 fps &nbsp; | &nbsp; Turkish vocals

## One word, three voices

At 00:38 the first chorus begins. The Python synthesizer stretches Turkish vowels to follow the score and calculates two values for each singer 120 times per second. These values control how wide and how far the robot opens its mouth. The C++ renderer draws a frame every five samples. A separate subtitle track uses the same timing to highlight the word being sung.

![Silent four-second loop from the first chorus](docs/media/fidayda.gif)

[Watch with sound](docs/media/preview.mp4) · [Line subtitles](assets/Fidayda.srt) · [Word timing](assets/Fidayda.ass)

## Run locally

The repository includes the stereo mix and lip cues. The C++17 renderer runs on the CPU. You need Bash, GNU Make, Python 3 and FFmpeg. From the repository root on Ubuntu or Debian, run the following commands.

```bash
sudo apt-get update
sudo apt-get install -y g++ make python3 ffmpeg fonts-dejavu-core
make test
```

The test renders two seconds of the first chorus with sound and highlighted lyrics. Pick a resolution for the full performance once the checks pass.

| Command | Output | Duration |
|---|---|---|
| `make test` | `build/chorus.mp4` · 640 × 360 | 2 s |
| `make quick` | `build/preview.mp4` · 960 × 540 | 107 s |
| `make film` | `build/Fidayda_Ankara_Seymenleri.mp4` · 1920 × 1080 | 107 s |

## Explore the code

| What to change | Source |
|---|---|
| Footwork, solo order and camera paths | [film.cpp](src/film.cpp) |
| Moustaches, jackets, handkerchief and mouth shapes | [dancers.hpp](src/dancers.hpp) |
| Lute body, tuning pegs and picking hand | [baglama.hpp](src/baglama.hpp) |
| Victory Monument in Ulus and Atakule | [ulus.hpp](src/ulus.hpp) |
| Notes, syllables and vocal parts | [score.py](audio/score.py) |
| Turkish vocal synthesis and caption timing | [vocals.py](audio/vocals.py) |
| Plucked strings and soundboard resonance | [saz.py](audio/saz.py) |

Try changing the fabric colour in `kerchief` in [dancers.hpp](src/dancers.hpp), then run `make test` to see the result with the existing soundtrack.

[Rebuilding the audio](docs/production.md) · [Credits and visual references](docs/credits.md) · [Ayhan Bozkurt](https://github.com/ayhanbzkrt)
