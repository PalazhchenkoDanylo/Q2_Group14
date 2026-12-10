# Sensor tests

This folder holds the small test programs we used to check each component on its own, before it went into the main firmware. They are not part of the real build (PlatformIO only compiles `firmware/src/`).

## Naming
One file per component, named:

    <component>_test.cpp

Use lowercase and underscores. Examples:

    i2c_scan_test.cpp
    aht20_bmp280_test.cpp
    smoke_mq2_test.cpp
    buzzer_test.cpp
    fan_test.cpp
    buttons_test.cpp
    oled_test.cpp
    rtc_test.cpp

If you test the same component again in a different way, add a suffix: `fan_pwm_test.cpp`.

## Rules for a test file
- It is a complete, standalone program with its own `setup()` and `loop()`.
- Put a comment at the top: what it tests and what result to expect.
- Take GPIO numbers from `include/pins.h`, never hard-code them.
- `delay()` is fine here (unlike in the main firmware).
- Print results to the Serial Monitor (115200 baud).

## How to run a test
1. Make a branch, do not do this on `main`.
2. Copy the contents of the test file into `firmware/src/main.cpp`.
3. Build, Upload, open the Serial Monitor.
4. When done, restore `main.cpp` (`git checkout firmware/src/main.cpp`). Never commit a test inside `main.cpp`.

## Results
Fill in a row after every test. Add wiring photos to `hardware/`.

| Component | Test file | Tested by | Date | Result / notes |
|---|---|---|---|---|
| I2C bus | i2c_scan_test.cpp | | | |
| AHT20 + BMP280 | aht20_bmp280_test.cpp | | | |
| MQ-2 smoke sensor | smoke_mq2_test.cpp | | | baseline: ___ , with smoke: ___ |
| Buzzer | buzzer_test.cpp | | | active or passive? |
| Fan + MOSFET | fan_test.cpp | | | |
| Push buttons | buttons_test.cpp | | | |
