# Pin Haritası — ESP8266 NodeMCU

## Kullanılan Pinler

| Bileşen | NodeMCU Pin | GPIO | Görev |
|---------|-------------|------|-------|
| L298N IN1 | D1 | GPIO5 | Sağ motor ileri |
| L298N IN2 | D2 | GPIO4 | Sağ motor geri |
| L298N IN3 | D5 | GPIO14 | Sol motor ileri |
| L298N IN4 | D6 | GPIO12 | Sol motor geri |
| ESC 1 & 2 (paralel) | D7 | GPIO13 | Flywheel PWM |
| MG90S Gate Servo | D4 | GPIO2 | Top besleme kapısı |

L298N'in **ENA ve ENB** pinleri jumper ile sabit HIGH konumundadır; hız kontrolüne gerek duyulmadığından yazılım PWM kullanılmamıştır.

## Güç Dağıtımı

- **2×18650 Li-ion seri (7.4V)** → ana güç hattı
- **LM2596S Buck Converter** → 7.4V → 5V (ESP8266 VIN ve MG90S)
- **ESC'ler** → doğrudan 7.4V pilden
- **L298N** → 5V (motorlar 3V çekiyor)
- **GND ortak** — pil eksi, LM2596S IN-/OUT-, NodeMCU GND, L298N GND, ESC siyahlar, servo kahverengi

## Boş / Yedek Pinler

| Pin | GPIO | Not |
|-----|------|-----|
| D0 | GPIO16 | Servo.h desteklemez; LED/röle için uygun |
| D3 | GPIO0 | Boot pini, açılışta HIGH olmalı |
| D8 | GPIO15 | Boot pini, açılışta LOW olmalı |
| A0 | ADC0 | Analog giriş — pil voltajı ölçümü için ideal |
| RX/TX | GPIO3/1 | Serial — gerekirse sensör için kullanılabilir |

## Dikkat Edilecek Noktalar

- D3, D4, D8 boot pinleridir. D4'e MG90S bağlandığında sinyal yüksek empedanslı olduğundan açılışı engellemez.
- ESP8266 GPIO girişleri **3.3V toleranslıdır**. 5V dijital sinyal direkt verilmemelidir.
- S2 (GPIO9) ve S3 (GPIO10) **flash pinleridir**, kullanılmaz.
