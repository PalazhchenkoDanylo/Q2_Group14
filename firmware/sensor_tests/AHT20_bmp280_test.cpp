#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>

constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;

Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;
bool ahtFound = false;
bool bmpFound = false;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  ahtFound = aht.begin(&Wire);
  bmpFound = bmp.begin(0x76) || bmp.begin(0x77);

  Serial.println(ahtFound ? "AHT20 found" : "AHT20 not found");
  Serial.println(bmpFound ? "BMP280 found" : "BMP280 not found");
}

void loop() {
  if (ahtFound) {
    sensors_event_t humidity, temperature;
    if (aht.getEvent(&humidity, &temperature)) {
      Serial.printf("Temperature: %.2f C | Humidity: %.2f %%\n",
                    temperature.temperature, humidity.relative_humidity);
    } else {
      Serial.println("AHT20 reading failed");
    }
  }

  if (bmpFound) {
    Serial.printf("Air pressure: %.2f hPa\n", bmp.readPressure() / 100.0f);
  }

  Serial.println("----------------------------");
  delay(1000);
}
