# Projet IoT ESP32

Partie pratique du cours IoT sur une carte ESP32-S3.

| Partie | Contenu | Tag Git |
|---|---|---|
| 1 | LAN, serveur HTTP, requêtes manuelles, IA générative + MCP | `http` |
| 1bis | Capteur ultrason HC-SR04 | `capteur` (inclus dans `http`) |
| 2 | Passage au CoAP, comparaison énergie et transmissions | `coap` |
| 3 | Passage au MQTT, comparaison des performances | `mqtt` |

Un commit et un tag par étape, dans l'ordre :

| Tag | Commit |
|---|---|
| `wifi` | Étape 1 : connexion Wi-Fi de l'ESP32 (LAN) |
| `http-hello` | Étape 2 : premier serveur HTTP (route `/`) |
| `http-led` | Étape 3 : route `/led` pour allumer et éteindre la LED |
| `http-routes` | Étape 4 : routes `/routes` et `/info` |
| `capteur` | Étape 5 : capteur ultrason HC-SR04 et route `/distance` |
| `http` | Étape 6 : serveur MCP et pilotage de l'ESP32 par l'IA (fin partie 1) |
| `coap` | Partie 2 : serveur CoAP sur l'ESP32 et client Python |
| `mqtt` | Partie 3 : client MQTT sur l'ESP32 et client Python |
| `comparaison` | Comparaison des performances HTTP / CoAP / MQTT |

## Structure

```
src/
├── core/
│   ├── wifi/wifi.ino                        connexion au Wi-Fi
│   ├── http/
│   │   ├── http_hello/http_hello.ino        premier serveur HTTP
│   │   ├── http_led/http_led.ino            commande de la LED
│   │   ├── http_routes/http_routes.ino      routes /routes et /info
│   │   └── http_capteur/http_capteur.ino    LED + capteur ultrason
│   ├── coap/coap.ino                        serveur CoAP (partie 2)
│   ├── coap/client_coap.py                  client CoAP Python
│   ├── mqtt/mqtt.ino                        client MQTT ESP32 (partie 3)
│   ├── mqtt/client_mqtt.py                  client MQTT Python
│   └── mqtt/comparaison_performances.py     mesure HTTP / CoAP / MQTT
├── sensors/
│   └── ultrasonic/distance/distance.ino     capteur HC-SR04
├── ai/
│   ├── mcp/mcp_server.py                    serveur MCP
│   ├── mcp/manifest.json                    configuration Claude Desktop
│   ├── mcp/IOT.mcpb                         extension Claude Desktop
│   └── agents/
├── captures/                                captures d'écran des tests
├── readme.md
└── requirements.txt
```

## Matériel et câblage

| Composant | Broche ESP32-S3 |
|---|---|
| LED (+ résistance) | GPIO4 |
| HC-SR04 Vcc | 5V |
| HC-SR04 Trig | GPIO5 |
| HC-SR04 Echo | GPIO6 (via une résistance) |
| HC-SR04 Gnd | GND |

---

## Partie 1 : LAN + HTTP + IA générative + MCP

### 1. Mise en place du LAN

Fichier : `core/wifi/wifi.ino`

L'ESP32 se connecte au même réseau Wi-Fi que le PC (partage de connexion du
téléphone) et affiche son adresse IP dans le moniteur série (115200 bauds) :
`172.20.10.6`. Vérification depuis le PC : `ping 172.20.10.6`.

![Moniteur série : IP et serveur HTTP démarré](captures/1.png)

*Capture 1 : le moniteur série affiche l'adresse IP obtenue par l'ESP32
(`172.20.10.6`) et « Serveur HTTP demarre ». Les lignes « LED allumee » et
« LED eteinte » apparaissent quand on envoie les commandes depuis le PC.*

### 2. Serveur HTTP sur l'ESP32

Construit étape par étape :

| Étape | Fichier | Ajout |
|---|---|---|
| 1 | `http_hello` | route `/` : « Bonjour depuis l'ESP32 ! » |
| 2 | `http_led` | route `/led` : état, allumage et extinction de la LED |
| 3 | `http_routes` | routes `/routes` (liste des routes) et `/info` (carte) |
| 4 | `http_capteur` | route `/distance` (capteur ultrason) |

Routes du programme final (`http_capteur.ino`) :

| Route | Action |
|---|---|
| `/led` | état de la LED (`on` / `off`) |
| `/led?state=on` | allume la LED |
| `/led?state=off` | éteint la LED |
| `/distance` | distance mesurée par le capteur, en cm (JSON) |
| `/routes` | liste des routes disponibles |
| `/info` | informations sur la carte |

### 3. Requêtes HTTP manuelles

```
curl http://172.20.10.6/
curl http://172.20.10.6/info
curl http://172.20.10.6/led?state=on
curl http://172.20.10.6/led
curl http://172.20.10.6/led?state=off
curl http://172.20.10.6/distance
```

**Résultats :**

