# WebSocket Protokolü — Basket Robot

Uygulama (React Native) ↔ ESP8266 arasındaki haberleşme. Tüm mesajlar **JSON** metin (WebSocket TEXT) olarak gönderilir.

- **Bağlantı:** ESP8266 `Robot13` adlı bir WiFi Access Point açar (şifre: `robot1234`). Telefon bu ağa bağlanır.
- **Adres:** `ws://192.168.4.1:81`

## Uygulama → Robot (komutlar)

| Komut | Mesaj | Açıklama |
|-------|-------|----------|
| Başlat | `{"cmd":"start"}` | Sistemi hazır duruma getir |
| İlerle | `{"cmd":"advance"}` | İleri hareket et |
| Atış Yap | `{"cmd":"shoot"}` | Flywheel'i çalıştır ve topu at |
| Durdur | `{"cmd":"stop"}` | Tüm hareketi/flywheel'i durdur |
| Bitir | `{"cmd":"finish"}` | Görevi sonlandır |
| Alana git (2 puan) | `{"cmd":"goto","zone":"2pt"}` | 2 puanlık alana konumlan |
| Alana git (3 puan) | `{"cmd":"goto","zone":"3pt"}` | 3 puanlık alana konumlan |

## Robot → Uygulama (geri bildirim)

**Onay (ack):** her komut alındığında gönderilir.
```json
{ "type": "ack", "cmd": "start" }
```

**Durum (status):** durum değiştiğinde ve periyodik (3 sn) gönderilir.
```json
{
  "type": "status",
  "state": "moving",     // idle | ready | moving | aiming | shooting | stopped | finished
  "zone": "2pt",          // 2pt | 3pt (opsiyonel)
  "battery": 86,          // % (opsiyonel)
  "message": "Ilerliyor"  // serbest metin (opsiyonel)
}
```

## Notlar
- Uygulama tarafı, gelen JSON'da `type:"status"` ise üstteki "Robot Durumu" kartını günceller.
- Bağlantı koparsa uygulama 2.5 sn'de bir otomatik yeniden bağlanmayı dener.
- Adres uygulama içinden değiştirilebilir (örn. ESP32'yi mevcut WiFi'ya bağlarsanız o IP'yi girin).
