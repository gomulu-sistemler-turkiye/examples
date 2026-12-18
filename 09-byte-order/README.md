# Paketleri struct ile değil, bayt bayt yaz

İki cihaz birbirine veri gönderiyor. Gönderilen değer 1, karşı tarafta okunan 16777216. Neden?

Bir struct'ı olduğu gibi UART'a ya da ağa göndermenin iki gizli sorunu var:

1. **Dolgu (padding):** Derleyici alanların arasına boş baytlar ekleyebilir. Bu boşluklar derleyiciye ve mimariye göre değişir. Bu klasördeki `struct telemetry` bellekte dolgu baytlarıyla daha büyüktür, protokolde ise her zaman 7 bayttır.
2. **Bayt sırası (endianness):** Cortex-M işlemciler neredeyse her zaman little-endian çalışır; 0x00000001 bellekte `01 00 00 00` olarak durur. Karşı taraf veriyi big-endian okursa değer 0x01000000, yani 16777216 olur.

**Çözüm:** Protokolü bayt bayt tanımla ve kaydırma ile yaz. `write_u32_be()` hangi işlemcide çalışırsa çalışsın aynı sırayı üretir: big-endian, yani "ağ sırası". Okurken `read_u32_be()` aynı şekilde kaydırarak birleştirir.

**Peki packed struct?** Dolguyu çözer ama bayt sırasını çözmez. Üstelik packed bir alanın adresini alıp kullanırsan, hizalanmamış erişimi desteklemeyen Cortex-M0'da HardFault alabilirsin.

## İki ince nokta

- **Kaydırmadan önce dönüştür:** `read_u32_be()` her baytı önce `uint32_t`'ye çeviriyor, sonra kaydırıyor. Çevirmeseydi `p[0]` önce `int`'e yükseltilirdi; `0x80 << 24` de 32 bitlik `int`'i taşırır. Bu, tanımsız davranıştır.
- **İşaretli değerleri elle dönüştür:** Sıcaklık gibi işaretli değerlerde, aralık dışındaki bir sayıyı işaretli tipe çevirmek C'de derleyiciye bağlıdır (implementation-defined). Kod bu yüzden ikiye tümleyen (two's complement) dönüşümünü açıkça yapıyor.

## Dosyalar

- `byte_order.h`, `byte_order.c`: 16 ve 32 bit big-endian yazma ve okuma fonksiyonları, ayrıca örnek bir 7 baytlık paket.
- `test_byte_order.c`: Testin kontrol ettikleri:
  - **Bayt dizilişi:** Baytlar tek tek doğru sırada mı?
  - **Gidiş-dönüş:** Sınır değerler yazılıp geri okununca aynı çıkıyor mu?
  - **Negatif sıcaklıklar:** Doğru kodlanıp doğru çözülüyor mu?
  - **Gönderideki hata:** `memcpy` ile gönderilen 1, karşı tarafta 16777216 olarak okunuyor mu?
