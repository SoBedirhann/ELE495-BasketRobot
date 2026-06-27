# Kablolama Şeması

## Güç Hatları (Breadboard Rayları)

```
[7.4V Hattı] ── Pilin + ucu
              ├── ESC 1 büyük kırmızı
              ├── ESC 2 büyük kırmızı
              └── LM2596S IN+

[5V Hattı] ── LM2596S OUT+
            ├── NodeMCU VIN
            ├── MG90S kırmızı
            └── L298N +5V (motor besleme)

[GND Hattı] ── Pilin - ucu
             ├── LM2596S IN- / OUT-
             ├── NodeMCU GND
             ├── L298N GND
             ├── ESC 1 büyük siyah
             ├── ESC 2 büyük siyah
             ├── ESC 1 sinyal GND (kahverengi)
             ├── ESC 2 sinyal GND (kahverengi)
             └── MG90S kahverengi
```

## Sinyal Bağlantıları

```
ESP8266 D1 ── L298N IN1
ESP8266 D2 ── L298N IN2
ESP8266 D5 ── L298N IN3
ESP8266 D6 ── L298N IN4
ESP8266 D7 ── ESC 1 sinyal (sarı) ── ESC 2 sinyal (sarı)  [paralel]
ESP8266 D4 ── MG90S turuncu
```

## L298N Motor Bağlantıları

```
L298N OUT1, OUT2 ── Sağ DC Motor
L298N OUT3, OUT4 ── Sol DC Motor
```

## ESC → Brushless Motor

```
ESC 1 (3 kalın kablo) ── XA2212 Motor 1 (3 kablo)
ESC 2 (3 kalın kablo) ── XA2212 Motor 2 (3 kablo)
```

Motor yönü ters dönüyorsa 3 kablodan ikisini yer değiştirin.

## Önemli Notlar

- **ESC küçük kırmızı (BEC) kabloları kullanılmaz** — yalıtım bandıyla boşta bırakılır.
- L298N **ENA ve ENB jumper'ları takılı** (sabit HIGH).
- LM2596S çıkış voltajı bağlantı öncesi **multimetre ile 5.0V'a ayarlanmalıdır**.
- ESC kalibrasyonu disk takmadan yapılmalıdır.
