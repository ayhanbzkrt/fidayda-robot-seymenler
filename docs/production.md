# Yapım ve doğrulama · Production guide

[Türkçe ana sayfa](../README.md) · [English overview](../README.en.md)

## Outputs

| Komut / Command | Çıktı / Output | Ayrıntı / Detail |
|---|---|---|
| `make check` | Terminal | Sözler, altyazılar, ses ve ağız hareketleri / Lyrics, captions, audio and mouth samples |
| `make smoke` | `build/chorus.mp4` | 00:38–00:40, 48 kare / frames |
| `make quick` | `build/preview.mp4` | Tam film / Full film, 960 × 540 |
| `make film` | `build/Fidayda_Ankara_Seymenleri.mp4` | Tam film / Full film, 1920 × 1080 |
| `make audio` | `build/audio/` | Yeni ses, altyazı ve ağız verileri / New audio, subtitles and lip cues |

## Türkçe

Videoyu oluşturmak için [ana sayfadaki kurulum](../README.md) yeterli. `make test` ilk nakaratı çizer ve süre, kare sayısı, altyazılar, ses kanalları ve hatalı girişler için kontrolleri çalıştırır. Daha az CPU iş parçacığı kullanmak isterseniz `OMP_NUM_THREADS=4 make film` komutunu kullanın. Her başarılı çalıştırma aynı adlı çıktıyı yeniler.

### Vokalleri ve bağlamayı yeniden üretme

Aşağıdaki komutlar Python 3.12 ve 64 bit Linux ile denendi. Ubuntu’da sanal ortam ve derleyici için `python3-venv`, `python3-dev` ve `build-essential` paketleri gerekebilir. PyWORLD derleme sırasında bir C++ derleyicisi kullanır.

```bash
python3 -m venv .venv
source .venv/bin/activate
CC=gcc CXX=g++ python3 -m pip install -r requirements.txt
make audio
make check ASSETS=build/audio
make quick ASSETS=build/audio
```

Yeni miks, kelime zamanları ve ağız verileri `build/audio/` altında oluşur. `ASSETS` seçeneği olmadan çalışan komutlar, depoyla gelen [performans verilerini](../assets) kullanır. Sesi veya sözleri değiştirdiğinizde FLAC, ASS, SRT ve DAT dosyalarını aynı çalıştırmadan alın. Böylece ünlülerin başlangıçları ve ağız biçimleri birbirini izler.

### Bir dize nasıl işleniyor?

1. [Nota dizisi](../audio/score.py) her dize için başlangıcı, nota aralıklarını, ünlülerin zamanlarını ve robot numarasını tutar. Bir zaman birimi 125 milisaniyedir.
2. [Türkçe sesbirimler](../audio/phon.py) eSpeak NG ile üretilir. [Vokal betiği](../audio/vocals.py) WORLD kullanarak perdeyi ve hece sürelerini düzenler. Sözcük vurgusu ve ağız hareketleri de burada hesaplanır.
3. [Bağlama modeli](../audio/saz.py) tezene vuruşunu, tel titreşimlerini ve gövde rezonansını hesaplar. [Miks](../audio/mix.py) vokalleri ve çalgıları 48 kHz stereo ses dosyasında birleştirir.
4. [Sahne kodu](../src/film.cpp) kamerayı, adımları ve her robotun ağız biçimini günceller. [Çizim kodu](../src/render.hpp) üçgenleri, yüzey ışığını ve gölgeleri hesaplar. [Video betiği](../scripts/render.sh) karelere altyazı ekler ve sesle birleştirir.

`cue.dat` dosyasında 12.840 kayıt vardır. Her kayıtta küçük bayt önce gelecek biçimde altı adet 32 bit kayan noktalı sayı bulunur. İlk üç değer yeşil, kırmızı ve mavi robotların ağız açıklığını, sonraki üçü aynı sırayla genişliği verir.

## English

Follow the [basic setup](../README.en.md) to render with the supplied assets. To regenerate the audio, use the Python commands above. The optional synthesis path was tested on 64-bit Linux with Python 3.12 and GCC. Some installations also need the Python development headers, venv support and a C++ compiler.

The score uses 125 ms units. eSpeak NG supplies Turkish phonemes and WORLD changes their timing and pitch. The same timing controls the karaoke captions and mouth shapes. The lute model simulates the pick attack, string courses and soundboard resonances. The mixer renders 48 kHz stereo audio.

The cue file contains 12,840 records at 120 Hz. Each record consists of six little-endian float32 values. The first three are mouth openings for the green, red and blue robots. The last three are mouth widths in the same order. At 24 fps the renderer advances five records per frame.

The generated files stay in `build/audio/`. Use `make film ASSETS=build/audio` to render with them. A plain `make film` reads the bundled assets. To limit CPU usage, run `OMP_NUM_THREADS=4 make film`. Successive renders replace the corresponding output in `build/`.

The [test suite](../tests/test_project.py) decodes an actual two-second chorus, checks the trailer and rejects truncated mouth data. Rendering and encoding libraries may produce slight differences between platforms. The checks cover timing and structure. Assess the musical phrasing and visual likeness by watching the result.

## GitHub

**Türkçe.** GitHub üzerinden paylaşmak istediğinizde [aktarım betiğini](../scripts/github.sh) inceleyin. Komut ZIP klasöründe yeni bir Git geçmişi oluşturur. Git bundle dosyasından klonlanan bir depoda ise var olan geçmişi ve sürüm etiketini kullanır. GitHub CLI oturumunuzdaki hesabın altında `fidayda-robot-seymenler` adlı **özel** bir depo açar. Aynı adda bir depo varsa oluşturma işlemi durur. Komutun kendi başına herkese açık yayın yapma seçeneği yoktur.

**English.** The optional [helper](../scripts/github.sh) creates a new private repository under the account signed in through GitHub CLI. It preserves history when run from a bundle clone and initializes a fresh Git history in an extracted ZIP. The helper only runs when explicitly invoked. An existing repository with the same name prevents creation.

```bash
gh auth status --hostname github.com
bash scripts/github.sh --private
```
