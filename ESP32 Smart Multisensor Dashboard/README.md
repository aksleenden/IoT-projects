# ESP32 IoT Multisensor System

A complete IoT multisensor system built with ESP32 microcontroller, featuring real-time environmental monitoring, MQTT communication, cloud integration, and a web-based control dashboard.

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-blue)](https://platformio.org/)
[![MQTT](https://img.shields.io/badge/Protocol-MQTT-orange)](https://mqtt.org/)
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

---

## 📋 Overview

This project implements a **smart IoT multisensor system** using the **ESP32 microcontroller** that monitors:

- 🌡️ **Temperature** & **Humidity** (DHT22 sensor)
- 🏃 **Motion Detection** (PIR sensor)
- 💡 **Ambient Light** (LDR photoresistor)

The system features **four operational modes** for controlling a relay-connected device, with real-time data visualization through a web dashboard. An RGB LED provides instant visual feedback of the current operating mode.

---

## 🎯 Features

- ✅ **Multi-Sensor Integration** - Temperature, humidity, motion, and light sensors
- ✅ **Four Operational Modes** - Manual, Auto PIR, Auto LDR, and Combined Auto
- ✅ **Real-time MQTT Communication** - Bidirectional data flow between ESP32 and dashboard
- ✅ **Cloud-Based Infrastructure** - DigitalOcean hosted Mosquitto MQTT broker
- ✅ **Web Dashboard** - Responsive control panel built with vanilla JavaScript
- ✅ **RGB LED Indicator** - Visual mode status (White/Green/Red/Blue)
- ✅ **Wokwi Simulation** - Complete virtual hardware simulation for testing
- ✅ **Modular Architecture** - Clean separation between hardware, firmware, and interface

---

## 🎬 Operational Modes

| Mode               | Trigger Condition     | RGB LED  | Description                                  |
| ------------------ | --------------------- | -------- | -------------------------------------------- |
| **Manual**         | User button press     | ⚪ White | Direct relay ON/OFF control via dashboard    |
| **Auto PIR**       | Motion detected       | 🟢 Green | Relay activates when movement is detected    |
| **Auto LDR**       | Light below threshold | 🔴 Red   | Relay activates in low-light conditions      |
| **Auto PIR + LDR** | Motion AND low light  | 🔵 Blue  | Relay activates when both conditions are met |

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────┐
│         WEB DASHBOARD (Browser)         │
│     HTML5 | CSS3 | JavaScript          │
│        Paho MQTT.js Client             │
└────────────┬────────────────────────────┘
             │ MQTT over WebSocket (Port 9001)
             ▼
┌─────────────────────────────────────────┐
│    DIGITALOCEAN CLOUD SERVER           │
│       Ubuntu 22.04 LTS                 │
│    Mosquitto MQTT Broker v2.0+         │
└────────────┬────────────────────────────┘
             │ Standard MQTT (Port 1883)
             ▼
┌─────────────────────────────────────────┐
│       ESP32 MICROCONTROLLER             │
│  ┌────────┐ ┌──────┐ ┌──────┐ ┌──────┐│
│  │ DHT22  │ │ PIR  │ │ LDR  │ │Relay ││
│  └────────┘ └──────┘ └──────┘ └──────┘│
│            ┌──────────┐                │
│            │ RGB LED  │                │
│            └──────────┘                │
└─────────────────────────────────────────┘
```

---

## 🔧 Hardware Components

| Component              | Model               | Quantity | Purpose                          |
| ---------------------- | ------------------- | -------- | -------------------------------- |
| Microcontroller        | ESP32 DevKit V4     | 1        | Central processing with WiFi/BLE |
| Temperature & Humidity | DHT22 (AM2302)      | 1        | Environmental sensing            |
| Motion Sensor          | HC-SR501 PIR        | 1        | Motion detection                 |
| Light Sensor           | LDR + 10kΩ Resistor | 1        | Ambient light measurement        |
| Relay Module           | 5V Single Channel   | 1        | Device control switch            |
| RGB LED                | Common Cathode      | 1        | Mode status indicator            |
| Resistors              | 220Ω                | 3        | LED current limiting             |

### Pin Connections

| ESP32 GPIO | Component       | Function                   |
| ---------- | --------------- | -------------------------- |
| GPIO 15    | DHT22           | Temperature/Humidity data  |
| GPIO 14    | PIR Sensor      | Motion detection input     |
| GPIO 34    | LDR             | Analog light sensor (ADC1) |
| GPIO 27    | Relay Module    | Control signal output      |
| GPIO 25    | RGB LED - Red   | PWM control                |
| GPIO 26    | RGB LED - Green | PWM control                |
| GPIO 33    | RGB LED - Blue  | PWM control                |

---

## 📡 MQTT Topic Structure

### Sensor Data (ESP32 → Dashboard)

| Topic                | Data Type | Range            | Update Interval |
| -------------------- | --------- | ---------------- | --------------- |
| `sensor/temperature` | Float     | -40 to 80 °C     | 2 seconds       |
| `sensor/humidity`    | Float     | 0 to 100 %       | 2 seconds       |
| `sensor/motion`      | Integer   | 0 (no) / 1 (yes) | On change       |
| `sensor/luminosity`  | Integer   | 0 to 4095        | 2 seconds       |

### Status Feedback (ESP32 → Dashboard)

| Topic          | Values                                              | Purpose                     |
| -------------- | --------------------------------------------------- | --------------------------- |
| `status/relay` | "ON" / "OFF"                                        | Relay state confirmation    |
| `status/mode`  | "manual" / "auto_pir" / "auto_ldr" / "auto_pir_ldr" | Mode confirmation           |
| `status/esp32` | JSON                                                | Device health, uptime, RSSI |

### Control Commands (Dashboard → ESP32)

| Topic                   | Values                                              | Purpose                   |
| ----------------------- | --------------------------------------------------- | ------------------------- |
| `control/mode`          | "manual" / "auto_pir" / "auto_ldr" / "auto_pir_ldr" | Set operational mode      |
| `control/relay`         | "ON" / "OFF"                                        | Manual relay control      |
| `control/threshold/ldr` | 0-4095                                              | Set LDR trigger threshold |

---

## 💻 Technology Stack

### ESP32 Firmware

- **Language:** C/C++ (Arduino Framework)
- **Build System:** PlatformIO
- **Key Libraries:** PubSubClient, DHT Sensor Library, Adafruit Unified Sensor

### Web Dashboard

- **Frontend:** HTML5, CSS3, Vanilla JavaScript
- **MQTT Client:** Eclipse Paho MQTT.js v1.0.1
- **Design:** Responsive, mobile-friendly UI

### Cloud Infrastructure

- **Provider:** DigitalOcean
- **OS:** Ubuntu 22.04 LTS
- **Broker:** Eclipse Mosquitto 2.0+
- **Protocols:** MQTT (1883) + WebSocket MQTT (9001)

### Development Tools

- **IDE:** Visual Studio Code + Arduino IDE
- **Version Control:** Git & GitHub
- **Simulation:** Wokwi (Online + VS Code Extension)
- **Testing:** MQTT Explorer, Serial Monitor, Browser DevTools

---

## 🚀 Getting Started

### Prerequisites

- ESP32 DevKit board
- DHT22, PIR, LDR sensors
- Relay module and RGB LED
- PlatformIO IDE (VS Code extension) or Arduino IDE
- DigitalOcean account (or use public MQTT broker for testing)
- Git installed

## 🖥️ Wokwi Simulation

This project includes a complete Wokwi simulation for testing without physical hardware.

### Running the Simulation

1. Install the **Wokwi VS Code Extension**
2. Open the project in VS Code
3. Build the project: `pio run -e wokwi`
4. Press `F1` → **Wokwi: Start Simulator**
5. The virtual circuit will start with all sensors

### Simulation Files

- `diagram.json` - Circuit wiring and component layout
- `wokwi.toml` - Simulation configuration

---

## 📁 Project Structure

```
esp32-multisensor/
├── src/
│   └── main.cpp                    # ESP32 firmware
├── dashboard/
│   └── index.html                  # Web control panel
├── platformio.ini                  # PlatformIO configuration
├── wokwi.toml                      # Wokwi simulation config
├── diagram.json                    # Circuit diagram
├── mosquitto/
│   └── websocket.conf              # MQTT broker config
├── LICENSE
└── README.md
```

---

## 👤 Author

**Qodirov Ibrohim**

- Computer Engineering Department
- Turin Polytechnic University in Tashkent

---

## 🙏 Acknowledgments

- **Supervisor:** Senior Professor Maqsudjon Usmonov for guidance and support
- **Institution:** Turin Polytechnic University in Tashkent
- **Libraries:** PubSubClient by Nick O'Leary, DHT Library by Adafruit
- **Tools:** PlatformIO, Wokwi, DigitalOcean, Mosquitto

---

**Built with ❤️ as part of the IoT Internship Program at Turin Polytechnic University in Tashkent**
