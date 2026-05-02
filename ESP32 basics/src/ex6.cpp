#include <Arduino.h>

#define BLUE 14

void setup() {
  // Initialize serial communication at 9600 baud
  Serial.begin(9600);
  
  // Set pin 14 as output
  pinMode(BLUE, OUTPUT);
  
  // Ensure pin starts in OFF state
  digitalWrite(BLUE, LOW);
  
  Serial.println("Ready. Send 'B' to turn ON, 'b' to turn OFF");
}

void loop() {
  // Check if data is available on serial port
  if (Serial.available() > 0) {
    char data = Serial.read();
    
    if (data == 'B') {
      // Turn pin ON
      digitalWrite(BLUE, HIGH);
      Serial.println("Pin 14 turned ON");
    } 
    else if (data == 'b') {
      // Turn pin OFF
      digitalWrite(BLUE, LOW);
      Serial.println("Pin 14 turned OFF");
    }
  }
}
