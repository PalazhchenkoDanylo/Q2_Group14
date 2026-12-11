# Smart Emergency & Home Safety System

A low-cost ESP32 prototype that monitors a room, detects hazardous conditions (fire, overheating, water leak), warns people locally with a buzzer, and will report to a cloud dashboard when a connection is available.

**Group 14:** Yousif, Dominik, Nevan, Danylo, Sadanand

## Why this project

Fires, overheating and water leaks often become dangerous before anyone notices, especially when nobody is in the room. A microcontroller can monitor the room around the clock and trigger an alarm on its own, even when the internet connection is down. The local alarm therefore runs on the ESP32 itself and does not depend on the cloud.

## Project status

| Part | Status |
|---|---|
| Hardware selection and component tests | Done |
| Local alarm logic (all sensors combined) | Planned (next sprint) |
| Wi-Fi, cloud connection, push notifications | In progress |
| Web dashboard (live data, history, event log) | In progress |

## Hardware

| Component | Function | Interface | ESP32 pins |
|---|---|---|---|
| ESP32 | Main controller | - | - |
| 0.96" OLED (SSD1306) | Local status display | I²C, address 0x3C | SDA 21, SCL 22 |
| BMP280 | Temperature and air pressure | I²C, address 0x76 / 0x77 | SDA 21, SCL 22 |
| RFID-RC522 | Key tag reader (acknowledge alarm) | SPI, 3.3 V only | SCK 18, MISO 19, MOSI 23, SS 5, RST 16 |
| Flame sensor KY-026 | Fire detection | Digital + analog | D0 GPIO 4, A0 GPIO 34 |
| Water sensor | Leak detection | Analog (ADC1) | GPIO 36 [confirm] |
| PIR HC-SR501 | Motion / occupancy | Digital | GPIO 14 [confirm] |
| Push buttons (ACK, NEXT, MODE) | Manual control | Digital, 10 kΩ pull-ups | GPIO 32, 33, 25 [confirm] |
| Buzzer CZN-15E | Local audible alarm | Digital | GPIO 17 [confirm] |
| RTC module (DS1302) | Time for event timestamps | 3-wire (not I²C) | CLK 26, DAT 27, RST 13 [confirm] |

Notes:
- The OLED and the BMP280 share the same I²C bus.
- Analog sensors use ADC1 pins, because ADC2 does not work while Wi-Fi is active.
- The BMP280 measures temperature and pressure only, not humidity.
- Check the pins against the wiring of the prototype before uploading.

## Software

The code is written for the ESP32 with the Arduino framework. Each component has its own short test program that proves the hardware works. The results are shown in the Serial Monitor at **115200 baud**.

### Libraries

| Component | Library |
|---|---|
| OLED display | U8g2 |
| BMP280 | Adafruit BMP280 |
| RFID-RC522 | MFRC522 |
| RTC DS1302 | DS1302 (Matt Sparks) |
| Buttons, buzzer, flame, water, PIR | none (Arduino functions only) |

### Repository structure

```
/
├── README.md
├── docs/                  Technical design report
└── tests/
    ├── oled/              OLED display test
    ├── rfid/              RFID-RC522 test (prints card UID)
    ├── bmp280/            Temperature and pressure test
    ├── buttons/           Debounced push button test
    ├── buzzer/            Buzzer beep test
    ├── rtc/               DS1302 date and time test
    ├── water/             Water sensor test
    ├── pir/               PIR motion test
    └── flame/             Flame sensor test
```

## Getting started

1. Install the Arduino IDE (or PlatformIO) and add ESP32 board support.
2. Install the libraries from the table above.
3. Connect the components as shown in the hardware table.
4. Open the test program of a component from `tests/`, select your ESP32 board and port, and upload.
5. Open the Serial Monitor at 115200 baud and check the output.

## What each test does

| Test | Expected output |
|---|---|
| OLED | Title, simulated temperature and humidity, and a "WARNING: HOT!" line above 27 °C |
| RFID | The UID of a card or key tag is printed when it is held at the reader |
| BMP280 | Temperature (°C) and pressure (hPa) every 2 seconds |
| Buttons | The name of a button is printed once per press (debounced) |
| Buzzer | Three short beeps, then a pause |
| RTC | Date and time printed every second, continuing after power loss |
| Water | Analog value with a dry / wet decision |
| PIR | "Motion detected" / "No motion" when the state changes |
| Flame | Analog value and "FLAME DETECTED!" / "Clear" |

## Planned alarm logic

The local alarm runs completely on the ESP32, so it keeps working without internet:

- **ALARM** (fast beeping buzzer): flame detected, or temperature at or above the alarm threshold (for example 40 °C).
- **WARNING** (slow beeping buzzer): water detected, or temperature at or above the warning threshold (for example 35 °C).
- The PIR sensor adds "somebody is in the room" to the message.
- The ACK button or an authorised RFID tag silences the buzzer.
- The display shows the status, and the RTC gives the time of each event.

## Planned cloud features (in progress)

- Automatic Wi-Fi connection and reconnection.
- Sensor values and alarm state sent to the cloud every [10-30] seconds, alarm events immediately, over an encrypted connection (MQTT over TLS or HTTPS).
- Web dashboard with live values, history and an event log.
- Credentials and keys are not stored in the repository.

## License

[To be decided.]
