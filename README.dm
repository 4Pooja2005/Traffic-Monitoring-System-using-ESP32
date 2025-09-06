# ESP32 Traffic Monitor

This project monitors four traffic lanes using **ultrasonic sensors** and an **ESP32**. The system calculates wait times for each lane, lights up the corresponding LED, and sends live data to the **Blynk IoT app**.

## Features
- Measures distance in each lane using ultrasonic sensors
- Calculates dynamic wait times based on traffic
- Controls LEDs for lane signals
- Sends live distance and wait time data to Blynk
- Supports ESP32

## Components
- ESP32 Development Board
- 4 x Ultrasonic Sensors (HC-SR04)
- 4 x LEDs
- Jumper wires, breadboard, etc.

## Circuit Diagram
![ESP32 Traffic Monitor Circuit](assets/ESP Traffic Monitoring System Circuit.jpg)

## Blynk Setup
- Template ID: `TMPL30_BQTOFk`
- Template Name: `TRAFFIC MONITOR`
- Auth Token: Your Blynk auth token
- Virtual pins:
  - V0-V3: Distances
  - V4-V7: Wait times

## Usage
1. Connect the ESP32 and components.
2. Update WiFi credentials in `TrafficMonitor.ino`.
3. Upload the sketch to ESP32.
4. Open the Blynk app and run the template.
