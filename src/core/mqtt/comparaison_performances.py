import asyncio
import time
import requests
import paho.mqtt.client as mqtt
from aiocoap import Context, Message, GET

ESP = "172.20.10.6"            # IP de l'ESP32 (moniteur serie)
BROKER = "broker.hivemq.com"
PREFIXE = "iot-esp32-lahna-imene/"
N = 20                          # nombre de requetes par mesure

# Estimation de l'energie a partir de l'etat de la carte (datasheet ESP32-S3)
TENSION = 3.3                   # V
I_ACTIF = 0.1                   # A, courant moyen quand le Wi-Fi est actif


def energie_mj(temps_s):
    return TENSION * I_ACTIF * temps_s * 1000


def mesure_http():
    debut = time.perf_counter()
    for _ in range(N):
        requests.get("http://" + ESP + "/led", timeout=5)
    return (time.perf_counter() - debut) / N


async def mesure_coap_async():
    ctx = await Context.create_client_context()
    debut = time.perf_counter()
    for _ in range(N):
        await ctx.request(Message(code=GET, uri="coap://" + ESP + "/led")).response
    duree = (time.perf_counter() - debut) / N
    await ctx.shutdown()
    return duree


def mesure_mqtt():
    recu = []

    def recevoir(client, userdata, msg):
        recu.append(time.perf_counter())

    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
    client.on_message = recevoir
    client.connect(BROKER, 1883)
    client.subscribe(PREFIXE + "led")
    client.loop_start()
    time.sleep(1)

    total = 0
    for _ in range(N):
        avant = len(recu)
        debut = time.perf_counter()
        client.publish(PREFIXE + "cmd", "etat")
        limite = time.perf_counter() + 5
        while len(recu) == avant and time.perf_counter() < limite:
            time.sleep(0.001)
        total += time.perf_counter() - debut

    client.loop_stop()
    client.disconnect()
    return total / N


# Mettre sur la carte : http_capteur.ino pour "http", coap.ino pour "coap", mqtt.ino pour "mqtt"
protocole = input("Protocole a mesurer (http / coap / mqtt) : ").strip().lower()

if protocole == "http":
    t = mesure_http()
elif protocole == "coap":
    t = asyncio.run(mesure_coap_async())
else:
    protocole = "mqtt"
    t = mesure_mqtt()

print(protocole.upper(), ":", round(t * 1000, 1), "ms par requete (moyenne sur", N, ") ;",
      round(energie_mj(t), 3), "mJ estimes")
