#define LED_RED 26
#define LED_GREEN 27
#define LED_BLUE 14
#define LED_YELLOW 12
#define SENSOR 33
#define BUTTON 25

#include "Arduino.h"
#include "WiFi.h"
#include "PubSubClient.h"
#include <ArduinoJson.h>
#include <time.h>
#include <sntp.h>
JsonDocument doc;
JsonDocument doc2;

// GLOBAL DECLARATIONS

// WiFi credentials
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT Broker settings
const char* mqtt_broker = "mqtt.iotserver.uz";  // Free public MQTT broker
const int mqtt_port = 1883;
const char* mqtt_username = "userTTPU";  // username given in the telegram group
const char* mqtt_password = "mqttpass";  // password given in the telegram group

const char* mqtt_topic_pub1 = "ttpu/iot/ibrohim/sensors/light";   // Topic to publish
const char* mqtt_topic_pub2 = "ttpu/iot/ibrohim/events/button";    // Topic to publish

WiFiClient espClient;
PubSubClient mqtt_client(espClient);

unsigned long lastPublishTime = 0;
const long publishInterval = 5000;  // Publish every 5 seconds
int buttonState = LOW;

// Function to connect to WiFi
void connectWiFi();
// Callback function for received MQTT messages
void mqttCallback(char* topic, byte* payload, unsigned int length);
// Function to connect/reconnect to MQTT broker
void connectMQTT();
/*************************
 * SETUP
 */
void setup()
{
    Serial.begin(115200);
    delay(1000);

    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(BUTTON, INPUT);
    pinMode(SENSOR, INPUT);

    // Connect to WiFi
    connectWiFi();
  
    // Setup MQTT
    mqtt_client.setServer(mqtt_broker, mqtt_port);
    mqtt_client.setCallback(mqttCallback);
  
    // Connect to MQTT broker
    connectMQTT();
}


/*************************
 * LOOP
 */
void loop() 
{
// Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected! Reconnecting...");
    connectWiFi();
  }
  
  // Check MQTT connection
  if (!mqtt_client.connected()) {
    Serial.println("MQTT disconnected! Reconnecting...");
    connectMQTT();
  }
  
  // Process incoming MQTT messages
  mqtt_client.loop();
  int lightValue;
  
  // Publish message every 5 seconds
  unsigned long currentTime = millis();
  if (currentTime - lastPublishTime >= publishInterval) {
    lightValue = analogRead(SENSOR);
    lastPublishTime = currentTime;
    doc["light"] = lightValue;
    doc["timestamp"] = (long)time(nullptr);

    char buffer[256];
    serializeJson(doc, buffer);
    String jsonPayload(buffer);
    // Create JSON payload
    
    
    Serial.print("Publishing message: ");
    Serial.println(jsonPayload);
    
    if (mqtt_client.publish(mqtt_topic_pub1, buffer)) {
      Serial.println("Message published successfully!");
    } else {
      Serial.println("Failed to publish message!");
    }
    Serial.println("---");
  }

int button = digitalRead(BUTTON);

if (button != buttonState) {
  delay(50);  // Debouncing delay
  button = digitalRead(BUTTON);  // Read again after delay
  
  if (button != buttonState) {
    buttonState = button;
    doc2["button"] = buttonState == LOW ? "RELEASED" : "PRESSED";
    doc2["timestamp"] = millis();
    char buffer2[256];
    serializeJson(doc2, buffer2);
    
    Serial.print("Publishing button event: ");
    Serial.println(buffer2);
    
    if (mqtt_client.publish(mqtt_topic_pub2, buffer2)) {
      Serial.println("Button event published successfully!");
    } else {
      Serial.println("Failed to publish button event!");
    }
    Serial.println("---");
  }
}
}

/*************************
 * FUNCTIONS
 */
// Function to connect to WiFi
void connectWiFi() {
  Serial.println("\nConnecting to WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// Callback function for received MQTT messages
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message received on topic: ");
  Serial.println(topic);

  JsonDocument doc;
  deserializeJson(doc, payload, length);
  
  if (strcmp(topic, mqtt_topic_pub1) == 0) {
    String light = String(doc["light"].as<int>());
    String timestamp = String(doc["timestamp"].as<long>());
    Serial.println("Payload: [light] = " + light + ", [timestamp] = " + timestamp);
    Serial.println("---");
  } else if (strcmp(topic, mqtt_topic_pub2) == 0) {
    String button = String(doc["button"].as<const char*>());
    String timestamp = String(doc["timestamp"].as<long>());
    Serial.println("Payload: [button] = " + button + ", [timestamp] = " + timestamp);
    Serial.println("---");
  }
  
}

// Function to connect/reconnect to MQTT broker
void connectMQTT() {
  while (!mqtt_client.connected()) {
    Serial.println("Connecting to MQTT broker...");
    
    String client_id = "esp32-client-" + String(WiFi.macAddress());
    
    if (mqtt_client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Connected to MQTT broker!");
      
      // Subscribe to topic
    mqtt_client.subscribe(mqtt_topic_pub1);
    mqtt_client.subscribe(mqtt_topic_pub2);
    Serial.print("Subscribed to topic: ");
    Serial.println(mqtt_topic_pub1);
    Serial.println(mqtt_topic_pub2);
    } else {
      Serial.print("MQTT connection failed, rc=");
      Serial.println(mqtt_client.state());
      Serial.println("Retrying in 5 seconds...");
      delay(5000);
    }
  }
}