![curl /](captures/2.png)

*Capture 2 : `curl` sur la route `/` ; l'ESP32 répond « Bonjour depuis l'ESP32 ! »,
donc le serveur HTTP est bien joignable depuis le PC.*

![curl /led on et off](captures/3.png)

*Capture 3 : `/led?state=on` renvoie `on` et la LED s'allume ; la lecture de
l'état donne `{"led_status":"on"}`. Puis `/led?state=off` renvoie `off` et
l'état devient `{"led_status":"off"}`.*

(Capture faite avec une version intermédiaire où l'état se lisait sur `/led/status` ; dans le programme final, c'est `GET /led`.)

![curl /routes](captures/4.png)

*Capture 4 : `curl` sur `/routes` ; l'ESP32 renvoie en JSON chaque route avec
sa description (`/led`, `/led?state=on`, `/led?state=off`, `/routes`). C'est
cette liste que l'IA lit ensuite. La route `/distance` n'y est pas encore car
la capture a été faite avant l'ajout du capteur.*

![curl /info](captures/5.png)

*Capture 5 : `curl` sur `/info` ; l'ESP32 renvoie en JSON sa description :
`"device":"ESP32"`, `"protocol":"HTTP"`, `"port":80` et l'adresse de la liste
des routes (`"routes_endpoint":"/routes"`).*

### 4. Requêtes en langage naturel → IA générative → MCP

**Chaîne de fonctionnement :**

Requête en langage naturel → IA générative → MCP → serveur Python → ESP32

**Étape 1 – Configuration de l'ESP32**
- Configuration de la connexion Wi-Fi.
- Mise en place d'un serveur HTTP sur l'ESP32.
- Développement des routes HTTP permettant de contrôler la LED.
- Mise en place d'une route `/info` permettant de consulter les routes disponibles.

**Étape 2 – Développement du serveur MCP** (`ai/mcp/mcp_server.py`)
- Installation de Python et des dépendances : `pip install -r requirements.txt`
- Utilisation de FastMCP pour développer le serveur MCP en Python.
- Deux outils génériques :
  - `list_capabilities` : lit `/info` et `/routes`, donc l'IA découvre elle-même
    ce que la carte sait faire ;
  - `execute_command(route)` : appelle n'importe quelle route de l'ESP32
    (`/led?state=on`, `/led`, `/distance`...).
- Aucune commande n'est écrite en dur dans le serveur MCP : si on ajoute une
  route (un nouveau capteur) sur l'ESP32, l'IA peut l'utiliser sans modifier
  le code Python. C'est ce qui rend la solution flexible.
- L'adresse de l'ESP32 est donnée par la variable `ESP32_IP`.

**Étape 3 – Intégration avec l'IA générative**
- Configuration du serveur MCP dans Claude Desktop (`manifest.json`, `IOT.mcpb`).
- Mise à disposition des outils MCP auprès de l'IA générative.
- Interprétation des requêtes en langage naturel et sélection de l'outil correspondant.

**Étape 4 – Communication avec l'ESP32**
- Transmission de la commande depuis le serveur Python vers l'ESP32 par une requête HTTP.
- Exécution de l'action demandée par l'ESP32.
- Retour de la réponse à travers le serveur MCP jusqu'à Claude Desktop.

**Étape 5 – Tests et validation**
- « Allume la LED de mon ESP32. » → la LED s'allume.
- « Éteins la LED de mon ESP32. » → la LED s'éteint.
- « Affiche les fonctionnalités disponibles sur mon ESP32. » → liste des routes.
- Vérification de la communication entre les différentes couches.

![Claude Desktop allume et éteint la LED via le MCP](captures/6.png)

*Capture 6 : dans Claude Desktop, on écrit « Allume la LED de mon ESP32. » puis
« Éteins la LED de mon ESP32. ». Claude appelle l'outil MCP
`execute_command` (« led on », puis « led off »), le serveur Python envoie la
requête HTTP à l'ESP32, et la réponse `on` / `off` remonte jusqu'à Claude, qui
confirme en français.*

**Flexibilité**

Première version : le serveur MCP ne connaissait que la LED, avec une liste de
mots fixée (allume, éteins...). Version actuelle : l'IA lit `/routes` puis
appelle la route voulue, ce qui permet aussi de lire le capteur
(« Quelle distance mesure le capteur ? » → `/distance`).

![Claude Desktop lit la distance du capteur via le MCP](captures/12.png)

*Capture 12 : on demande deux fois « Quelle distance mesure le capteur ? ».
L'IA appelle la route `/distance` avec `execute_command` et répond 3,6 cm puis
8,2 cm : l'objet devant le capteur s'est éloigné entre les deux mesures. La
route du capteur n'est pas écrite dans le serveur MCP : l'IA l'a trouvée
elle-même dans `/routes`.*

---

## Partie 1bis : capteur ultrason HC-SR04

