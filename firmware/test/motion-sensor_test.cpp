#include <Arduino.h>

const int motionPin = 22; // PIR sensor OUT pin connected to GPIO 22
const int ledPin = 2;     // Built-in LED on most ESP32 boards

int lastState = LOW;

void setup() {
  Serial.begin(115200);
  pinMode(motionPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.println("Warming up PIR sensor...");
  delay(30000); // Wait 30 seconds for PIR sensor to stabilize
  Serial.println("Ready!");
}

void loop() {
  int currentState = digitalRead(motionPin);
  digitalWrite(ledPin, currentState);

  if (currentState != lastState) {
    lastState = currentState;
    if (currentState == HIGH) {
      Serial.println("Motion detected!");
    } else {
      Serial.println("No motion detected!");
    }
  }

  delay(100);
}