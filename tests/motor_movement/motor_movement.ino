/*
 * Hareket Pattern Testi — Sağ → Düz → Tam Sol → Düz
 * 
 * Belirli bir koreografide arabayı sürer; kalibrasyon için kullanılabilir.
 */

#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
}

void ileri()   { digitalWrite(IN1,HIGH);digitalWrite(IN2,LOW);digitalWrite(IN3,HIGH);digitalWrite(IN4,LOW); }
void sagaDon() { digitalWrite(IN1,LOW);digitalWrite(IN2,HIGH);digitalWrite(IN3,HIGH);digitalWrite(IN4,LOW); }
void solaDon() { digitalWrite(IN1,HIGH);digitalWrite(IN2,LOW);digitalWrite(IN3,LOW);digitalWrite(IN4,HIGH); }
void dur()     { digitalWrite(IN1,LOW);digitalWrite(IN2,LOW);digitalWrite(IN3,LOW);digitalWrite(IN4,LOW); }

void loop() {
  sagaDon(); delay(600);
  dur();     delay(300);
  ileri();   delay(2000);
  dur();     delay(300);
  solaDon(); delay(1200);   // ~180 derece
  dur();     delay(300);
  ileri();   delay(2000);
  dur();     delay(3000);   // bekle
}
