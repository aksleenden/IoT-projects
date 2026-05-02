


#include "Arduino.h"

#define YELLOW_LED_PIN 12
#define BUTTON 25
#define LIGHT 33

/****************************************************/
void setup(void) 
{
    pinMode(LIGHT, INPUT); // LIGHT sensor
    pinMode(YELLOW_LED_PIN, OUTPUT); // YELLOW LED
    pinMode(BUTTON, INPUT); // BUTTON
    Serial.begin(115200); // Start serial communication
}


/****************************************************/
void loop(void) 
{
    //change this to if clause
    if (digitalRead(BUTTON) == HIGH) {
        digitalWrite(YELLOW_LED_PIN, HIGH); // Turn on YELLOW LED if BUTTON is pressed
        int lightValue = analogRead(LIGHT);
        Serial.print("Light Value: ");
        Serial.println(lightValue);
        delay(100);
    } else {
        digitalWrite(YELLOW_LED_PIN, LOW); // Turn off YELLOW LED if BUTTON is not pressed
    }
    
}



