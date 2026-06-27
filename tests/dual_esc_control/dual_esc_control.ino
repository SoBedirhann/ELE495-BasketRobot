/*
 * Çift ESC Kontrolü — Senkron Flywheel Sürüş
 * 
 * İki ESC arasındaki başlangıç değer farklarını ESC1_OFFSET ve
 * ESC2_OFFSET ile kompanze eder. w/s tuşları ile 10'ar adım hız
 * artırılıp azaltılabilir, r ile durdurulur.
 */

#include <Servo.h>

Servo esc1, esc2;
#define ESC1_PIN 5   // D1 = GPIO5
#define ESC2_PIN 4   // D2 = GPIO4
#define ESC1_OFFSET 30
#define ESC2_OFFSET 110

int hiz = 1000;

void motorDur() {
  hiz = 1000;
  esc1.writeMicroseconds(1000);
  esc2.writeMicroseconds(1000);
  Serial.println("Dur");
}

void motorYaz() {
  esc1.writeMicroseconds(hiz + ESC1_OFFSET);
  esc2.writeMicroseconds(hiz + ESC2_OFFSET);
  Serial.println("Hiz: " + String(hiz));
}

void setup() {
  Serial.begin(115200);
  esc1.attach(ESC1_PIN, 1000, 2000);
  esc2.attach(ESC2_PIN, 1000, 2000);
  delay(2000);

  Serial.println("=== HAZIR ===");
  Serial.println("w=+10 | s=-10 | r=dur");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'w') {
      hiz = min(hiz + 10, 2000 - ESC2_OFFSET);
      motorYaz();
    } else if (c == 's') {
      hiz -= 10;
      if (hiz <= 1000) motorDur();
      else             motorYaz();
    } else if (c == 'r') {
      motorDur();
    }
  }
}
