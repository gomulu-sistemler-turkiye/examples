# 49,7 gün sonra takılan zamanlayıcı

Cihaz laboratuvarda haftalarca sorunsuz çalışıyor. Sahada ise yaklaşık 50 gün sonra bir zamanlayıcı ya erken tetikleniyor ya da hiç tetiklenmiyor.

**Sebep:** STM32 HAL'deki `HAL_GetTick()` ve Arduino'daki `millis()` 32 bitlik işaretsiz değer döndürür. 2³² milisaniye yaklaşık 49,7 gün eder; sonra sayaç sıfıra döner.

```c
if (now >= last + 500)      /* BAD  */
if (now - last >= 500)      /* GOOD */
```

**İlk karşılaştırma iki şekilde bozulur:**

1. **Erken tetiklenme:** `last + 500` taşar ve küçük bir sayıya döner, zamanlayıcı neredeyse hemen tetiklenir.
2. **Hiç tetiklenmeme:** Döngü, son tarihi sayacın sıfıra döndüğü anda atlar. Bundan sonra `now` küçüktür, `last + 500` ise hâlâ çok büyüktür. Koşul neredeyse 50 gün boyunca sağlanmaz.

**İkinci karşılaştırma** her durumda doğrudur. İşaretsiz çıkarma 2³²'ye göre (modüler) yapılır, sayaç sıfıra dönse bile fark doğru çıkar. İki şart var:
- Değerlerin hepsi `uint32_t` olmalı.
- Ölçtüğün süre 49,7 günden kısa olmalı.

## 16 bitlik sayaçlarda tuzak

Bir zamanlayıcının `CNT` yazmacı gibi 16 bitlik bir sayaçta aynı yöntem, ancak sonuç geri dönüştürülürse çalışır:

```c
(uint16_t)(now - start) >= interval
```

`uint16_t` değerleri işleme girmeden önce `int`'e yükseltilir. Dönüşüm yapılmazsa sayaç sıfıra döndükten sonra `now - start` negatif çıkar.

## Dosyalar

- `tick_timer.h`: `tick_elapsed()`, `tick16_elapsed()`, bir de testte göstermek için hatalı sürüm.
- `blink.c`: Hedefte kullanım örneği; LED'i her 500 ms'de bir yakıp söndürür.
- `test_tick_timer.c`: Test için 50 gün beklemiyoruz. Sayacı taşmaya 4 saniye kala başlatıp 10 saniyelik çalışmayı taklit ediyor:
  - **Doğru yöntem:** 20 tetiklenmenin hepsi tam 500 ms arayla geliyor.
  - **Hatalı yöntem:** Hem erken tetiklenme hem de hiç tetiklenmeme durumu ayrı ayrı gösteriliyor.
