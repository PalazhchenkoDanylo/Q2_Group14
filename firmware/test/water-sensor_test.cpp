#include <Arduino.h>

const int sensorPin = 34;   // Use an ADC1 pin like GPIO 34, 32, or 35 (avoid GPIO 15 if using Wi-Fi)
const int ledPin = 2;       // Built-in LED on most ESP32 boards
int threshold = 1000;       // Adjust after checking dry vs. wet readings in Serial Monitor

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  analogSetAttenuation(ADC_11db); // Full ~0-3.3V range (0-4095 on 12-bit ADC)
}

void loop() {
  int waterLevel = analogRead(sensorPin);

  Serial.print("Water reading: ");
  Serial.print(waterLevel);

  if (waterLevel > threshold) {
    digitalWrite(ledPin, HIGH);
    Serial.println(" -> Water detected!");
  } else {
    digitalWrite(ledPin, LOW);
    Serial.println(" -> Dry");
  }

  delay(500);
}