#include "Arduino.h"

#define LIGHT 33
#define BLUE 14
#define GREEN 27
#define RED 26
#define YELLOW 12

void setup() {
    pinMode(LIGHT, INPUT); // LIGHT sensor
    pinMode(BLUE, OUTPUT); // BLUE LED
    pinMode(GREEN, OUTPUT); // GREEN LED
    pinMode(RED, OUTPUT); // RED LED
    pinMode(YELLOW, OUTPUT); // YELLOW LED
    Serial.begin(115200); // Start serial communication
}

void loop() {
    //turn off all LEDs before reading the light sensor value
    digitalWrite(BLUE, LOW);
    digitalWrite(GREEN, LOW);
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, LOW);
    
    int lightValue = analogRead(LIGHT);// Read light sensor value
    if (lightValue <= 1023){
        digitalWrite(BLUE, HIGH); // Turn BLUE ON
        Serial.println("BLUE ON");
    } else if (1024 <= lightValue && lightValue <= 2047){
        digitalWrite(GREEN, HIGH); // Turn GREEN ON
        Serial.println("GREEN ON");
    } else if (2048 <= lightValue && lightValue < 3071){
        digitalWrite(RED, HIGH); // Turn RED ON
        Serial.println("RED ON");
    } else if (3071 <= lightValue && lightValue < 4095){
        digitalWrite(YELLOW, HIGH); // Turn YELLOW ON
        Serial.println("YELLOW ON");
    } else {
        Serial.println("UNKNOWN");
    }
    Serial.print("Light Value: ");
    Serial.println(lightValue);
}
/****************************************************/