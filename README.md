# Day 17: ESP32 to ESP32 Communication using MQTT 📡

Part of my **#30dayIoT_ArduinoSeries**

## 📌 About
Two ESP32 boards talk to each other over WiFi using MQTT. A button on the publisher turns the LED on the receiver ON or OFF.

## 🛠️ Components
- 2 × ESP32 DevKit V1
- 1 × Pushbutton
- Onboard LED

## 💻 Tools
VS Code, PlatformIO, Wokwi

## 🔌 Connections
- Button → GPIO 26 and GND (publisher)
- LED → GPIO 2 (receiver, onboard)

## ⚙️ Working
1. Both boards connect to WiFi and the HiveMQ broker.
2. The receiver subscribes to `esp32/day17/harshu/led`.
3. Pressing the button publishes `ON` or `OFF`.
4. The receiver switches its LED to match.

## 📚 What I learned
MQTT publish/subscribe and device to device communication.
