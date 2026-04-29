# Industrial Monitoring & Predictive Maintenance 🏭

![License](https://img.shields.io/badge/license-MIT-green.svg)
![Hardware](https://img.shields.io/badge/hardware-ESP32-blue)
![Protocol](https://img.shields.io/badge/protocol-MQTT-orange)

An intelligent, real-time industrial monitoring system designed to detect anomalies in factory environments using ESP32 edge nodes, vibration sensors, and gas detectors.

## 🌟 Overview
This project simulates an industrial setting where continuous monitoring is critical to prevent machine failure and hazardous gas leaks. The ESP32 constantly reads analog sensor values and uses a simple anomaly detection algorithm to determine if an alert needs to be triggered. When an anomaly is detected, it pushes a JSON payload via MQTT to a central backend.

## 🏗️ Architecture

```mermaid
graph LR
    A[Vibration Sensor] -->|Analog| B(ESP32 Node)
    C[Gas Sensor] -->|Analog| B
    B -->|WiFi / MQTT| D{Mosquitto Broker}
    D -->|Subscribe| E[Python Listener Backend]
    E -->|Push Data| F[(InfluxDB)]
    F -->|Visualize| G[Grafana Dashboard]
```

## 🛠️ Components
- **`src/main.cpp`**: The C++ firmware for the ESP32. Handles WiFi connectivity, MQTT publishing, and sensor thresholds.
- **`platformio.ini`**: PlatformIO configuration file managing dependencies like `PubSubClient`.
- **`backend/mqtt_listener.py`**: A Python script simulating the data ingestion layer that receives alerts and prepares them for database storage.

## 🚀 How to Run
1. Configure your WiFi SSID and Password in `main.cpp`.
2. Connect the ESP32 and flash the code using PlatformIO.
3. Start the MQTT broker on your local network.
4. Run `python backend/mqtt_listener.py` to start receiving real-time anomaly alerts.
