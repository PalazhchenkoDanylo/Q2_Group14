#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C
u8g2(U8G2_R0, U8X8_PIN_NONE);

float temperature = 20.0;
float humidity = 50.0;

void setup() {
    Serial.begin(115200);

    Wire.begin(21, 22);
    u8g2.begin();
}

void loop() {

    // Simulate changing sensor readings
    temperature += 0.5;
    humidity += 1.0;

    if (temperature > 30) temperature = 20;
    if (humidity > 80) humidity = 50;

    // Convert numbers into text
    char tempText[30];
    char humText[30];

    snprintf(tempText, sizeof(tempText),
             "Temperature: %.1f C", temperature);

    snprintf(humText, sizeof(humText),
             "Humidity: %.1f%%", humidity);

    // Draw the screen
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_6x12_tr);

    u8g2.drawStr(0, 12, "SMART ROOM MONITOR");
    u8g2.drawStr(0, 30, tempText);
    u8g2.drawStr(0, 45, humText);

    if (temperature > 27) {
        u8g2.drawStr(0, 60, "WARNING: HOT!");
    } else {
        u8g2.drawStr(0, 60, "Status: NORMAL");
    }

    u8g2.sendBuffer();

    delay(1000);
}
