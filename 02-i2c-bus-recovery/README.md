# I2C hattı kilitlenince: bus clear

**Belirti:** Cihaz resetleniyor, yeniden açılıyor ama I2C sensörü artık cevap vermiyor. Gücü kesip açınca düzeliyor.

**Sebep:** Mikrodenetleyici, sensörden okuma yaparken resetlendi. Sensörün bundan haberi yok. Baytın kalan bitlerini göndermek için SDA'yı 0'da tutuyor ve saat bekliyor. Mikrodenetleyici açılınca hattı meşgul görüyor ve START üretemiyor.

**Çözüm:** I2C'yi başlatmadan önce hattı temizlemek. NXP'nin I2C spesifikasyonu (UM10204) bu yönteme "bus clear" diyor: en fazla 9 saat darbesi ver, sensör SDA'yı bu süre içinde bırakır.

## Bu koddaki ayrıntı

Her saat darbesinde SDA, SCL'yi çeyrek periyot geriden izler:

1. **SCL 0:** Önce SCL, sonra SDA 0'a çekilir.
2. **SCL 1:** SCL 1'e bırakılır, ardından SDA da bırakılır.
3. **Kontrol:** SDA'yı tutan kimse yoksa, SCL 1'deyken SDA yükselir. Bu bir STOP'tur ve bütün yan cihazlar başa döner.

Yani her darbe bir STOP denemesiyle biter ve fonksiyon, STOP geçtiği anda döner. Linux çekirdeğindeki `i2c_generic_scl_recovery()` de aynı yolu izler.

Neden "SDA 1 olunca dur, sonra STOP üret" yetmiyor? Sensör 1 bitini gönderirken SDA 1 görünür. Ama STOP için SCL'yi 0'a çektiğin anda sensör bir sonraki biti, belki bir 0'ı, koyar ve STOP gerçekleşmez. Aynı sebeple fonksiyon, hat boş görünse de en az bir darbe verir.

## Dosyalar

- `i2c_bus_recovery.h`, `i2c_bus_recovery.c`: Asıl kod. Donanımdan bağımsız, pinlere `struct i2c_pins` üzerinden erişiyor.
- `test_i2c_bus_recovery.c`: Bilgisayarda çalışan test. Okuma ortasında SDA'yı tutan bir sensör modeli kuruyor ve şunları deniyor:
  - 256 bayt değerinin hepsi
  - Her bit konumu, ACK aralığı dahil
  - Kısa devre olmuş SDA ve SCL hatları

  En kötü durum 9 saat darbesi çıkıyor, spesifikasyondaki sayıyla aynı.

## STM32'ye bağlamak (HAL)

PB6 = SCL, PB7 = SDA olsun. Önce iki pini `GPIO_MODE_OUTPUT_OD` (open-drain çıkış) olarak ayarla, kurtarmayı çalıştır, sonra I2C'yi başlat:

```c
static void scl_write(bool high) { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, high ? GPIO_PIN_SET : GPIO_PIN_RESET); }
static void sda_write(bool high) { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, high ? GPIO_PIN_SET : GPIO_PIN_RESET); }
static bool scl_read(void) { return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == GPIO_PIN_SET; }
static bool sda_read(void) { return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_7) == GPIO_PIN_SET; }

static const struct i2c_pins pins = { scl_write, sda_write, scl_read, sda_read, delay_us };

if (i2c_bus_recovery(&pins) != I2C_RECOVERY_OK) {
    /* log it: the slave needs a reset or a power cycle */
}
MX_I2C1_Init();
```

`delay_us` için DWT döngü sayacına dayalı kısa bir bekleme yeterli. Open-drain modda `HAL_GPIO_ReadPin` pinin gerçek seviyesini okur; bu yüzden SCL'yi tutan (clock stretching yapan) bir sensör de algılanır.
