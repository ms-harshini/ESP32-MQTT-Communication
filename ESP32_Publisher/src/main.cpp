
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi credentials
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT Broker
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

// Use a unique topic for this project
const char* mqtt_topic = "esp32/day17/harshu/led";

// Button pin
const int buttonPin = 26;

// MQTT objects
WiFiClient espClient;
PubSubClient client(espClient);

bool ledState = false;
bool lastButtonState = HIGH;

void connectWiFi() {
  Serial.print("Connecting to WiFi");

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

    if (client.connect("ESP32_Publisher_H17")) {
      Serial.println("Connected!");
    } else {
      Serial.print("Failed, state: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLUP);

  connectWiFi();

  client.setServer(mqtt_server, mqtt_port);

  reconnectMQTT();
}

void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();

  bool buttonState = digitalRead(buttonPin);

  if (lastButtonState == HIGH && buttonState == LOW) {
    ledState = !ledState;

    const char* message = ledState ? "ON" : "OFF";

    client.publish(mqtt_topic, message);

    Serial.print("Published: ");
    Serial.println(message);

    delay(250);
  }

  lastButtonState = buttonState;
}
