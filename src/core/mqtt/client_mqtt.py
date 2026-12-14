import time
import paho.mqtt.client as mqtt

BROKER = "broker.hivemq.com"
PREFIXE = "iot-esp32-lahna-imene/"


def recevoir(client, userdata, msg):
    print(msg.topic, "->", msg.payload.decode())


client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.on_message = recevoir
client.connect(BROKER, 1883)
client.subscribe(PREFIXE + "led")
client.subscribe(PREFIXE + "distance")
client.loop_start()
time.sleep(1)

print("Envoi : on")
client.publish(PREFIXE + "cmd", "on")
time.sleep(2)

print("Envoi : etat")
client.publish(PREFIXE + "cmd", "etat")
time.sleep(2)

print("Envoi : distance")
client.publish(PREFIXE + "cmd", "distance")
time.sleep(2)

print("Envoi : off")
client.publish(PREFIXE + "cmd", "off")
time.sleep(2)

client.loop_stop()
client.disconnect()
