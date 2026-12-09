#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ======================================
// 1. CONFIGURATION DES COMPOSANTS
// ======================================

#define DHT_PIN 4
#define DHT_TYPE DHT22

#define LED_ROUGE 2
#define LED_VERTE 18
#define BOUTON 19

#define SEUIL_ALERTE 30.0

DHT dht(DHT_PIN, DHT_TYPE);

// ======================================
// 2. CONFIGURATION WI-FI ET MQTT
// ======================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC =
  "iotmonitor/ghita-jebbari/temperature";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ======================================
// 3. VARIABLES DE FONCTIONNEMENT
// ======================================

bool modeTest = false;
bool ancienBouton = HIGH;

unsigned long derniereMesure = 0;
unsigned long dernierAppui = 0;

const unsigned long INTERVALLE = 2000;

// ======================================
// 4. CONNEXION WI-FI
// ======================================

void connecterWiFi() {

  Serial.print("Connexion Wi-Fi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connecté");

  Serial.print("Adresse IP : ");
  Serial.println(WiFi.localIP());
}

// ======================================
// 5. CONNEXION MQTT
// ======================================

void connecterMQTT() {

  while (!mqtt.connected()) {

    Serial.println("Connexion MQTT...");

    String clientId = "esp32-gj-" +
                      String(random(0, 999999));

    if (mqtt.connect(clientId.c_str())) {

      Serial.println("MQTT connecté");

    } else {

      Serial.print("Erreur MQTT : ");
      Serial.println(mqtt.state());

      delay(2000);
    }
  }
}

// ======================================
// 6. INITIALISATION
// ======================================

void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(LED_ROUGE, OUTPUT);
  pinMode(LED_VERTE, OUTPUT);

  pinMode(BOUTON, INPUT_PULLUP);

  digitalWrite(LED_ROUGE, LOW);
  digitalWrite(LED_VERTE, LOW);

  connecterWiFi();

  mqtt.setServer(MQTT_BROKER, MQTT_PORT);

  connecterMQTT();

  Serial.println("Station IoT prête");
}

// ======================================
// 7. PROGRAMME PRINCIPAL
// ======================================

void loop() {

  // Maintenir les connexions réseau
  if (WiFi.status() != WL_CONNECTED) {
    connecterWiFi();
  }

  if (!mqtt.connected()) {
    connecterMQTT();
  }

  mqtt.loop();

  // ------------------------------------
  // 7.1 Gestion du bouton poussoir
  // ------------------------------------

  bool etatBouton = digitalRead(BOUTON);

  if (ancienBouton == HIGH &&
      etatBouton == LOW &&
      millis() - dernierAppui >= 200) {

    modeTest = !modeTest;

    dernierAppui = millis();

    if (modeTest) {
      Serial.println("Mode TEST activé");
    } else {
      Serial.println("Mode NORMAL activé");
    }
  }

  ancienBouton = etatBouton;

  // ------------------------------------
  // 7.2 Mesure toutes les 2 secondes
  // ------------------------------------

  if (millis() - derniereMesure >= INTERVALLE) {

    derniereMesure = millis();

    float temperature = dht.readTemperature();
    float humidite = dht.readHumidity();

    // Vérifier les mesures
    if (isnan(temperature) || isnan(humidite)) {

      Serial.println("Erreur de lecture DHT22");

      digitalWrite(LED_ROUGE, LOW);
      digitalWrite(LED_VERTE, LOW);

      return;
    }

    // Simuler une température élevée
    if (modeTest) {
      temperature = 35.0;
    }

    // ----------------------------------
    // 7.3 Détection d'une alerte
    // ----------------------------------

    bool alerte = temperature > SEUIL_ALERTE;

    if (alerte) {

      digitalWrite(LED_ROUGE, HIGH);
      digitalWrite(LED_VERTE, LOW);

      Serial.println("ALERTE : température élevée !");

    } else if (temperature >= 20.0) {

      digitalWrite(LED_VERTE, HIGH);
      digitalWrite(LED_ROUGE, LOW);

      Serial.println("Température normale");

    } else {

      digitalWrite(LED_VERTE, LOW);
      digitalWrite(LED_ROUGE, LOW);

      Serial.println("Température inférieure à 20 °C");
    }

    // ----------------------------------
    // 7.4 Affichage des mesures
    // ----------------------------------

    Serial.print("Température : ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidité : ");
    Serial.print(humidite);
    Serial.println(" %");

    // ----------------------------------
    // 7.5 Construction du message JSON
    // ----------------------------------

    String message = "{\"deviceId\":\"esp32-labo-01\"";

    message += ",\"temperature\":";
    message += String(temperature, 2);

    message += ",\"unit\":\"C\"";

    message += ",\"alert\":";
    message += (alerte ? "true" : "false");

    message += "}";

    // ----------------------------------
    // 7.6 Publication MQTT
    // ----------------------------------

    if (mqtt.publish(MQTT_TOPIC, message.c_str())) {

      Serial.print("Publié sur : ");
      Serial.println(MQTT_TOPIC);

      Serial.println(message);

    } else {

      Serial.println("Échec de publication");
    }

    Serial.println("----------------------");
  }

  delay(10);
}