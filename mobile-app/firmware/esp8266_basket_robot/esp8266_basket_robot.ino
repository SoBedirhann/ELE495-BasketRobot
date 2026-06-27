/*
 * Basket Robot — ESP8266 Firmware
 * TOBB ETÜ Bitirme Projesi
 *
 * Gerekli kütüphaneler:
 *   - "WebSockets" by Markus Sattler
 *   - "ArduinoJson" by Benoit Blanchon (v6+)
 *
 * Kart: NodeMCU 1.0 (ESP-12E Module)
 */

#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>

// Motor Pinleri (L298N)
#define IN1 D1  // GPIO5
#define IN2 D2  // GPIO4
#define IN3 D5  // GPIO14
#define IN4 D6  // GPIO12
#define ENA D7  // GPIO13 (PWM)
#define ENB D8  // GPIO15 (PWM)

int motorSpeed = 600;

const char* AP_SSID = "Robot13";
const char* AP_PASS = "robot1234";

WebSocketsServer webSocket = WebSocketsServer(81);

String currentState = "idle";
String currentZone = "";

// JSON gönderim buffer'ı (heap parçalanmasını önler)
char jsonBuf[256];

// ============================================================
//  Motor kontrol
// ============================================================
void motorSetup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  dur();
}

void ileri() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

void geri() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

void solaDon() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

void sagaDon() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

void dur() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ============================================================
//  Tek mesajda ack + status gönder (iki ayrı mesaj ESP8266'yı kilitliyordu)
// ============================================================
void sendResponse(uint8_t clientId, const char* ackCmd, const char* message) {
  StaticJsonDocument<256> doc;
  doc["type"] = "status";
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
  doc["type"] = "status";
  doc["state"] = currentState;
  if (currentZone.length()) doc["zone"] = currentZone;
  doc["battery"] = 85;

  size_t len = serializeJson(doc, jsonBuf, sizeof(jsonBuf));
  webSocket.broadcastTXT(jsonBuf, len);
  yield();
}

// ============================================================
//  Komut işleme
// ============================================================
void handleCommand(uint8_t clientId, uint8_t* payload, size_t length) {
  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, payload, length);
  if (err) {
    Serial.printf("JSON hata: %s\n", err.c_str());
    return;
  }

  const char* cmd = doc["cmd"] | "";
  if (strlen(cmd) == 0) return;

  Serial.printf("<- Komut: %s\n", cmd);

  if (strcmp(cmd, "start") == 0) {
    currentState = "ready";
    dur();
    sendResponse(clientId, cmd, "Robot hazir");

  } else if (strcmp(cmd, "advance") == 0) {
    currentState = "moving";
    ileri();
    sendResponse(clientId, cmd, "Ilerliyor");

  } else if (strcmp(cmd, "shoot") == 0) {
    currentState = "shooting";
    sendResponse(clientId, cmd, "Atis yapiliyor");
    // TODO: flywheel kodu

  } else if (strcmp(cmd, "stop") == 0) {
    currentState = "stopped";
    dur();
    sendResponse(clientId, cmd, "Durduruldu");

  } else if (strcmp(cmd, "finish") == 0) {
    currentState = "finished";
    dur();
    currentZone = "";
    sendResponse(clientId, cmd, "Gorev tamamlandi");

  } else if (strcmp(cmd, "goto") == 0) {
    const char* zone = doc["zone"] | "";
    currentZone = zone;
    currentState = "moving";
    ileri();
    sendResponse(clientId, cmd, "Hedefe gidiyor");

  } else {
    sendResponse(clientId, cmd, "Bilinmeyen komut");
  }
}

// ============================================================
//  WebSocket olayları
// ============================================================
void onEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED:
      Serial.printf("[%u] Baglandi\n", num);
      currentState = "idle";
      sendResponse(num, nullptr, "Baglanti kuruldu");
      break;
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Koptu\n", num);
      dur();
      break;
    case WStype_TEXT:
      handleCommand(num, payload, length);
      break;
    case WStype_PING:
      Serial.printf("[%u] Ping\n", num);
      break;
    case WStype_PONG:
      break;
    default:
      break;
  }
}

// ============================================================
void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\n=== Basket Robot ===");

  motorSetup();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("AP: "); Serial.println(AP_SSID);
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  webSocket.begin();
  webSocket.onEvent(onEvent);
  // Ping/pong ile bağlantıyı canlı tut (15sn aralık, 3sn timeout, 2 deneme)
  webSocket.enableHeartbeat(15000, 3000, 2);

  Serial.println("WebSocket hazir port 81");
  Serial.println("Komut bekleniyor...");
}

unsigned long lastBroadcast = 0;
unsigned long lastWifiCheck = 0;

void loop() {
  webSocket.loop();
  yield();

  // Motor gürültüsü WiFi AP'yi düşürebilir — kontrol et ve kurtlar
  if (millis() - lastWifiCheck > 2000) {
    lastWifiCheck = millis();
    if (WiFi.getMode() != WIFI_AP) {
      Serial.println("!!! WiFi AP dustu, yeniden baslatiliyor...");
      WiFi.mode(WIFI_AP);
      WiFi.softAP(AP_SSID, AP_PASS);
      delay(100);
      webSocket.begin();
      webSocket.onEvent(onEvent);
      webSocket.enableHeartbeat(15000, 3000, 2);
      Serial.println("WiFi AP yeniden basladi");
    }
  }

  if (millis() - lastBroadcast > 5000) {
    lastBroadcast = millis();
    if (webSocket.connectedClients() > 0) {
      sendStatusOnly();
    }
  }
}
