#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// WiFi credentials - Thay bằng thông tin WiFi của bạn
const char *ssid = "Esp32";  // Thay bằng tên WiFi thật
const char *password = "truongvantoan1210";  // Thay bằng mật khẩu WiFi thật

// MQTT Broker settings - Sử dụng broker public
const char *mqtt_broker = "192.168.1.8";  // Mosquitto local trên PC
const int mqtt_port = 1883;
const char *mqtt_topic_emotion = "esp32/emotion/thanhtruong";  // Topic riêng biệt
const char *mqtt_topic_command = "esp32/command/thanhtruong";
const char *mqtt_client_id = "esp32_emotion_thanhtruong";

// Pin definitions (không có buzzer phần cứng, chỉ LED báo hiệu)
const int ledPin = 2;  // LED tích hợp trên ESP32 để báo trạng thái

// Variables
bool isLedActive = false;
unsigned long ledStartTime = 0;
const unsigned long ledDuration = 3000;  // 3 seconds

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  
  // Initialize pins
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);  // Start with LED off
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Initialize MQTT
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  
  // Connect to MQTT broker
  connectToMQTT();
}

void loop() {
  // Maintain MQTT connection
  if (!client.connected()) {
    connectToMQTT();
  }
  client.loop();
  
  // Check if LED should be turned off
  if (isLedActive && (millis() - ledStartTime >= ledDuration)) {
    digitalWrite(ledPin, LOW);
    isLedActive = false;
    Serial.println("LED automatically turned off");
  }
  
  // Send status every 30 seconds (thay vì 10s để tránh spam)
  static unsigned long lastStatusTime = 0;
  if (millis() - lastStatusTime > 30000) {
    sendStatus();
    lastStatusTime = millis();
    Serial.println("Status sent to MQTT");
  }
}

// Connect to MQTT broker
void connectToMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT broker...");
    
    if (client.connect(mqtt_client_id)) {
      Serial.println("connected");
      
      // Subscribe to command topic
      client.subscribe(mqtt_topic_command);
      
      // Send initial status
      sendStatus();
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5 seconds");
      delay(5000);
    }
  }
}

// MQTT callback function
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message received on topic: ");
  Serial.println(topic);
  
  // Convert payload to string
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.print("Message: ");
  Serial.println(message);
  
  // Parse JSON
  DynamicJsonDocument doc(256);
  DeserializationError error = deserializeJson(doc, message);
  
  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }
  
  // Process command
  if (strcmp(topic, mqtt_topic_command) == 0) {
    String command = doc["command"].as<String>();
    
    if (command == "led_on" || command == "buzzer_on") {
      activateLed();
    } else if (command == "led_off" || command == "buzzer_off") {
      deactivateLed();
    } else if (command == "refresh") {
      sendStatus();
    }
  }
}

// Activate LED (không có buzzer phần cứng)
void activateLed() {
  digitalWrite(ledPin, HIGH);
  isLedActive = true;
  ledStartTime = millis();
  Serial.println("LED activated (no physical buzzer)");
}

// Deactivate LED
void deactivateLed() {
  digitalWrite(ledPin, LOW);
  isLedActive = false;
  Serial.println("LED deactivated");
}

// Send ESP32 status to MQTT
void sendStatus() {
  DynamicJsonDocument doc(256);
  doc["device"] = "ESP32";
  doc["status"] = "online";
  doc["led"] = isLedActive ? "on" : "off";
  doc["note"] = "No physical buzzer - only virtual buzzer on dashboard";
  doc["uptime"] = millis() / 1000;
  doc["ip"] = WiFi.localIP().toString();
  doc["rssi"] = WiFi.RSSI();
  
  char buffer[256];
  size_t n = serializeJson(doc, buffer);

  // -- In topic và payload trước khi publish --
  Serial.print("Publishing to topic: ");
  Serial.println(mqtt_topic_emotion);
  Serial.print("Payload: ");
  Serial.println(buffer);
  // --------------------------------------------

  // Publish and print result
  bool ok = client.publish(mqtt_topic_emotion, buffer, n);
  Serial.print("Publish result: ");
  Serial.println(ok ? "success" : "failed");

  Serial.println("Status sent to MQTT");
}