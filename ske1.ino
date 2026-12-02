
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "test.mosquitto.org";
const int mqtt_port = 1883;

const char* mqtt_topic = "capstone/smartlight/ldr-482279";

#define LDR_PIN 34
#define LED_PIN 2

const int LIGHT_THRESHOLD = 2000;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;
const unsigned long publishInterval = 2000;

void setupWiFi() {
  Serial.print("Connecting to WiFi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");

    if (client.connect("ESP32-SmartLight-482279")) {
      Serial.println("Connected!");
    } else {
      Serial.print("Failed: ");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  setupWiFi();

  client.setServer(mqtt_server, mqtt_port);
  reconnectMQTT();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    setupWiFi();
  }

  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();

  unsigned long now = millis();

  if (now - lastPublish >= publishInterval) {
    lastPublish = now;

    int lightValue = analogRead(LDR_PIN);

    bool ledState = lightValue < LIGHT_THRESHOLD;

    digitalWrite(LED_PIN, ledState ? HIGH : LOW);

    char payload[100];

    snprintf(payload, sizeof(payload),
      "{\"light\":%d,\"led\":\"%s\"}",
      lightValue,
      ledState ? "ON" : "OFF"
    );

    if (client.publish(mqtt_topic, payload)) {
      Serial.print("MQTT Published: ");
      Serial.println(payload);
    } else {
      Serial.println("MQTT Publish Failed");
    }
  }
}
