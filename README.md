# Gömülü Sistemler Türkiye: kod örnekleri

[![build-and-test](https://github.com/gomulu-sistemler-turkiye/examples/actions/workflows/ci.yml/badge.svg)](https://github.com/gomulu-sistemler-turkiye/examples/actions/workflows/ci.yml)

[Gömülü Sistemler Türkiye](https://www.linkedin.com/company/gomulu-sistemler-turkiye/) LinkedIn sayfasındaki gönderilerin kodları burada. Gönderi görseline kodun yalnızca bir parçası sığıyor; burada tamamı derlenebilir hâlde, çalıştığını gösteren testleriyle birlikte duruyor.

| Gönderi | Klasör | Konu |
|---|---|---|
| 21 Aralık 2026 | [02-i2c-bus-recovery](02-i2c-bus-recovery) | I2C hattı kilitlenince "bus clear" |
| 22 Aralık 2026 | [03-volatile-race](03-volatile-race) | volatile yetmez: kesme ve yarış durumu |
| 28 Aralık 2026 | [07-watchdog-alive-flags](07-watchdog-alive-flags) | Watchdog'u yalnızca bütün görevler çalışırken beslemek |
| 30 Aralık 2026 | [09-byte-order](09-byte-order) | Paketleri struct ile değil, bayt bayt yazmak |
| 5 Ocak 2027 | [12-tick-wraparound](12-tick-wraparound) | 49,7 gün sonra takılan zamanlayıcı |
| 7 Ocak 2027 | [14-baud-error](14-baud-error) | 16 MHz kristalle 115200 baud hatası |

Mini testlerin kodları, cevapları açıklandıktan sonra eklenir.

## Nasıl çalıştırılır?

Linux, macOS ya da Windows'ta Git Bash ile:

```sh
./run_tests.sh              # cc ile
CC=clang ./run_tests.sh     # başka bir derleyiciyle
```

Testler bilgisayarda çalışır. Donanıma bağlı kısımlar (pinler, kesmeler, watchdog) küçük arayüzlerin arkasında duruyor. Testler bu arayüzlerin yerine donanımı taklit eden bir model koyuyor. Örneğin I2C testinde, okuma ortasında SDA'yı tutan bir sensör modeli var. Her klasörün açıklamasında STM32'ye nasıl bağlanacağı da yazıyor.

Her yüklemede GitHub Actions şunları yapar:

- **Bilgisayar testleri:** Kodları gcc ve clang ile `-Wall -Wextra -Wpedantic -Wconversion -Werror` bayraklarıyla derler, testleri çalıştırır.
- **Bellek ve tanımsız davranış denetimi:** Aynı testleri AddressSanitizer ve UBSan açıkken bir kez daha çalıştırır.
- **Mikrodenetleyici derlemesi:** Hedef kodunu `arm-none-eabi-gcc` ile Cortex-M0+, M3 ve M4 için derler.

## Kurallar

- Kodda isimler, yorumlar ve metinler İngilizce; açıklamalar Türkçe.
- Lisans MIT: kopyala, kendi projende kullan.
- Bir hata ya da daha iyi bir yol gördüysen issue aç ya da gönderinin altına yaz.
