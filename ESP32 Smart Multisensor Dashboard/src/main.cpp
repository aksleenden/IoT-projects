#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// WiFi
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";

// MQTT Broker (DigitalOcean IP)
const char* MQTT_BROKER = "";
const int MQTT_PORT = 1111;

// ==================== PIN DEFINITIONS ====================
#define DHTPIN 15        // DHT22 data pin
#define DHTTYPE DHT11

#define PIRPIN 14        // PIR motion sensor
#define LDRPIN 34        // LDR analog input (ADC1_CH6)
#define RELAYPIN 27      // Relay control

// RGB LED pins (PWM capable)
#define REDPIN 25
#define GREENPIN 26
#define BLUEPIN 33

// ==================== MQTT TOPICS ====================
const char* TOPIC_TEMP = "sensor/temperature";
const char* TOPIC_HUM = "sensor/humidity";
const char* TOPIC_MOTION = "sensor/motion";
const char* TOPIC_LDR = "sensor/luminosity";
const char* TOPIC_RELAY_STATUS = "status/relay";
const char* TOPIC_MODE = "control/mode";
const char* TOPIC_RELAY = "control/relay";
const char* TOPIC_THRESHOLD = "control/threshold/ldr";
const char* TOPIC_STATUS = "status/esp32";
const char* TOPIC_MODE_STATUS = "status/mode";

// ==================== OBJECTS ====================
DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

// ==================== STATE VARIABLES ====================
enum Mode {
  MANUAL,
  AUTO_PIR,
  AUTO_LDR,
  AUTO_PIR_LDR
};

Mode currentMode = MANUAL;
String modeString = "manual";
int ldrThreshold = 2000;
bool relayState = false;
bool lastMotionState = false;

// Timing
unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 2000;  // Read sensors every 2 seconds
unsigned long lastStatusPublish = 0;
const unsigned long STATUS_INTERVAL = 30000; // Status every 30 seconds


void setupWiFi();
void connectMQTT();
void mqttCallback(char* topic, byte* payload, unsigned int length);
void readAndPublishSensors();
void handleAutoMode();
void setRelay(bool state);
void setRGB(int red, int green, int blue);
void setModeColor(Mode mode);
void changeMode(Mode newMode);
void testRGB();
void publishStatus();

// ==================== SETUP ====================
void setup() {
  Serial.begin(115200);
  Serial.println("\n\nESP32 Multisensor Starting...");
  
  // Initialize pins
  pinMode(PIRPIN, INPUT);
  pinMode(RELAYPIN, OUTPUT);
  digitalWrite(RELAYPIN, LOW);
  
  // Initialize RGB LED pins
  pinMode(REDPIN, OUTPUT);
  pinMode(GREENPIN, OUTPUT);
  pinMode(BLUEPIN, OUTPUT);
  
  // Initial RGB test (rainbow flash)
  testRGB();
  
  // Initialize DHT22
  dht.begin();
  
  // Connect to WiFi
  setupWiFi();
  
  // Setup MQTT
  client.setServer(MQTT_BROKER, MQTT_PORT);
  client.setCallback(mqttCallback);
  client.setBufferSize(512);
  
  connectMQTT();
  
  // Set initial mode color
  setModeColor(currentMode);
  
  Serial.println("Setup complete!");
}

void loop() {
  // Maintain MQTT connection
  if (!client.connected()) {
    connectMQTT();
  }
  client.loop();
  
  // Read and publish sensor data
  if (millis() - lastSensorRead > SENSOR_INTERVAL) {
    readAndPublishSensors();
    handleAutoMode();
    lastSensorRead = millis();
  }
  
  // Publish status periodically
  if (millis() - lastStatusPublish > STATUS_INTERVAL) {
    publishStatus();
    lastStatusPublish = millis();
  }
}

void setupWiFi() {
  Serial.print("Connecting to WiFi");
  setRGB(0, 0, 255); // Blue while connecting
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    setRGB(0, 255, 0); // Green flash for success
    delay(500);
  } else {
    Serial.println("\nWiFi connection failed!");
    setRGB(255, 0, 0); // Red for failure
  }
}

// ==================== MQTT ====================
void connectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT broker...");
    
    // Create unique client ID
    String clientId = "ESP32_";
    clientId += String(WiFi.macAddress());
    
    // Connect with Last Will message
    if (client.connect(clientId.c_str(), 
                       NULL, NULL,  // username, password (NULL for anonymous)
                       TOPIC_STATUS, 0, true, "disconnected")) {
      Serial.println("connected!");
      
      // Publish connected status
      client.publish(TOPIC_STATUS, "connected", true);
      
      // Subscribe to control topics
      client.subscribe(TOPIC_MODE);
      client.subscribe(TOPIC_RELAY);
      client.subscribe(TOPIC_THRESHOLD);
      
      // Publish initial states
      client.publish(TOPIC_RELAY_STATUS, "OFF");
      client.publish(TOPIC_MODE_STATUS, modeString.c_str());
      
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5 seconds");
      delay(5000);
    }
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  // Convert payload to string
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);
  
  // Handle mode control
  if (strcmp(topic, TOPIC_MODE) == 0) {
    if (message == "manual") {
      changeMode(MANUAL);
    } else if (message == "auto_pir") {
      changeMode(AUTO_PIR);
    } else if (message == "auto_ldr") {
      changeMode(AUTO_LDR);
    } else if (message == "auto_pir_ldr") {
      changeMode(AUTO_PIR_LDR);
    }
    
    // Publish mode change confirmation
    client.publish(TOPIC_MODE_STATUS, modeString.c_str());
  }
  
  // Handle relay control (manual mode only)
  else if (strcmp(topic, TOPIC_RELAY) == 0) {
    if (currentMode == MANUAL) {
      bool turnOn = (message == "ON" || message == "1" || message == "true");
      setRelay(turnOn);
    }
  }
  
  // Handle threshold change
  else if (strcmp(topic, TOPIC_THRESHOLD) == 0) {
    ldrThreshold = message.toInt();
    Serial.print("LDR threshold updated: ");
    Serial.println(ldrThreshold);
  }
}

