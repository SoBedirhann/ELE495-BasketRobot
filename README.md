# ELE 495 Bitirme Tasarım Projesi — Otonom Pinpon Topu Atan Robot

**Grup 13 — TOBB ETÜ Elektrik-Elektronik Mühendisliği**

## Proje Ekibi

- Bedirhan Özdemir (231201037)
- Duygu Kaser (231201016)
- İshak Berke Yıldız (221201002)
- Elif Sönmezgöz (221201008)

**Danışman:** İmam Şamil Yetik

## Proje Özeti

80×120 cm minyatür basketbol platformunda otonom hareket eden, iki farklı renkli zone'dan potaya pinpon topu atan robot. ESP8266 mikrodenetleyici tabanlı, React Native mobil arayüz ile WebSocket üzerinden iletişim kurar.

## Donanım

- **İşlemci:** ESP8266 NodeMCU
- **Hareket motorları:** 2× DC motor + L298N motor sürücü
- **Fırlatma:** 2× XA2212 935KV brushless motor + 2× 40A ESC
- **Gate:** MG90S servo
- **Güç:** 2× 18650 Li-ion (7.4V) + LM2596S buck converter

## Yazılım

- **Firmware:** Arduino C++ (ESP8266)
- **Mobil:** React Native (Expo)
- **İletişim:** WebSocket / JSON (Access Point: `Robot13`, `ws://192.168.4.1:81`)

## Klasör Yapısı

```
firmware/main/          → Ana firmware (otonom görev FSM)
tests/                  → Test ve kalibrasyon kodları
mobile-app/             → React Native mobil uygulama
docs/                   → Dokümantasyon (pin map, kablolama)
```

## Pin Haritası

| Bileşen | NodeMCU Pin | GPIO |
|---------|-------------|------|
| L298N IN1 | D1 | GPIO5 |
| L298N IN2 | D2 | GPIO4 |
| L298N IN3 | D5 | GPIO14 |
| L298N IN4 | D6 | GPIO12 |
| ESC 1 & 2 (paralel) | D7 | GPIO13 |
| Gate Servo | D4 | GPIO2 |

L298N'in ENA ve ENB pinleri jumper ile sabit HIGH konumundadır.

## Lisans

Akademik proje. Açık kaynak kütüphaneler kendi lisansları altında kullanılmıştır.