Fichiers : `sensors/ultrasonic/distance/distance.ino` (test seul) et
`core/http/http_capteur/http_capteur.ino` (route `/distance`).

Le capteur envoie un ultrason (Trig) qui rebondit sur l'objet placé devant lui.
L'ESP32 mesure la durée de l'écho (Echo) avec `pulseIn` :

distance (cm) = durée (µs) × 0,0343 / 2

(0,0343 cm/µs est la vitesse du son ; on divise par 2 car le son fait l'aller et
le retour.)

![curl /distance](captures/7.png)

*Capture 7 : trois `curl` sur `/distance` en éloignant l'objet placé devant le capteur ;
l'ESP32 renvoie en JSON 2,6 cm, puis 4,6 cm, puis 6,6 cm. La distance augmente
bien quand l'objet s'éloigne.*

---

## Partie 2 : CoAP

Fichiers : `core/coap/coap.ino` (serveur CoAP sur l'ESP32, port UDP 5683) et
`core/coap/client_coap.py` (client Python avec aiocoap).

Ressources : `led`, `allumer`, `eteindre`, `distance`, `routes`.

Test : `python core/coap/client_coap.py`

---

## Partie 3 : MQTT

Fichiers : `core/mqtt/mqtt.ino` (ESP32 client MQTT) et `core/mqtt/client_mqtt.py`
(client Python avec paho-mqtt).

Avec MQTT, l'ESP32 n'est plus un serveur : l'ESP32 et le PC se connectent tous
les deux à un broker (`broker.hivemq.com`, port 1883).

| Topic | Sens | Contenu |
|---|---|---|
| `iot-esp32-lahna-imene/cmd` | PC → ESP32 | `on`, `off`, `etat`, `distance` |
| `iot-esp32-lahna-imene/led` | ESP32 → PC | `on` / `off` |
| `iot-esp32-lahna-imene/distance` | ESP32 → PC | distance en cm (toutes les 5 s) |

Test : `python core/mqtt/client_mqtt.py`

![Client MQTT : commandes et réponses de l'ESP32](captures/8.png)

*Capture 8 : le client Python publie les commandes sur le topic `cmd` et
affiche les réponses de l'ESP32 reçues par le broker : `on` → `led -> on` ;
`etat` → `led -> on` ; `distance` → `{"distance_cm":17.0}` ; `off` →
`led -> off`. Les autres lignes `distance` (16,7 cm, 16,1 cm) sont les mesures
que l'ESP32 publie seul toutes les 5 s.*

## Comparaison des performances

Script : `core/mqtt/comparaison_performances.py` (20 requêtes, on choisit
`http`, `coap` ou `mqtt` ; il faut téléverser le bon programme sur l'ESP32 avant).

Estimation de l'énergie à partir de l'état de la carte (Wi-Fi actif ≈ 100 mA sous 3,3 V) :

E (mJ) = 3,3 V × 0,1 A × temps (s) × 1000

| Protocole | Transport | En-tête | Temps moyen (ms) | Énergie (mJ) |
|---|---|---|---|---|
| HTTP | TCP | lourd (texte) | 79,3 | 26,2 |
| CoAP | UDP | 4 octets | 39,7 | 13,1 |
| MQTT | TCP (connexion gardée ouverte) | 2 octets | 114,7 | 37,8 |

**Mesures :**

![Mesure HTTP](captures/11.png)

*Capture 11 : le script de comparaison lancé en mode `http` : moyenne sur 20
requêtes de 79,3 ms par requête, soit 26,183 mJ estimés.*

![Mesure CoAP](captures/10.png)

*Capture 10 : le même script en mode `coap` : 39,7 ms par requête, soit
13,105 mJ estimés.*

![Mesure MQTT](captures/9.png)

*Capture 9 : le même script en mode `mqtt` : 114,7 ms par requête, soit
37,837 mJ estimés.*

Résultats (20 requêtes, ESP32 et PC sur le même partage de connexion) :

- **CoAP est le plus rapide et le plus économe** (39,7 ms, 13,1 mJ) : UDP, pas
  d'établissement de connexion, en-tête de 4 octets.
- **HTTP prend 2 fois plus de temps et d'énergie** (79,3 ms, 26,2 mJ) : TCP et
  en-têtes texte à chaque requête.
- **MQTT est le plus lent pour une requête/réponse** (114,7 ms, 37,8 mJ) : le
  message fait PC → broker (Internet) → ESP32 → broker → PC. Le broker public
  `broker.hivemq.com` est sur Internet, donc l'aller-retour est plus long.
  Mais MQTT est le plus adapté pour envoyer des mesures régulièrement
  (l'ESP32 publie la distance toutes les 5 s sans qu'on la demande, connexion
  gardée ouverte, plusieurs clients peuvent s'abonner). Avec un broker local
  (Mosquitto sur le PC), le temps serait plus court.

Remarque : l'énergie est une estimation (Wi-Fi actif ≈ 100 mA), proportionnelle
au temps de communication.
