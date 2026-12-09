# ESP32 Deep Sleep Power Optimization

## Project Overview
This project demonstrates low-power IoT monitoring using the ESP32 deep-sleep feature. The ESP32 wakes up every 10 minutes, reads an analog sensor, sends the collected data to ThingSpeak through Wi-Fi, and returns to deep sleep to reduce power consumption.

## Components Used
- ESP32 Development Board
- Potentiometer (Analog Sensor Simulation)
- Battery (for hardware implementation)
- Jumper Wires

## Technologies Used
- Embedded C/C++
- ESP32 Deep Sleep
- Wi-Fi Communication
- ThingSpeak IoT Platform
- Wokwi Simulator

## Working Principle
1. ESP32 wakes up using its internal timer.
2. Reads the analog sensor value.
3. Establishes a Wi-Fi connection.
4. Uploads sensor data to ThingSpeak.
5. Disconnects Wi-Fi.
6. Enters deep sleep for 10 minutes.
7. Repeats the process after timer wake-up.

## Key Features
- Periodic sensor monitoring.
- Wireless cloud data transmission.
- Automatic timer-based wake-up.
- Low-power operation using deep sleep.
- Reduced unnecessary Wi-Fi activity.

## Applications
- Battery-powered IoT devices
- Remote environmental monitoring
- Smart agriculture
- Weather monitoring stations
- Remote industrial monitoring

## Expected Outcome
An ESP32-based low-power monitoring system that periodically collects and uploads sensor readings while minimizing unnecessary energy consumption.
