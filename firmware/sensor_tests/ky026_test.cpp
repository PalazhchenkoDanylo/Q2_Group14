#include <Arduino.h>
const int digitalPin = 4;   // Connected to D0
const int analogPin = 34;   // Connected to A0

void setup() {
  Serial.begin(115200);
  pinMode(digitalPin, INPUT);
}

void loop() {
  int flameDetected = digitalRead(digitalPin);
  int flameIntensity = analogRead(analogPin);

  Serial.print("Analog Value: ");
  Serial.print(flameIntensity);
  Serial.print(" | Status: ");

  // Note: Most KY-026 modules output LOW when a flame is detected
  if (flameDetected == HIGH) {
    Serial.println("FLAME DETECTED!");
  } else {
    Serial.println("Clear");
  }

  delay(300);
}