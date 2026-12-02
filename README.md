# IoT-Based Smart Light Monitoring and Automation System

## Project Overview

This project is an IoT-based smart lighting system developed using ESP32, an LDR sensor, LED, MQTT and Node-RED.

The system monitors surrounding light intensity and automatically controls an LED based on a predefined threshold value. Sensor readings and LED status are transmitted through MQTT and displayed on a Node-RED dashboard.

## Technologies Used

- ESP32
- LDR Sensor
- LED
- Arduino C++
- Wi-Fi
- MQTT Protocol
- Mosquitto MQTT Broker
- Node-RED
- Wokwi Simulation

## Working Principle

The ESP32 reads the LDR sensor value and compares it with a threshold of 2000.

- If the light value is below 2000, the LED turns ON.
- If the light value is 2000 or above, the LED turns OFF.

The sensor data is published every two seconds using MQTT.

## MQTT Configuration

- Broker: test.mosquitto.org
- Port: 1883
- Topic: capstone/smartlight/ldr-482279
- Publishing interval: 2 seconds

## Testing Results

| Condition | LDR Value | LED Status |
|---|---:|---|
| Bright Light | 2468 | OFF |
| Low Light | 1783 | ON |

## Features

- Automatic LED control
- Real-time light monitoring
- MQTT-based communication
- Node-RED dashboard
- Low-light and bright-light alerts

## Project Screenshots

See the `screenshots` folder for the circuit simulation, Serial Monitor and Node-RED results.

## Documentation

The complete project report is available in the `documentation` folder.



Wokwi

