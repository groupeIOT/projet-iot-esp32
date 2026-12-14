
#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "iPhone";
const char* WIFI_PASS = "lanalana";
const int PIN_LED = 4;

WebServer server(80);
bool ledOn = false;

void handleLed() {
  if (server.hasArg("state")) {
    ledOn = (server.arg("state") == "on");
    digitalWrite(PIN_LED, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? "LED allumee" : "LED eteinte");
  }
  server.send(200, "text/plain", ledOn ? "on" : "off");
}

// Nouvelle fonction : récupérer l'état de la LED
void handleLedStatus() {
  String status = ledOn ? "on" : "off";

  server.send(200, "application/json",
    "{\"led_status\":\"" + status + "\"}");
}

void handleInfo() {
  server.send(200, "application/json",
    "{\"routes\":{"
      "\"/led\":\"GET : etat de la LED (on/off)\","
      "\"/led?state=on|off\":\"GET : allume ou eteint la LED\","
      "\"/led/status\":\"GET : recupere l'etat actuel de la LED\""
    "}}");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  WiFi.setSleep(false);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.print("\nIP : ");
  Serial.println(WiFi.localIP());

  server.on("/led", handleLed);
  server.on("/led/status", handleLedStatus);
  server.on("/info", handleInfo);

  server.begin();
  Serial.println("Serveur HTTP demarre");
}

void loop() {
  server.handleClient();
}
