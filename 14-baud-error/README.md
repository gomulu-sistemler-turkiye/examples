# 16 MHz kristalle 115200 baud neden sorun çıkarır?

UART baud hızı, işlemci saatinin bir tam sayıya bölünmesiyle üretilir. ATmega328P'de (Arduino Uno) bu bölme şöyle:

- **Normal mod:** baud = f_cpu / (16 × (UBRR + 1))
- **Çift hız (U2X):** baud = f_cpu / (8 × (UBRR + 1))

16 MHz ve 115200 baud için:

| Mod | UBRR | Gerçek hız | Hata |
|---|---|---|---|
| Normal | 8 | 111111 | −%3,55 |
| U2X (Arduino bunu kullanır) | 16 | 117647 | +%2,12 |
| 14,7456 MHz kristal, normal | 7 | 115200 | %0 |

Alıcı her karakterde start bitine göre yeniden senkronlanır. Ama 10 bitlik bir çerçeve boyunca biriken kayma belli bir sınırı geçerse son bitler yanlış örneklenir. Karşı tarafın da kendi hatası varsa iki hata toplanabilir.

**Bilgisayarda neden görünmüyor:** Uno'daki USB dönüştürücü çip de 16 MHz'te aynı hatayla çalışır. Sorun, tam 115200 baud'da çalışan bir GPS ya da Bluetooth modülüyle konuşurken çıkar.

**Tuhaf kristaller:** Bu yüzden bazı kartlarda 14,7456 MHz ya da 18,432 MHz gibi kristaller görürsün. Bunlar standart baud hızlarına tam bölünür.

**Ne kadar hata kabul edilir:** Veri sayfasındaki "Recommended Maximum Receiver Baud Rate Error" tablosuna bak. 8N1 çerçeve için normal modda bu sınır yaklaşık ±%2. avr-libc'deki `<util/setbaud.h>` bu hesabı derleme anında yapar ve hata `BAUD_TOL`'u geçerse uyarı verir.

## Dosyalar

- `avr_baud.h`, `avr_baud.c`: UBRR ve hatayı yalnızca tam sayı aritmetiğiyle hesaplar. Hata, milyonda bir (ppm) cinsinden verilir.
- `test_avr_baud.c`: Gönderideki sayıları tek tek doğrular: 16 MHz, 14,7456 MHz, 18,432 MHz ve sınır dışı değerler.
- `baud_table.c`: Komut satırı aracı. Bir kristal frekansı verirsin, yaygın baud hızları için UBRR ve hata tablosunu basar:

```sh
./build/baud_table 16000000
```
