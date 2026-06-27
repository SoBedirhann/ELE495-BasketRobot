/*
 * WebSocket Bağlantı Testi
 * 
 * Robot13 AP'sini yayınlar, ws://192.168.4.1:81 üzerinden istemci kabul eder.
 * Gelen mesajları Serial Monitor'a basar, "echo" geri gönderir.
 * Mobil arayüz bağlantısı sınanırken kullanılır.
 */

#include <ESP8266WiFi.h>
#include <WebSocketsServer.h>

const char* AP_SSID = "Robot13";
const char* AP_PASS = "robot1234";

WebSocketsServer webSocket = WebSocketsServer(81);

void onEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED:
      Serial.printf("[%u] Baglandi\n", num);
      webSocket.sendTXT(num, "{\"type\":\"status\",\"message\":\"Baglanti kuruldu\"}");
      break;
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Koptu\n", num);
      break;
    case WStype_TEXT:
      Serial.printf("[%u] Mesaj: %s\n", num, payload);
      // Echo back
      String echo = "{\"type\":\"echo\",\"data\":\"";
      echo += (char*)payload;
      echo += "\"}";
      webSocket.sendTXT(num, echo);
      break;
    default: break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("AP IP: "); Serial.println(WiFi.softAPIP());

  webSocket.begin();
  webSocket.onEvent(onEvent);
  Serial.println("WebSocket hazir port 81");
}

void loop() {
  webSocket.loop();
}
