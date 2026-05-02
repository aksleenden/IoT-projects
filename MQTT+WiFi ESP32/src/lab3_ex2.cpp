#define LED_RED 26
#define LED_GREEN 27
#define LED_BLUE 14
#define LED_YELLOW 12

#include "Arduino.h"
#include "WiFi.h"
#include "PubSubClient.h"
#include <ArduinoJson.h>

// GLOBAL DECLARATIONS

// WiFi credentials
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT Broker settings
const char* mqtt_broker = "mqtt.iotserver.uz";  // Free public MQTT broker
const int mqtt_port = 1883;
const char* mqtt_username = "userTTPU";  // username given in the telegram group
const char* mqtt_password = "mqttpass";  // password given in the telegram group
const char* mqtt_topic_led_red = "ttpu/iot/ibrohim/led/red";
const char* mqtt_topic_led_green = "ttpu/iot/ibrohim/led/green";
const char* mqtt_topic_led_blue = "ttpu/iot/ibrohim/led/blue";
const char* mqtt_topic_led_yellow = "ttpu/iot/ibrohim/led/yellow";

WiFiClient espClient;
PubSubClient mqtt_client(espClient);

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

    // Set all LEDs to OFF initially
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_BLUE, LOW);
    digitalWrite(LED_YELLOW, LOW);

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
  JsonDocument doc;
  deserializeJson(doc, payload, length);
  
  String state = doc["state"];
  String pinStr;
  int LED_PIN;
  if (strcmp(topic, mqtt_topic_led_red) == 0) {
    LED_PIN = LED_RED;
    pinStr = "RED";
  } else if (strcmp(topic, mqtt_topic_led_green) == 0) {
    LED_PIN = LED_GREEN;
    pinStr = "GREEN";
  } else if (strcmp(topic, mqtt_topic_led_blue) == 0) {
    LED_PIN = LED_BLUE;
    pinStr = "BLUE";
  } else if (strcmp(topic, mqtt_topic_led_yellow) == 0) {
    LED_PIN = LED_YELLOW;
    pinStr = "YELLOW";
  } else {
    Serial.println("Unknown topic received!");
    return;
  }
  if (state == "ON") {
    digitalWrite(LED_PIN, HIGH);
  } else if (state == "OFF") {
    digitalWrite(LED_PIN, LOW);
  } else {
    Serial.println("Unknown state received!");
    return;
  }
  Serial.print("[MQTT] received on topic: ");
  Serial.println(topic);
  
  Serial.print("[LED]: ");
  Serial.println(pinStr + " LED -> " + state);
  Serial.println("---");
}

// Function to connect/reconnect to MQTT broker
void connectMQTT() {
  while (!mqtt_client.connected()) {
    Serial.println("Connecting to MQTT broker...");
    
    String client_id = "esp32-client-" + String(WiFi.macAddress());
    
    if (mqtt_client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Connected to MQTT broker!");
      
      // Subscribe to topic
      mqtt_client.subscribe(mqtt_topic_led_red);
      mqtt_client.subscribe(mqtt_topic_led_green);
      mqtt_client.subscribe(mqtt_topic_led_blue);
      mqtt_client.subscribe(mqtt_topic_led_yellow);
      Serial.print("Subscribed to topic: ");
      Serial.println(mqtt_topic_led_red);
      Serial.println(mqtt_topic_led_green);
      Serial.println(mqtt_topic_led_blue);
      Serial.println(mqtt_topic_led_yellow);
    } else {
      Serial.print("MQTT connection failed, rc=");
      Serial.println(mqtt_client.state());
      Serial.println("Retrying in 5 seconds...");
      delay(5000);
    }
  }
}