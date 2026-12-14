#include <WiFi.h>

const char* WIFI_SSID = "iPhone";
const char* WIFI_PASS = "lanalana";

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  WiFi.setSleep(false);
  Serial.print("Connexion au WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nConnecte ! IP : ");
  Serial.println(WiFi.localIP());
}

void loop() {}