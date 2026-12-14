#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "iPhone";
const char* WIFI_PASS = "lanalana";

WebServer server(80);

void handleRoot() {
  server.send(200, "text/plain", "Bonjour depuis l'ESP32 !");
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  WiFi.setSleep(false);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.print("\nIP : ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
  Serial.println("Serveur HTTP demarre");
}

void loop() {
  server.handleClient();
}