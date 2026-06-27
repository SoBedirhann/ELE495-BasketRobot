/*
 * ELE 495 Bitirme Tasarım Projesi - Grup 13
 * Otonom Pinpon Topu Atan Robot — Ana Firmware
 *
 * Donanım: ESP8266 NodeMCU
 * Kütüphaneler:
 *   - WebSockets by Markus Sattler
 *   - ArduinoJson by Benoit Blanchon (v6+)
 *   - Servo (built-in)
 *
 * Mobil arayüz: Robot13 WiFi AP'sine bağlanır, ws://192.168.4.1:81
 */

#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <Servo.h>

// ── Hareket Motorları (L298N) ──────────────────────────────
#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6

// ── Flywheel ESC (paralel bağlı 2 ESC, tek pin) ────────────
#define ESC_PIN    D7
#define ESC_OFFSET 70

// ── Gate Servo ─────────────────────────────────────────────
#define GATE_PIN    D4
#define GATE_KAPALI 10
#define GATE_ACIK   90

// ── Otonom Görev Süreleri (ms) ─────────────────────────────
#define SURE_3PT_ILERI    1500
#define SURE_DON_3PT       600
#define SURE_3PT_2PT_GEC  1200
#define SURE_DON_2PT       600
#define SURE_2PT_GERI      800
#define SURE_FLYWHEEL     2500
#define SURE_GATE_ACIK     800
#define SURE_GATE_KAPAT    300

// ── FSM Durumları ──────────────────────────────────────────
enum GorevDurumu {
  BOSTA,
  G3_ILERI, G3_DON, G3_FLYWHEEL, G3_GATE_AC, G3_GATE_KAPAT,
  G2_DON1, G2_ILERI, G2_DON2, G2_GERI, G2_FLYWHEEL, G2_GATE_AC, G2_GATE_KAPAT,
  TAMAMLANDI
};

Servo esc;
Servo gate;
int flywheelHiz = 1600;

const char* AP_SSID = "Robot13";
const char* AP_PASS = "robot1234";

WebSocketsServer webSocket = WebSocketsServer(81);
String currentState = "idle";
String currentZone  = "";
char   jsonBuf[256];

GorevDurumu gorevDurumu = BOSTA;
unsigned long fazBaslangic = 0;
bool gorevAktif = false;

// ══════════════════════════════════════════════════════════
//  MOTOR
// ══════════════════════════════════════════════════════════
void motorSetup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  dur();
}

void ileri()   { digitalWrite(IN1,HIGH);digitalWrite(IN2,LOW);digitalWrite(IN3,HIGH);digitalWrite(IN4,LOW); }
void geri()    { digitalWrite(IN1,LOW);digitalWrite(IN2,HIGH);digitalWrite(IN3,LOW);digitalWrite(IN4,HIGH); }
void solaDon() { digitalWrite(IN1,LOW);digitalWrite(IN2,HIGH);digitalWrite(IN3,HIGH);digitalWrite(IN4,LOW); }
void sagaDon() { digitalWrite(IN1,HIGH);digitalWrite(IN2,LOW);digitalWrite(IN3,LOW);digitalWrite(IN4,HIGH); }
void dur()     { digitalWrite(IN1,LOW);digitalWrite(IN2,LOW);digitalWrite(IN3,LOW);digitalWrite(IN4,LOW); }

// ══════════════════════════════════════════════════════════
//  FLYWHEEL & GATE
// ══════════════════════════════════════════════════════════
void flywheelSetup() {
  esc.attach(ESC_PIN, 1000, 2000);
  delay(1000);
  esc.writeMicroseconds(1000);
}

void flywheelCalistir() { esc.writeMicroseconds(flywheelHiz + ESC_OFFSET); }
void flywheelDur()      { esc.writeMicroseconds(1000); }

void gateSetup()  { gate.attach(GATE_PIN); gate.write(GATE_KAPALI); }
void gateAc()     { gate.write(GATE_ACIK); }
void gateKapat()  { gate.write(GATE_KAPALI); }

// ══════════════════════════════════════════════════════════
//  JSON
// ══════════════════════════════════════════════════════════
void sendResponse(uint8_t clientId, const char* ackCmd, const char* message) {
  StaticJsonDocument<256> doc;
  doc["type"]  = "status";
  doc["state"] = currentState;
  if (ackCmd) doc["ack"] = ackCmd;
  if (currentZone.length()) doc["zone"] = currentZone;
  doc["battery"] = 85;
  if (message) doc["message"] = message;
  size_t len = serializeJson(doc, jsonBuf, sizeof(jsonBuf));
  webSocket.broadcastTXT(jsonBuf, len);
  yield();
  Serial.printf("-> %s\n", jsonBuf);
}

void sendStatusOnly() {
  StaticJsonDocument<192> doc;
  doc["type"]  = "status";
  doc["state"] = currentState;
  if (currentZone.length()) doc["zone"] = currentZone;
  doc["battery"] = 85;
  size_t len = serializeJson(doc, jsonBuf, sizeof(jsonBuf));
  webSocket.broadcastTXT(jsonBuf, len);
  yield();
}

// ══════════════════════════════════════════════════════════
//  FSM
// ══════════════════════════════════════════════════════════
void gecis(GorevDurumu yeniDurum) {
  gorevDurumu  = yeniDurum;
  fazBaslangic = millis();
}

