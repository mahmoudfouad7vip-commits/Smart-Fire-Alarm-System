# 🔥 Smart Fire Alarm System Using ESP32

## 1. Project Overview
This project is a Smart Fire Alarm System designed to detect fire, gas leakage, and high temperature using an ESP32 microcontroller.

The system monitors environmental conditions and sends warning messages to a mobile phone through Bluetooth.

## 2. Project Components
- ESP32 Development Board
- Flame Sensor
- MQ Gas Sensor
- DHT11 Temperature and Humidity Sensor
- 16x2 I2C LCD Display
- Buzzer
- Breadboard
- Jumper Wires

## 3. Main Features
- Fire detection.
- Gas leakage detection.
- Temperature and humidity monitoring.
- Real-time LCD display.
- Automatic buzzer alarm.
- Bluetooth communication with mobile phone.
- Mute and Unmute commands.

## 4. How It Works
The ESP32 receives readings from the connected sensors.

When fire, gas leakage, or high temperature is detected:
- The buzzer activates.
- A warning appears on the LCD.
- An alert message is sent to the mobile phone through Bluetooth.

## 5. Technologies Used
- C++
- Arduino IDE
- ESP32
- Bluetooth Classic
- Embedded Systems

## 6. Bluetooth Commands
- `mute` - Turn off the buzzer.
- `unmute` - Enable the buzzer.
- `status` - Request sensor status.

## 7. Project Image

![Smart Fire Alarm System](project-image.webp)

## 8. Developer
**Mahmoud Fouad**

Faculty of Computers and Information  
Innovation University

## 9. Project Goal
To build a smart safety system that detects potential fire hazards and provides early warnings through sound alarms and mobile communication.
