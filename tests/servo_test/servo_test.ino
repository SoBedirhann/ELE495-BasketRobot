/*
 * MG90S Gate Servo Testi
 * 
 * Servo kapalı ve açık pozisyonları arasında salınım yapar.
 * Gate mekanizmasının açıları kalibre edilirken kullanılır.
 */

#include <Servo.h>

Servo gate;
#define GATE_PIN D4

#define KAPALI 10
#define ACIK   90

void setup() {
  Serial.begin(115200);
  gate.attach(GATE_PIN);
  gate.write(KAPALI);
  delay(1000);
  Serial.println("Servo test basliyor");
}

void loop() {
  Serial.println("Kapali");
  gate.write(KAPALI);
  delay(2000);

  Serial.println("Acik");
  gate.write(ACIK);
  delay(1000);
}
