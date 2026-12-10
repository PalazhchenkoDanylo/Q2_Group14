# Smart Emergency & Home Safety System

Low-cost ESP32 prototype that monitors a room for fire, overheating and poor air quality. It measures temperature, humidity and smoke, sounds a local buzzer alarm, controls a ventilation fan (automatic or manual), and reports to a web dashboard with push notifications. The alarm and fan keep working without internet.

**Group 14:** Yousif, Dominik, Nevan, Danylo, Sadanand

## Features
- Temperature, humidity and smoke measured every 2 seconds
- Configurable thresholds
- Local buzzer alarm and automatic fan control, works offline
- Manual fan control with buttons or from the dashboard
- Push notification on hazard
- Dashboard with live values, history graphs and event log
- Buffered data is synced after a lost connection returns

## Hardware
ESP32 (D0WDQ6), AHT20 + BMP280, MQ-2 smoke sensor, OLED display, RTC, buzzer, DC fan with MOSFET, push buttons. Pin assignments are in [docs/pinout.md](docs/pinout.md).

## Repository structure
    docs/                    design report, pinout, test plan, contributing guide
    hardware/                schematics and wiring photos
    firmware/                ESP32 code (PlatformIO)
      src/                   main firmware (sensors, alarm, actuators, comms)
      include/               pins.h, secrets.example.h
      sensor_tests/          standalone test program for each component
    dashboard/               MQTT backend and web page

## Getting started
1. Clone the repo and open it in VS Code.
2. Install the **PlatformIO IDE** extension.
3. Copy `firmware/include/secrets.example.h` to `firmware/include/secrets.h` and fill in your Wi-Fi and MQTT details. This file is gitignored, never commit it.
4. Open the `firmware` folder in PlatformIO, then Build and Upload.
5. Open the Serial Monitor (115200 baud) to see readings.

To test a single component, see [firmware/sensor_tests/README.md](firmware/sensor_tests/README.md).

## Documentation
- [Technical design report](docs/technical-design.pdf)
- [Pinout and decisions](docs/pinout.md)
- [Test plan](docs/test-plan.md)
- [Contributing guide](docs/CONTRIBUTING.md)

## Status
- [x] Repository and project structure
- [ ] Sensor tests
- [ ] Threshold logic and buzzer
- [ ] Fan control (auto and manual)
- [ ] Wi-Fi + MQTT + notifications
- [ ] Dashboard
- [ ] Offline buffering and reconnect