void gorevGuncelle() {
  if (!gorevAktif) return;
  unsigned long gecen = millis() - fazBaslangic;

  switch (gorevDurumu) {
    case G3_ILERI:
      if (gecen >= SURE_3PT_ILERI) { dur(); gecis(G3_DON); }
      break;
    case G3_DON:
      if (gecen >= SURE_DON_3PT) {
        dur(); currentState = "shooting";
        flywheelCalistir(); gecis(G3_FLYWHEEL); sendStatusOnly();
      }
      break;
    case G3_FLYWHEEL:
      if (gecen >= SURE_FLYWHEEL) { gateAc(); gecis(G3_GATE_AC); }
      break;
    case G3_GATE_AC:
      if (gecen >= SURE_GATE_ACIK) { gateKapat(); gecis(G3_GATE_KAPAT); }
      break;
    case G3_GATE_KAPAT:
      if (gecen >= SURE_GATE_KAPAT) {
        flywheelDur();
        currentZone = "2pt"; currentState = "moving";
        sagaDon(); gecis(G2_DON1); sendStatusOnly();
      }
      break;
    case G2_DON1:
      if (gecen >= SURE_DON_2PT) { dur(); ileri(); gecis(G2_ILERI); }
      break;
    case G2_ILERI:
      if (gecen >= SURE_3PT_2PT_GEC) { dur(); solaDon(); gecis(G2_DON2); }
      break;
    case G2_DON2:
      if (gecen >= SURE_DON_2PT) { dur(); geri(); gecis(G2_GERI); }
      break;
    case G2_GERI:
      if (gecen >= SURE_2PT_GERI) {
        dur(); currentState = "shooting";
        flywheelCalistir(); gecis(G2_FLYWHEEL); sendStatusOnly();
      }
      break;
    case G2_FLYWHEEL:
      if (gecen >= SURE_FLYWHEEL) { gateAc(); gecis(G2_GATE_AC); }
      break;
    case G2_GATE_AC:
      if (gecen >= SURE_GATE_ACIK) { gateKapat(); gecis(G2_GATE_KAPAT); }
      break;
    case G2_GATE_KAPAT:
      if (gecen >= SURE_GATE_KAPAT) {
        flywheelDur();
        currentState = "finished"; currentZone = "";
        gorevAktif = false; gorevDurumu = TAMAMLANDI;
        sendStatusOnly();
        Serial.println("Gorev tamamlandi!");
      }
      break;
    default: break;
  }
}

// ══════════════════════════════════════════════════════════
//  KOMUT
// ══════════════════════════════════════════════════════════
void handleCommand(uint8_t clientId, uint8_t* payload, size_t length) {
  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, payload, length);
  if (err) return;

  const char* cmd = doc["cmd"] | "";
  if (strlen(cmd) == 0) return;
  Serial.printf("<- Komut: %s\n", cmd);

  if (strcmp(cmd, "start") == 0) {
    currentState = "moving"; currentZone = "3pt";
    gorevAktif = true; ileri(); gecis(G3_ILERI);
    sendResponse(clientId, cmd, "Otonom gorev basladi");
  } else if (strcmp(cmd, "stop") == 0) {
    gorevAktif = false; gorevDurumu = BOSTA;
    currentState = "stopped";
    dur(); flywheelDur(); gateKapat();
    sendResponse(clientId, cmd, "Durduruldu");
  } else if (strcmp(cmd, "advance") == 0) {
    currentState = "moving"; ileri();
    sendResponse(clientId, cmd, "Ilerliyor");
  } else if (strcmp(cmd, "shoot") == 0) {
    currentState = "shooting";
    sendResponse(clientId, cmd, "Manuel atis");
    flywheelCalistir();
    delay(SURE_FLYWHEEL);
    gateAc(); delay(SURE_GATE_ACIK);
    gateKapat(); delay(SURE_GATE_KAPAT);
    flywheelDur();
    currentState = "ready";
    sendStatusOnly();
  } else if (strcmp(cmd, "finish") == 0) {
    gorevAktif = false; gorevDurumu = BOSTA;
    currentState = "finished";
    dur(); flywheelDur(); gateKapat();
    currentZone = "";
    sendResponse(clientId, cmd, "Gorev tamamlandi");
  } else if (strcmp(cmd, "goto") == 0) {
    const char* zone = doc["zone"] | "";
    currentZone = zone; currentState = "moving";
    ileri();
    sendResponse(clientId, cmd, "Hedefe gidiyor");
  }
}

void onEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED:
      Serial.printf("[%u] Baglandi\n", num);
      currentState = "idle";
      sendResponse(num, nullptr, "Baglanti kuruldu");
      break;
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Koptu\n", num);
      dur(); flywheelDur(); gateKapat();
      gorevAktif = false; gorevDurumu = BOSTA;
      break;
    case WStype_TEXT:
      handleCommand(num, payload, length);
      break;
    default: break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\n=== Basket Robot ===");

  motorSetup();
  flywheelSetup();
  gateSetup();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("AP: "); Serial.println(AP_SSID);
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  webSocket.begin();
  webSocket.onEvent(onEvent);
  webSocket.enableHeartbeat(15000, 3000, 2);

  Serial.println("WebSocket hazir port 81");
}

unsigned long lastBroadcast = 0;

void loop() {
  webSocket.loop();
  gorevGuncelle();
  yield();

  if (millis() - lastBroadcast > 5000) {
    lastBroadcast = millis();
    if (webSocket.connectedClients() > 0) sendStatusOnly();
  }
}
