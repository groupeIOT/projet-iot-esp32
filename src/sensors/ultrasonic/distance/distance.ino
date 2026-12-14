#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "iPhone";
const char* WIFI_PASS = "lanalana";

const int PIN_LED = 4;
const int PIN_TRIG = 5;
const int PIN_ECHO = 6;

WebServer server(80);
bool ledOn = false;


float lireDistance() {

  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duree = pulseIn(PIN_ECHO, HIGH, 30000);

  return duree * 0.0343 / 2;
}


void handleLed() {

  if (server.hasArg("state")) {

    ledOn = (server.arg("state") == "on");

    digitalWrite(PIN_LED, ledOn ? HIGH : LOW);

    Serial.println(ledOn ? "LED allumee" : "LED eteinte");
  }

  server.send(200, "text/plain", ledOn ? "on" : "off");
}


void handleDistance() {

  float d = lireDistance();

  Serial.print("Distance : ");
  Serial.print(d);
  Serial.println(" cm");

  String json = "{\"distance_cm\":";
  json += String(d, 1);
  json += "}";

  server.send(200, "application/json", json);
}


void handleRoutes() {

  String json = "{";
  json += "\"/led\":\"Consulter l'etat de la LED : GET /led\",";
  json += "\"/led?state=on\":\"Allumer la LED\",";
  json += "\"/led?state=off\":\"Eteindre la LED\",";
  json += "\"/distance\":\"Lire la distance du capteur ultrason HC-SR04 (cm)\",";
  json += "\"/info\":\"Informations sur l'ESP32\",";
  json += "\"/routes\":\"Lister les routes disponibles\"";
  json += "}";

  server.send(200, "application/json", json);
}


void handleInfo() {

  server.send(200, "application/json",
    "{\"device\":\"ESP32\","
    "\"protocol\":\"HTTP\","
    "\"port\":80,"
    "\"sensor\":\"HC-SR04\","
    "\"routes_endpoint\":\"/routes\"}");
}


void setup() {

  Serial.begin(115200);

  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  pinMode(PIN_TRIG, OUTPUT);
  digitalWrite(PIN_TRIG, LOW);
  pinMode(PIN_ECHO, INPUT);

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
  server.on("/distance", HTTP_GET, handleDistance);
  server.on("/routes", HTTP_GET, handleRoutes);
  server.on("/info", HTTP_GET, handleInfo);

  server.begin();

  Serial.println("Serveur HTTP demarre");
}


void loop() {

  server.handleClient();

}