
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


void handleRoutes() {

  String json = "{";
  json += "\"/led\":\"Consulter l'etat de la LED : GET /led\",";
  json += "\"/led?state=on\":\"Allumer la LED\",";
  json += "\"/led?state=off\":\"Eteindre la LED\",";
  json += "\"/routes\":\"Lister les routes disponibles\"";
  json += "}";

  server.send(200, "application/json", json);
}


void handleInfo() {

  server.send(200, "application/json",
    "{\"device\":\"ESP32\","
    "\"protocol\":\"HTTP\","
    "\"port\":80,"
    "\"routes_endpoint\":\"/routes\"}");
}

void setup() {

  Serial.begin(115200);

  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  WiFi.setSleep(false);

  Serial.print("Connexion au Wi-Fi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("IP : ");
  Serial.println(WiFi.localIP());

  
  server.on("/led", HTTP_GET, handleLed);
  server.on("/routes", HTTP_GET, handleRoutes);
  server.on("/info", HTTP_GET, handleInfo);

  
  server.begin();

  Serial.println("Serveur HTTP demarre");
}

void loop() {

  server.handleClient();

}
