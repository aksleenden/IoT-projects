


#include "Arduino.h"

#define RED_LED_PIN 26
#define LIGHT 33

/****************************************************/
void setup(void) 
{
    pinMode(LIGHT, INPUT); // LIGHT sensor
    pinMode(RED_LED_PIN, OUTPUT); // RED LED
    Serial.begin(115200); // Start serial communication
}


/****************************************************/
void loop(void) 
{
    int lightValue = analogRead(LIGHT); // Read light sensor value
    Serial.print("Light Value: ");
    Serial.println(lightValue);
}
