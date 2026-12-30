# Fidayda · Robot Seğmenler

[English](README.en.md) · [14 saniyelik sesli tanıtım](docs/media/preview.mp4) · [Yapım notları](docs/production.md) · [Kaynaklar](docs/credits.md)

Üç bıyıklı robot, Ankara’nın **Fidayda (Hüdayda)** türküsünü seslendiriyor. Yeşil robot bağlamayla açılışı yapıyor. Kırmızı robot ilk dizeyi söylüyor. Mavi robot karşılık veriyor ve üçü nakaratta buluşuyor.

[![Ankara Kalesi, Zafer Anıtı ve Atakule önünde dans eden üç robot seğmen](docs/media/ankara.jpg)](docs/media/preview.mp4)

**Ayhan Bozkurt · AI’Han** &nbsp; | &nbsp; 1 dk 47 sn &nbsp; | &nbsp; 1920 × 1080 &nbsp; | &nbsp; 24 kare/sn &nbsp; | &nbsp; Türkçe

## Bir kelimeyi üç robot birlikte nasıl söylüyor?

İlk nakarat 38. saniyede başlıyor. Python, Türkçe seslerdeki ünlüleri nota sürelerine göre uzatıyor. Her robot için saniyede 120 kez ağız açıklığını ve genişliğini hesaplıyor. C++ sahneyi saniyede 24 kare çizdiği için her kare arasında beş ağız örneği var. O sırada söylenen sözcük de aynı zaman çizelgesinden okunarak altyazıda kırmızıyla vurgulanıyor.

![Fidayda nakaratından dört saniyelik sessiz kesit](docs/media/fidayda.gif)

[Sesli tanıtımı aç](docs/media/preview.mp4) · [Satır altyazısını incele](assets/Fidayda.srt) · [Kelime zamanlarına bak](assets/Fidayda.ass)

## İlk çalıştırma

Linux’ta C++17 derleyicisi, GNU Make, Bash, Python 3 ve FFmpeg gerekir. Hazır müzik ile ağız hareketleri depoda bulunur. Varsayılan kurulum CPU üzerinde çalışır.

Ubuntu veya Debian üzerinde aşağıdaki komutları depo kökünden çalıştırın.

```bash
sudo apt-get update
sudo apt-get install -y g++ make python3 ffmpeg fonts-dejavu-core
make test
```

Test, ilk nakaratın iki saniyesini sesli ve altyazılı olarak [yerel çıktı klasörüne](docs/production.md#outputs) yazar. Ardından seçtiğiniz çözünürlükte tam filmi oluşturabilirsiniz.

| Komut | Üretilen dosya | Süre |
|---|---|---|
| `make test` | `build/chorus.mp4` · 640 × 360 | 2 sn |
| `make quick` | `build/preview.mp4` · 960 × 540 | 107 sn |
| `make film` | `build/Fidayda_Ankara_Seymenleri.mp4` · 1920 × 1080 | 107 sn |

## Sahneyi değiştirmek

| İlgilendiğiniz ayrıntı | İlgili kod |
|---|---|
| Diz kırma, adımlar, solo sırası ve kamera | [film.cpp](src/film.cpp) |
| Bıyık, cepken, mendil ve ağız biçimleri | [dancers.hpp](src/dancers.hpp) |
| Bağlamanın teknesi, burguları ve tezene hareketi | [baglama.hpp](src/baglama.hpp) |
| Ulus Zafer Anıtı ve Atakule | [ulus.hpp](src/ulus.hpp) |
| Nota süreleri, heceler ve şarkıyı söyleyen robot | [score.py](audio/score.py) |
| Türkçe vokal ve altyazı zamanlaması | [vocals.py](audio/vocals.py) |
| Teller, tezene ve gövde rezonansı | [saz.py](audio/saz.py) |

Örneğin mendilin rengini değiştirmek için [dancers.hpp](src/dancers.hpp) içindeki `kerchief` işlevinde kumaş rengini düzenleyip `make test` çalıştırın. Ses sentezini yeniden çalıştırmanız gerekmez.

[Ses üretimi ve doğrulama](docs/production.md) · [Eser ve görsel referanslar](docs/credits.md) · [Ayhan Bozkurt](https://github.com/ayhanbzkrt)
