/*
 * Tek ESC Kalibrasyonu — XA2212 Brushless + 40A ESC
 * 
 * Kullanım:
 *   1. Pili ESC'ye BAĞLAMADAN bu kodu yükle
 *   2. Serial Monitor'u aç (115200)
 *   3. ESP'yi resetle
 *   4. "ŞİMDİ PİLİ TAK" mesajını görünce pili tak
 *   5. Bipleri dinle
 *   6. Test: h/o/y/s ile motor hızını kontrol et
 * 
 * DİSK/PERVANE TAKMA — kalibrasyon sırasında çıplak motor!
 */

#include <Servo.h>

Servo esc;
#define ESC_PIN 5  // D1 = GPIO5

void setup() {
  Serial.begin(115200);
  esc.attach(ESC_PIN, 1000, 2000);

  Serial.println("=== ESC KALIBRASYON ===");
  Serial.println("DIKKAT: Pervane/disk TAKMA!");
  delay(2000);

  Serial.println("Max sinyal: 2000us");
  esc.writeMicroseconds(2000);
  Serial.println(">>> SIMDI PILI TAK <<<");
  delay(5000);

  Serial.println("Min sinyal: 1000us");
  esc.writeMicroseconds(1000);
  Serial.println("Kalibrasyon tamamlandi");
  delay(3000);

  Serial.println("Test: dusuk hizda donecek");
  esc.writeMicroseconds(1100);
  delay(3000);
  esc.writeMicroseconds(1000);

  Serial.println("\n=== HAZIR ===");
  Serial.println("h=hizli (1800) | o=orta (1500) | y=yavas (1200) | s=dur");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'h')      { esc.writeMicroseconds(1800); Serial.println("Hizli"); }
    else if (c == 'o') { esc.writeMicroseconds(1500); Serial.println("Orta"); }
    else if (c == 'y') { esc.writeMicroseconds(1200); Serial.println("Yavas"); }
    else if (c == 's') { esc.writeMicroseconds(1000); Serial.println("Dur"); }
  }
}
