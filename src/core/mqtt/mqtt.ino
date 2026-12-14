#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "iPhone";
const char* WIFI_PASS = "lanalana";

const char* BROKER = "broker.hivemq.com";   
const int BROKER_PORT = 1883;

const int PIN_LED = 4;
const int PIN_TRIG = 5;
const int PIN_ECHO = 6;


const char* TOPIC_CMD      = "iot-esp32-lahna-imene/cmd";
const char* TOPIC_LED      = "iot-esp32-lahna-imene/led";
const char* TOPIC_DISTANCE = "iot-esp32-lahna-imene/distance";

WiFiClient wifiClient;
PubSubClient client(wifiClient);
bool ledOn = false;
unsigned long dernierEnvoi = 0;


float lireDistance() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long duree = pulseIn(PIN_ECHO, HIGH, 30000);
  return duree * 0.0343 / 2;
}


void publierEtat() {
  client.publish(TOPIC_LED, ledOn ? "on" : "off");
}


void publierDistance() {
  float d = lireDistance();
  Serial.print("Distance : ");
  Serial.print(d);
  Serial.println(" cm");
  String json = "{\"distance_cm\":" + String(d, 1) + "}";
  client.publish(TOPIC_DISTANCE, json.c_str());
}


void recevoir(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  if (msg == "on") {
    ledOn = true;
    digitalWrite(PIN_LED, HIGH);
    Serial.println("LED allumee");
    publierEtat();
  } else if (msg == "off") {
    ledOn = false;
    digitalWrite(PIN_LED, LOW);
    Serial.println("LED eteinte");
    publierEtat();
  } else if (msg == "etat") {
    publierEtat();
  } else if (msg == "distance") {
    publierDistance();
  }
}


void connecterBroker() {
  while (!client.connected()) {
    Serial.print("Connexion au broker MQTT...");
    String id = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (client.connect(id.c_str())) {
      Serial.println(" OK");
      client.subscribe(TOPIC_CMD);
    } else {
      Serial.println(" echec, nouvel essai dans 2 s");
      delay(2000);
    }
  }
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

  client.setServer(BROKER, BROKER_PORT);
  client.setCallback(recevoir);

  Serial.println("Client MQTT pret");
}


void loop() {
  if (!client.connected()) {
    connecterBroker();
  }
  client.loop();

  if (millis() - dernierEnvoi > 5000) {
    dernierEnvoi = millis();
    publierDistance();
  }
}
