/*
 * Basket Robot — ESP-WROOM-32 Firmware
 * TOBB ETÜ Bitirme Projesi
 *
 * ESP32 bir WiFi Access Point açar, telefon bu ağa bağlanır ve
 * uygulama ws://192.168.4.1:81 adresinden WebSocket ile komut gönderir.
 *
 * Gerekli kütüphaneler (Arduino IDE > Kütüphane Yöneticisi):
 *   - "WebSockets" by Markus Sattler  (arduinoWebSockets)
 *   - "ArduinoJson" by Benoit Blanchon (v6+)
 *
 * Kart: "ESP32 Dev Module"
 *
 * Protokol (App -> Robot):
 *   {"cmd":"start"} {"cmd":"advance"} {"cmd":"shoot"}
 *   {"cmd":"stop"}  {"cmd":"finish"}  {"cmd":"goto","zone":"2pt"|"3pt"}
 *
 * Protokol (Robot -> App):
 *   {"type":"ack","cmd":"..."}
 *   {"type":"status","state":"...","zone":"...","battery":86,"message":"..."}
 */

#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

// ---------- WiFi Access Point ayarları ----------
const char* AP_SSID = "BasketRobot";
const char* AP_PASS = "robot1234";  // en az 8 karakter
WebSocketsServer webSocket = WebSocketsServer(81);

// ---------- Donanım pinleri (kendi devrenize göre düzenleyin) ----------
// Tahrik motorları (örnek: L298N)
const int PIN_LEFT_FWD  = 25;
const int PIN_LEFT_REV  = 26;
const int PIN_RIGHT_FWD = 32;
const int PIN_RIGHT_REV = 33;
// Flywheel (atış) motoru — ESC veya motor sürücü
const int PIN_FLYWHEEL  = 27;
// Topu besleme servosu/motoru (atış tetikleme)
const int PIN_FEEDER    = 14;
// Batarya ölçümü (opsiyonel, gerilim bölücü)
const int PIN_BATTERY   = 34;

// ---------- Durum ----------
String robotState = "idle";   // idle, moving, aiming, shooting, stopped, finished
String targetZone = "";       // "2pt" | "3pt" | ""
bool   flywheelOn = false;

// ============================================================
//  Donanım kontrol fonksiyonları — buraya kendi sürüş kodunuzu yazın
// ============================================================
void driveStop() {
  digitalWrite(PIN_LEFT_FWD, LOW);  digitalWrite(PIN_LEFT_REV, LOW);
  digitalWrite(PIN_RIGHT_FWD, LOW); digitalWrite(PIN_RIGHT_REV, LOW);
}

void driveForward() {
  digitalWrite(PIN_LEFT_FWD, HIGH);  digitalWrite(PIN_LEFT_REV, LOW);
  digitalWrite(PIN_RIGHT_FWD, HIGH); digitalWrite(PIN_RIGHT_REV, LOW);
}

void flywheelSet(bool on) {
  flywheelOn = on;
  digitalWrite(PIN_FLYWHEEL, on ? HIGH : LOW);
}

void feederPulse() {
  // Topu flywheel'e iter (basit dijital tetik; servo kullanıyorsanız uyarlayın).
  digitalWrite(PIN_FEEDER, HIGH);
  delay(300);
  digitalWrite(PIN_FEEDER, LOW);
}

int readBatteryPercent() {
  // Gerilim bölücü yoksa sabit dönebilir. ADC 0-4095.
  int raw = analogRead(PIN_BATTERY);
  int pct = map(raw, 0, 4095, 0, 100);
  if (pct < 0) pct = 0; if (pct > 100) pct = 100;
  return pct;
}

// ============================================================
//  İletişim yardımcıları
// ============================================================
void sendStatus(uint8_t num, const char* message = nullptr, bool broadcast = false) {
  StaticJsonDocument<256> doc;
  doc["type"] = "status";
  doc["state"] = robotState;
  if (targetZone.length()) doc["zone"] = targetZone;
  doc["battery"] = readBatteryPercent();
  if (message) doc["message"] = message;

  String out;
  serializeJson(doc, out);
  if (broadcast) webSocket.broadcastTXT(out);
  else           webSocket.sendTXT(num, out);
}

