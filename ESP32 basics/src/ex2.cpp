#define GREEN_LED_PIN 27
#define BUTTON_PIN 25

#include "Arduino.h"

bool ledState = false; // Track LED state
int lastButtonState = LOW; // Track previous button state

/****************************************************/
void setup(void) 
{
    pinMode(GREEN_LED_PIN, OUTPUT); // GREEN LED
    pinMode(BUTTON_PIN, INPUT);
    Serial.begin(115200); // Start serial communication
}


/****************************************************/
void loop(void) 
{
    int buttonState = digitalRead(BUTTON_PIN); // Read button state
    
    // Detect button press (transition from LOW to HIGH)
    if (buttonState == HIGH && lastButtonState == LOW) {
        ledState = !ledState; // Toggle LED state
        digitalWrite(GREEN_LED_PIN, ledState ? HIGH : LOW);
        Serial.println(ledState ? "GREEN LED ON" : "GREEN LED OFF");
    }
    
    lastButtonState = buttonState; // Update last button state
    delay(50); // Debounce delay
}
