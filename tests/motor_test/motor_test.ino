/*
 * L298N Motor Test — Basit ileri/geri/dön/dur dizisi
 * 
 * Bağlantılar:
 *   IN1 -> D1, IN2 -> D2 (sağ motor)
 *   IN3 -> D5, IN4 -> D6 (sol motor)
 *   ENA, ENB jumperla sabit HIGH
 *   L298N güç: 5-7.4V
 */

#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  Serial.begin(115200);
  Serial.println("Motor test basliyor...");
}

void ileri() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void geri() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void sagaDon() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void solaDon() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void dur() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void loop() {
  Serial.println("Ileri");  ileri();   delay(2000);
  Serial.println("Dur");    dur();     delay(500);
  Serial.println("Geri");   geri();    delay(2000);
  Serial.println("Dur");    dur();     delay(500);
  Serial.println("Sola");   solaDon(); delay(1000);
  Serial.println("Dur");    dur();     delay(500);
  Serial.println("Saga");   sagaDon(); delay(1000);
  Serial.println("Dur");    dur();     delay(2000);
}