void sendAck(uint8_t num, const char* cmd) {
  StaticJsonDocument<96> doc;
  doc["type"] = "ack";
  doc["cmd"] = cmd;
  String out;
  serializeJson(doc, out);
  webSocket.sendTXT(num, out);
}

// ============================================================
//  Komut işleme
// ============================================================
void handleCommand(uint8_t num, const String& payload) {
  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.printf("JSON hata: %s\n", err.c_str());
    return;
  }

  const char* cmd = doc["cmd"] | "";
  if (strlen(cmd) == 0) return;

  sendAck(num, cmd);

  if (strcmp(cmd, "start") == 0) {
    robotState = "ready";
    driveStop();
    flywheelSet(false);
    sendStatus(num, "Robot baslatildi", true);

  } else if (strcmp(cmd, "advance") == 0) {
    robotState = "moving";
    driveForward();
    sendStatus(num, "Ilerliyor", true);

  } else if (strcmp(cmd, "shoot") == 0) {
    robotState = "shooting";
    flywheelSet(true);
    sendStatus(num, "Atis yapiliyor", true);
    delay(800);          // flywheel hızlansın
    feederPulse();       // topu gönder
    // Not: durdurana kadar flywheel açık kalır; isterseniz burada kapatın.

  } else if (strcmp(cmd, "stop") == 0) {
    robotState = "stopped";
    driveStop();
    flywheelSet(false);
    sendStatus(num, "Durduruldu", true);

  } else if (strcmp(cmd, "finish") == 0) {
    robotState = "finished";
    driveStop();
    flywheelSet(false);
    targetZone = "";
    sendStatus(num, "Gorev tamamlandi", true);

  } else if (strcmp(cmd, "goto") == 0) {
    const char* zone = doc["zone"] | "";
    targetZone = zone;
    robotState = "moving";
    // TODO: zone == "2pt" / "3pt" için konumlanma rutininizi çağırın.
    driveForward();
    sendStatus(num, "Hedef alana gidiliyor", true);

  } else {
    sendStatus(num, "Bilinmeyen komut", false);
  }

  Serial.printf("Komut: %s | state=%s zone=%s\n",
                cmd, robotState.c_str(), targetZone.c_str());
}

// ============================================================
//  WebSocket olayları
// ============================================================
void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED: {
      IPAddress ip = webSocket.remoteIP(num);
      Serial.printf("[%u] Baglandi: %d.%d.%d.%d\n", num, ip[0], ip[1], ip[2], ip[3]);
      sendStatus(num, "Baglanti kuruldu");
      break;
    }
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Baglanti koptu\n", num);
      break;
    case WStype_TEXT: {
      String msg = String((char*)payload).substring(0, length);
      Serial.printf("[%u] Mesaj: %s\n", num, msg.c_str());
      handleCommand(num, msg);
      break;
    }
    default:
      break;
  }
}

// ============================================================
void setup() {
  Serial.begin(115200);

  pinMode(PIN_LEFT_FWD, OUTPUT);  pinMode(PIN_LEFT_REV, OUTPUT);
  pinMode(PIN_RIGHT_FWD, OUTPUT); pinMode(PIN_RIGHT_REV, OUTPUT);
  pinMode(PIN_FLYWHEEL, OUTPUT);  pinMode(PIN_FEEDER, OUTPUT);
  driveStop();
  flywheelSet(false);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  IPAddress ip = WiFi.softAPIP();
  Serial.print("AP IP: "); Serial.println(ip);  // genelde 192.168.4.1

  webSocket.begin();
  webSocket.onEvent(onWsEvent);
  Serial.println("WebSocket server hazir: ws://192.168.4.1:81");
}

unsigned long lastBroadcast = 0;

void loop() {
  webSocket.loop();

  // Periyodik durum yayını (batarya vb. güncel kalsın).
  if (millis() - lastBroadcast > 3000) {
    lastBroadcast = millis();
    if (webSocket.connectedClients() > 0) {
      sendStatus(0, nullptr, true);
    }
  }
}
