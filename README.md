# ESP32 IoT-Based Gas Monitoring System

An educational IoT project that monitors gas level, temperature, and humidity using an ESP32. It provides local LCD/serial output, LED and buzzer alerts, and a Wi-Fi web dashboard.

## Features

- MQ2 gas sensor reading
- DHT22 temperature and humidity readings
- 16x2 I2C LCD display
- Green LED for SAFE status
- Red LED and buzzer for DANGER status
- ESP32 Wi-Fi connection
- Browser dashboard that refreshes every 2 seconds

## Components

- ESP32
- MQ2 gas sensor
- DHT22 sensor
- 16x2 I2C LCD (address `0x27`)
- Green LED
- Red LED
- Buzzer
- Jumper wires and breadboard

## Pin connections

| Component | ESP32 pin |
|---|---:|
| MQ2 analog output | GPIO 34 |
| DHT22 data | GPIO 4 |
| Green LED | GPIO 19 |
| Red LED | GPIO 18 |
| Buzzer | GPIO 23 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

## Arduino libraries

Install these libraries in the Arduino IDE Library Manager:

- DHT sensor library (Adafruit)
- Adafruit Unified Sensor (if requested by the DHT library)
- LiquidCrystal I2C

`WiFi.h`, `WebServer.h`, and `Wire.h` are included with the ESP32 Arduino core.

## Run

1. Open `sketch.ino` in Arduino IDE or use it in your Wokwi ESP32 project.
2. Select the correct ESP32 board and port if using physical hardware.
3. Install the required libraries.
4. Upload/run the sketch.
5. Open Serial Monitor at **115200 baud**.
6. After Wi-Fi connects, copy the IP address printed in Serial Monitor into a browser on the same network.

For Wokwi, the sketch uses the `Wokwi-GUEST` network with a blank password.

## Detection logic

The sketch marks the status as DANGER when:

- MQ2 reading is greater than 1800, **or**
- Temperature is greater than 40 °C.

These are example project thresholds, not certified gas-safety limits. This prototype is for learning and demonstration only and must not be used as a real-life safety or life-protection device.

## Files

- `sketch.ino` — complete ESP32 Arduino sketch.
