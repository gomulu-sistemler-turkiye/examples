# Watchdog nerede beslenmeli?

Watchdog'un tek görevi var: yazılım kilitlenirse cihazı resetlemek. Yanlış yerde beslenirse hiçbir şeyi korumaz.

**En sık hata:** Watchdog'u periyodik bir zamanlayıcı kesmesinde koşulsuz beslemek. Ana döngü sonsuz bir döngüye takılsa ya da bir görev kilitlense bile kesmeler çalışmaya devam eder. Watchdog beslenir, cihaz takılı kalır.

## Bu koddaki yöntem

1. Her görev, işinin bir turunu bitirince `task_alive(ALIVE_xxx)` ile kendi bitini set eder.
2. `watchdog_service()`, bitlerin hepsi toplandıysa watchdog'u besler ve bitleri sıfırlar.
3. Bir görev takılırsa onun biti gelmez, watchdog beslenmez, cihaz resetlenir.

`watchdog_service()` zamanlayıcı kesmesinden de çağrılabilir. Artık koşulsuz beslemiyor.

Küçük ama önemli bir ayrıntı: `alive_flags |= bit` bir oku-değiştir-yaz işlemidir. Görevler ve kesmeler aynı anda bit set edebileceği için bu işlem kısa bir kritik bölgenin içinde yapılıyor. Kritik bölge olmazsa aradaki bir kesmenin biti kaybolabilir ve watchdog gereksiz yere resetler.

RTOS kullanıyorsan aynı iş için event group (FreeRTOS'ta `xEventGroupSetBits` / `xEventGroupWaitBits`) biçilmiş kaftan.

## Dosyalar

- `watchdog_monitor.h`, `watchdog_monitor.c`: Asıl kod.
- `test_watchdog_monitor.c`: Testin gösterdikleri:
  - **Bütün görevler raporladığında:** Watchdog beslenir.
  - **Bir görev takılınca:** 100 turda bir kez bile beslenmez.
  - **Her besleme için:** Bütün görevlerden yeniden rapor gerekir.

## STM32'ye bağlamak

```c
void watchdog_feed(void)
{
    IWDG->KR = 0xAAAAu;     /* reload the independent watchdog */
}
```

**Reset sebebini kaydet:** Açılışta reset sebebini oku ve kaydet. HAL'de `__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST)` ile oku, sonra `__HAL_RCC_CLEAR_RESET_FLAGS()` ile temizle. Sahadaki cihazların ne sıklıkla watchdog resetine düştüğünü bilmek, hatayı bulmanın ilk adımıdır.

**Pencereli watchdog:** Mümkünse pencereli watchdog (WWDG) kullan. Çok geç beslemek kadar çok erken beslemek de hata sayılır.
