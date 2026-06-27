# Basket Robot Kontrol — TOBB ETÜ Bitirme Projesi

ESP-WROOM-32 tabanlı, ping-pong topunu flywheel ile potaya atan robotun
**bare React Native** kontrol uygulaması. Telefon ESP32'nin açtığı WiFi ağına
bağlanır, WebSocket üzerinden komut gönderir ve robottan durum bilgisi alır.

## Özellikler
- **Komutlar:** Başlat · İlerle · Atış Yap · Durdur · Bitir
- **Hedef alan seçimi:** 2 puanlık / 3 puanlık alana git
- **Canlı durum kartı:** robot durumu, hedef alan, batarya
- **Bağlantı yönetimi:** düzenlenebilir adres, otomatik yeniden bağlanma
- **Mesaj günlüğü:** gönderilen/alınan tüm JSON mesajları
- TOBB ETÜ amblemi ile özelleştirilmiş arayüz

## Proje yapısı
```
src/
  protocol.ts            # JSON komut/durum protokolü (tek doğruluk kaynağı)
  theme.ts               # TOBB ETÜ renkleri
  ws/useRobotSocket.ts   # WebSocket bağlantı hook'u
  components/
    TobbLogo.tsx         # TOBB ETÜ amblemi (bağımlılıksız)
    ActionButton.tsx     # Komut butonu
  screens/
    ControlScreen.tsx    # Ana kontrol ekranı
firmware/
  esp32_basket_robot/    # ESP32 Arduino firmware (WebSocket server, AP modu)
PROTOCOL.md              # Haberleşme protokolü dokümanı
```

## Kurulum ve çalıştırma (Android)

> Gereksinimler: Node 22+, Android Studio + SDK, JDK 17–22.

```bash
cd BasketRobot
npm install

# 1) Metro paketleyiciyi başlat
npm start

# 2) Cihaz/emülatör bağlıyken (ayrı terminal):
npm run android
```

USB ile gerçek telefon kullanıyorsanız: telefonda Geliştirici Seçenekleri →
USB hata ayıklamayı açın, `adb devices` ile göründüğünü doğrulayın.

## ESP32 firmware'ı yükleme
1. Arduino IDE'de **Kütüphane Yöneticisi**'nden şunları kurun:
   - `WebSockets` (Markus Sattler / arduinoWebSockets)
   - `ArduinoJson` (Benoit Blanchon, v6+)
2. Kart olarak **ESP32 Dev Module** seçin.
3. `firmware/esp32_basket_robot/esp32_basket_robot.ino` dosyasını açın,
   motor/flywheel pinlerini kendi devrenize göre düzenleyin ve yükleyin.
4. ESP32 açılınca `BasketRobot` adlı WiFi ağı yayınlar (şifre: `robot1234`).

## Kullanım
1. Telefondan **BasketRobot** WiFi ağına bağlanın.
2. Uygulamayı açın → adres `ws://192.168.4.1:81` (varsayılan) → **Bağlan**.
3. Bağlantı yeşil olunca komutları ve hedef alan butonlarını kullanın.

Protokol detayları için [PROTOCOL.md](PROTOCOL.md).

## Notlar
- `ws://` (şifresiz) bağlantı için Android network-security-config eklenmiştir
  (yalnızca yerel/ESP32 adreslerine izin verir).
- Resmi TOBB ETÜ logosunu kullanmak isterseniz `src/components/TobbLogo.tsx`
  içindeki yönergeyi izleyerek bir PNG ile değiştirebilirsiniz.
- iOS için `cd ios && pod install` sonrası `npm run ios` (macOS gerekir).
