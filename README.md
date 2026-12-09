# Station IoT de surveillance de température — ESP32

## Présentation du projet

Ce projet consiste à concevoir et simuler une station IoT de surveillance de température et d'humidité à l'aide d'un microcontrôleur ESP32, d'un capteur DHT22 et du protocole MQTT.

Il a été réalisé dans le cadre du TP2 consacré à Wokwi et à l'ESP32.

## Fonctionnalités

- Acquisition de la température et de l'humidité toutes les deux secondes.
- Affichage des mesures dans le moniteur série.
- Activation de la LED verte entre 20 et 30 °C.
- Activation de la LED rouge au-delà de 30 °C.
- Détection et affichage des alertes.
- Basculement entre le mode normal et le mode test par bouton poussoir.
- Connexion Wi-Fi et publication MQTT.
- Réception des messages JSON dans HiveMQ WebSocket Client.

## Technologies utilisées

- ESP32
- Wokwi
- Arduino / C++
- DHT22
- Wi-Fi
- MQTT
- HiveMQ
- JSON

## Architecture du système

DHT22 → ESP32 → Wi-Fi / MQTT → Broker HiveMQ → Client Web MQTT

L'ESP32 assure l'acquisition des données, leur traitement, la gestion des alertes lumineuses et la publication des messages MQTT.

## Configuration matérielle

| Composant | Broche ESP32 |
|---|---|
| DHT22 DATA | GPIO 4 |
| LED rouge | GPIO 2 |
| LED verte | GPIO 18 |
| Bouton poussoir | GPIO 19 |
| Alimentation DHT22 | 3V3 |
| Masse commune | GND |

## Configuration MQTT

- Broker : broker.hivemq.com
- Port MQTT : 1883
- Port WebSocket sécurisé : 8884
- Topic : iotmonitor/ghita-jebbari/temperature
- QoS : 0

Le broker public est utilisé uniquement pour des données simulées à des fins pédagogiques.

## Résultats des tests

| Scénario | Température | LED | Alerte |
|---|---:|---|---|
| Mode normal | 24,6 °C | Verte | false |
| Température élevée | 36,3 °C | Rouge | true |
| Mode test | 35 °C | Rouge | true |

La réception des messages MQTT a été validée dans HiveMQ en mode normal et en mode alerte.

## Structure du dépôt

- `sketch.ino` : programme principal.
- `diagram.json` : circuit électronique et câblage.
- `libraries.txt` : bibliothèques nécessaires.
- `README.md` : documentation du projet.

## Simulation

[Accéder au projet Wokwi](https://wokwi.com/projects/482973945057240065)

## Auteur

**Ghita Jebbari**

Élève-ingénieure en Génie des Systèmes Réseaux — ENSA Tanger.