// ==================== SENSOR READING ====================
void readAndPublishSensors() {
  // Read DHT22
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  // Check if readings are valid
  if (!isnan(temperature) && !isnan(humidity)) {
    client.publish(TOPIC_TEMP, String(temperature, 1).c_str());
    client.publish(TOPIC_HUM, String(humidity, 1).c_str());
    
    Serial.printf("Temp: %.1f°C, Humidity: %.1f%%\n", temperature, humidity);
  } else {
    Serial.println("Failed to read from DHT sensor!");
  }
  
  // Read PIR motion sensor
  bool motion = digitalRead(PIRPIN);
  if (motion != lastMotionState) {
    client.publish(TOPIC_MOTION, motion ? "1" : "0");
    lastMotionState = motion;
    
    if (motion) {
      Serial.println("Motion detected!");
    }
  }
  
  // Read LDR
  int luminosity = analogRead(LDRPIN);
  client.publish(TOPIC_LDR, String(luminosity).c_str());
  
  Serial.printf("Motion: %d, LDR: %d\n", motion, luminosity);
}

// ==================== AUTO MODE LOGIC ====================
void handleAutoMode() {
  if (currentMode == MANUAL) return;
  
  bool motion = digitalRead(PIRPIN);
  int luminosity = analogRead(LDRPIN);
  
  bool shouldTurnOn = false;
  
  switch (currentMode) {
    case AUTO_PIR:
      shouldTurnOn = motion;
      break;
      
    case AUTO_LDR:
      shouldTurnOn = (luminosity < ldrThreshold);
      break;
      
    case AUTO_PIR_LDR:
      shouldTurnOn = motion && (luminosity < ldrThreshold);
      break;
      
    default:
      break;
  }
  
  // Only change relay if state needs to change
  if (shouldTurnOn != relayState) {
    setRelay(shouldTurnOn);
    
    // Print auto mode action
    Serial.print("Auto mode (");
    Serial.print(modeString);
    Serial.print(") - ");
    Serial.print(shouldTurnOn ? "Turning ON" : "Turning OFF");
    Serial.print(" | Motion: ");
    Serial.print(motion);
    Serial.print(", LDR: ");
    Serial.println(luminosity);
  }
}

// ==================== RELAY CONTROL ====================
void setRelay(bool state) {
  relayState = state;
  digitalWrite(RELAYPIN, state ? HIGH : LOW);
  
  // Publish relay status feedback
  client.publish(TOPIC_RELAY_STATUS, state ? "ON" : "OFF");
  
  Serial.print("Relay: ");
  Serial.println(state ? "ON" : "OFF");
}

// ==================== RGB LED CONTROL ====================
void setRGB(int red, int green, int blue) {
  // For common cathode RGB LED
  // Use analogWrite for PWM control (0-255)
  analogWrite(REDPIN, red);
  analogWrite(GREENPIN, green);
  analogWrite(BLUEPIN, blue);
}

void setModeColor(Mode mode) {
  switch (mode) {
    case MANUAL:
      // White (all on) - Manual mode
      setRGB(255, 255, 255);
      Serial.println("RGB: WHITE - Manual Mode");
      break;
      
    case AUTO_PIR:
      // Green - Motion detection mode
      setRGB(0, 255, 0);
      Serial.println("RGB: GREEN - Auto PIR Mode");
      break;
      
    case AUTO_LDR:
      // Red - Light detection mode
      setRGB(255, 0, 0);
      Serial.println("RGB: RED - Auto LDR Mode");
      break;
      
    case AUTO_PIR_LDR:
      // Blue - Combined mode
      setRGB(0, 0, 255);
      Serial.println("RGB: BLUE - Auto PIR + LDR Mode");
      break;
  }
}

void changeMode(Mode newMode) {
  currentMode = newMode;
  
  switch (newMode) {
    case MANUAL:
      modeString = "manual";
      break;
    case AUTO_PIR:
      modeString = "auto_pir";
      break;
    case AUTO_LDR:
      modeString = "auto_ldr";
      break;
    case AUTO_PIR_LDR:
      modeString = "auto_pir_ldr";
      break;
  }
  
  setModeColor(newMode);
  Serial.println("Mode changed to: " + modeString);
}

void testRGB() {
  // Quick RGB test sequence on startup
  setRGB(255, 0, 0);  // Red
  delay(300);
  setRGB(0, 255, 0);  // Green
  delay(300);
  setRGB(0, 0, 255);  // Blue
  delay(300);
  setRGB(0, 0, 0);    // Off
}

void publishStatus() {
  // Publish ESP32 status
  String statusMsg = "{\"mode\":\"" + modeString + 
                     "\",\"relay\":\"" + (relayState ? "ON" : "OFF") + 
                     "\",\"threshold\":" + String(ldrThreshold) +
                     ",\"rssi\":" + String(WiFi.RSSI()) + "}";
  client.publish(TOPIC_STATUS, statusMsg.c_str());
}