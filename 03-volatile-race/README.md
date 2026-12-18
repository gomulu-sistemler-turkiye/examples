# volatile yetmez: kesme ve yarış durumu

`volatile`, derleyicinin değişkeni her seferinde bellekten okumasını sağlar. Ama okumayla yazmanın bölünmeden yapılacağını garanti etmez.

```c
uint32_t n = pulses;   /* an interrupt right here ...                */
pulses = 0;            /* ... adds a pulse that this line erases     */
```

İki satır arasında kesme gelirse, o sırada sayılan darbe sıfırlanır ve kaybolur. Pencere birkaç komut genişliğinde olduğu için hata nadir görülür ve testte yakalanması zordur.

## Üç sürüm

| Fonksiyon | Durum | Not |
|---|---|---|
| `read_and_clear_pulses_racy()` | Hatalı | Yalnızca karşılaştırma için duruyor |
| `read_and_clear_pulses()` | Doğru | Kısa kritik bölge, bütün Cortex-M'lerde çalışır |
| `read_and_clear_pulses_atomic()` | Doğru | C11 `atomic_exchange`; Cortex-M3 ve üstü |

**Kritik bölge sürümü:**
- **Kesme durumu korunur:** Kesmeleri körü körüne açmaz. `irq_save()` PRIMASK'in eski değerini saklar, `irq_restore()` aynen geri koyar. Fonksiyon kesmeler zaten kapalıyken çağrılırsa kapalı kalır.
- **Kesme kaybolmaz:** Bölge içindeyken gelen kesme NVIC'te bekler (pending) ve bölge kapanınca çalışır.
- **Bölge kısa tutulmalı:** Aynı kesme bu sırada iki kez gelirse yalnızca bir kez işlenir. Bekleme biti tektir.

**Atomik sürüm:**
- **Cortex-M0/M0+'da yok:** C11 sürümü, M0 ve M0+'da derlenmez, çünkü bu çekirdeklerde (ARMv6-M) gereken LDREX/STREX komutları yok. Kod bunu `__ARM_ARCH_6M__` ile ayırıyor.

## Dosyalar

- `pulse_counter.h`, `pulse_counter.c`: Asıl kod.
- `../common/irq.h`: Cortex-M için PRIMASK kaydet ve geri koy (`mrs` / `cpsid i` / `msr`).
- `test_pulse_counter.c`: Kesmeyi tam okuma ile sıfırlama arasına düşürür. Donanımda milyonda bir yaşanan durumu her seferinde yeniden üretir. Testin gösterdikleri:
  - **Hatalı sürüm:** 4 darbeden birini kaybeder.
  - **Doğru sürümler:** Darbelerin dördünü de korur.
  - **Kesmeler zaten kapalıyken:** Fonksiyon onları açmaz.
