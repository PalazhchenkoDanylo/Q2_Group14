# Smart Emergency & Home Safety System
ESP32-based prototype that monitors temperature, humidity and smoke, sounds a local alarm, controls a fan, and reports to a web dashboard.

Group 14: Yousif, Dominik, Nevan, Danylo, Sadanand

## Structure
- docs/       design report, pinout, test plan
- hardware/   schematics and photos
- firmware/   ESP32 code (PlatformIO)
- dashboard/  MQTT backend and web page

## Build firmware
1. Install VS Code + PlatformIO IDE
2. Copy firmware/include/secrets.example.h to secrets.h and fill in your values
3. Open the firmware folder in PlatformIO, then Build and Upload
