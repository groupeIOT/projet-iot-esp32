#include <WiFi.h>
#include <WiFiUdp.h>
#include <coap-simple.h>

const char* WIFI_SSID = "iPhone";
const char* WIFI_PASS = "lanalana";

const int PIN_LED = 4;
const int PIN_TRIG = 5;
const int PIN_ECHO = 6;

WiFiUDP udp;
Coap coap(udp);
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


void repondre(CoapPacket &packet, IPAddress ip, int port, String msg) {
  coap.sendResponse(ip, port, packet.messageid, msg.c_str(), msg.length(),
                    COAP_CONTENT, COAP_TEXT_PLAIN, packet.token, packet.tokenlen);
}


void handleAllumer(CoapPacket &packet, IPAddress ip, int port) {
  ledOn = true;
  digitalWrite(PIN_LED, HIGH);
  Serial.println("LED allumee");
  repondre(packet, ip, port, "on");
}


void handleEteindre(CoapPacket &packet, IPAddress ip, int port) {
  ledOn = false;
  digitalWrite(PIN_LED, LOW);
  Serial.println("LED eteinte");
  repondre(packet, ip, port, "off");
}


void handleLed(CoapPacket &packet, IPAddress ip, int port) {
  repondre(packet, ip, port, ledOn ? "on" : "off");
}


void handleDistance(CoapPacket &packet, IPAddress ip, int port) {
  float d = lireDistance();
  Serial.print("Distance : ");
  Serial.print(d);
  Serial.println(" cm");
  repondre(packet, ip, port, "{\"distance_cm\":" + String(d, 1) + "}");
}


void handleRoutes(CoapPacket &packet, IPAddress ip, int port) {
  String json = "{";
  json += "\"led\":\"etat de la LED\",";
  json += "\"allumer\":\"allume la LED\",";
  json += "\"eteindre\":\"eteint la LED\",";
  json += "\"distance\":\"distance HC-SR04 en cm\",";
  json += "\"routes\":\"liste des ressources\"";
  json += "}";
  repondre(packet, ip, port, json);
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

  coap.server(handleLed, "led");
  coap.server(handleAllumer, "allumer");
  coap.server(handleEteindre, "eteindre");
  coap.server(handleDistance, "distance");
  coap.server(handleRoutes, "routes");
  coap.start();

  Serial.println("Serveur CoAP demarre (port UDP 5683)");
}


void loop() {
  coap.loop();
}
