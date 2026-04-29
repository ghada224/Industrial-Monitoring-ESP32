#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// Industrial Monitoring: Vibration and Gas detection
#define VIBRATION_PIN 34
#define GAS_PIN 35
#define ALERT_LED 2

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* mqtt_server = "192.168.1.100"; // Grafana backend / MQTT Broker IP

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.println("Connecting to WiFi...");
  // WiFi.begin(ssid, password);
  // while (WiFi.status() != WL_CONNECTED) { delay(500); }
  Serial.println("WiFi connected (Mocked)");
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP32_IndustrialClient")) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(VIBRATION_PIN, INPUT);
  pinMode(GAS_PIN, INPUT);
  pinMode(ALERT_LED, OUTPUT);

  setup_wifi();
  // client.setServer(mqtt_server, 1883);
}

void loop() {
  // if (!client.connected()) { reconnect(); }
  // client.loop();

  // Read analog values simulating sensor data
  int vibration_level = analogRead(VIBRATION_PIN);
  int gas_level = analogRead(GAS_PIN);

  // Simple anomaly detection threshold
  if (vibration_level > 2000 || gas_level > 2000) {
    digitalWrite(ALERT_LED, HIGH);
    char msg[50];
    snprintf(msg, 50, "{\"alert\": true, \"vibration\": %d, \"gas\": %d}", vibration_level, gas_level);
    Serial.println(msg);
    // client.publish("factory/alerts", msg);
  } else {
    digitalWrite(ALERT_LED, LOW);
  }

  delay(2000); // Wait 2 seconds before next reading
}
