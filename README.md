# 🌀 Wi-Fi Based Fan Controller with Temperature Monitoring

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP8266-blue?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/Sensor-DHT11-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/App-RemoteXY-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Category-IoT%20%2F%20Embedded-purple?style=for-the-badge" />
</p>

> An IoT-based embedded systems project that enables wireless control of a DC fan and real-time temperature monitoring via a smartphone application — built using the ESP8266 Wi-Fi module, DHT11 sensor, and RemoteXY.

---

## 📋 Table of Contents

- [Project Overview](#-project-overview)
- [Features](#-features)
- [Hardware Components](#-hardware-components)
- [Circuit Description](#-circuit-description)
- [Pin Connections](#-pin-connections)
- [How It Works](#-how-it-works)
- [DHT11 Sensor Protocol](#-dht11-sensor-protocol)
- [ESP8266 & Wi-Fi Standards](#-esp8266--wi-fi-standards)
- [RemoteXY App Interface](#-remotexy-app-interface)
- [Testing Procedure](#-testing-procedure)
- [Project Team](#-project-team)

---

## 🔍 Project Overview

This project demonstrates how **embedded systems**, **wireless communication**, and **IoT principles** can be combined to create a practical smart home solution. The ESP8266 operates as a standalone Wi-Fi Access Point — no external router needed. A smartphone connects directly to it and uses the **RemoteXY** mobile app to control the fan and monitor temperature in real time.

---

## ✨ Features

| Feature | Description |
|---|---|
| 📡 **Remote ON/OFF Control** | Toggle the fan from anywhere within Wi-Fi range |
| 🌡️ **Real-time Temperature Monitoring** | Live ambient temperature readings via DHT11 |
| 🔔 **Temperature Status Feedback** | Clear status messages: *Normal* or *High* |
| 📱 **Mobile App Interface** | Intuitive control via the RemoteXY smartphone app |
| 🔌 **No Router Required** | ESP8266 creates its own Wi-Fi Access Point |

---

## 🔧 Hardware Components

| Component | Role |
|---|---|
| **ESP8266 Wi-Fi Module** | Core wireless communication — acts as Wi-Fi AP and handles TCP/IP stack |
| **Arduino UNO** | Main controller — processes sensor data and sends control signals |
| **DHT11 Temperature Sensor** | Measures ambient temperature and humidity digitally |
| **DC Fan** | The actuator — controlled ON/OFF by the system |
| **Relay Module** | Provides electrical isolation between the MCU and the fan (reserved for future use) |
| **Power Supply** | Delivers 3.3V to ESP8266 & DHT11, 5V to Arduino |

---

## 🔌 Circuit Description

```
┌──────────────┐       UART / GPIO       ┌────────────────┐
│   Arduino    │ ◄─────────────────────► │   ESP8266      │
│   (UNO)      │                         │   (Wi-Fi AP)   │
└──────┬───────┘                         └────────────────┘
       │ Digital Read
       ▼
┌──────────────┐
│    DHT11     │  ── Signal → GPIO3 (ESP8266 RX repurposed)
│   Sensor     │  ── VCC   → 3.3V
└──────────────┘  ── GND   → Common GND

Fan ◄──── Relay (load isolation) ◄──── Arduino Digital Pin
```

- **ESP8266** handles all Wi-Fi operations and communicates with RemoteXY.
- **Arduino** manages system logic, reads DHT11 data, and drives the relay/fan.
- **DHT11** delivers a 40-bit digital data packet on a single wire.
- **Relay** isolates the low-voltage MCU circuit from the fan circuit (safety layer).

---

## 📌 Pin Connections

| Connection | Description |
|---|---|
| `GPIO3 (ESP8266 RX)` → DHT11 Data | Repurposed as digital input for DHT11 single-wire protocol |
| `3.3V` → ESP8266 VCC + DHT11 VCC | Stable 3.3V supply required for both components |
| `GND` → All Components | Common ground reference for signal integrity |

> ⚠️ The ESP8266 is a **3.3V logic** device. Do **not** connect it directly to 5V signals without a level shifter.

---

## ⚙️ How It Works

1. The **ESP8266** boots in **Access Point (AP) mode**, broadcasting its own Wi-Fi network.
2. The **Arduino** reads temperature data from the **DHT11** and forwards it to the ESP8266.
3. The **RemoteXY app** on the user's smartphone connects to the ESP8266's network.
4. The app displays live temperature and lets the user toggle the fan ON/OFF.
5. If the temperature exceeds a threshold, the status indicator changes to **"High"** and the fan can be triggered automatically or manually.

---

## 📡 DHT11 Sensor Protocol

The DHT11 transmits a **40-bit data packet** over a single-wire protocol, structured as five 8-bit bytes:

```
[ Humidity Integer ] [ Humidity Decimal ] [ Temp Integer ] [ Temp Decimal ] [ Checksum ]
      8 bits               8 bits             8 bits           8 bits          8 bits
```

- **Checksum** = sum of the first four bytes → used for error detection.
- The microcontroller decodes this stream and extracts temperature (°C) and humidity (%) values.
- Digital output avoids analog noise issues common with simpler sensors.

---

## 📶 ESP8266 & Wi-Fi Standards

The ESP8266 supports the following IEEE 802.11 standards:

| Standard | Max Data Rate | Modulation |
|---|---|---|
| 802.11b | 11 Mbps | DSSS (DBPSK / DQPSK) |
| 802.11g | 54 Mbps | OFDM (BPSK, QPSK, QAM) |
| 802.11n | >100 Mbps | OFDM + MIMO + Channel Bonding |

**Default: 802.11n** — automatically selected for best performance.

### Why OFDM?

OFDM (Orthogonal Frequency Division Multiplexing) splits the data stream across many narrowband orthogonal subcarriers, which:
- Reduces **Inter-Symbol Interference (ISI)**
- Improves **multipath fading** resistance
- Enables adaptive modulation: **BPSK → QPSK → 16-QAM → 64-QAM** based on channel quality

---

## 📱 RemoteXY App Interface

The RemoteXY mobile app provides a custom control panel with:

- 🔘 **Fan ON/OFF toggle switch**
- 🌡️ **Live temperature value display**
- 🔴🟢 **Circular indicator** for temperature status
- 💬 **Status messages**: `Normal` / `High`

Connect your smartphone to the ESP8266's Wi-Fi network, open RemoteXY, and the interface loads automatically.

---

## 🧪 Testing Procedure

```
Step 1 — Power Up
  └─ Connect all components and apply power to the circuit.

Step 2 — Connect to ESP8266 Wi-Fi
  └─ On your smartphone, find and connect to the ESP8266's broadcasted network.

Step 3 — Open RemoteXY App
  └─ Launch RemoteXY and select the configured fan controller interface.

Step 4 — Control & Monitor
  └─ Toggle the fan ON/OFF and observe real-time temperature readings and status.
```

---

## 👨‍💻 Project Team

| Name | Role |
|---|---|
| Zeyad Bilal | Team Member |
| Mohad Mohamed | Team Member |
| Yousef Mohamed | Team Member |
| Ahmed Mostafa | Team Member |

**Supervisor:** Shimaa Sayed  
**Course:** Embedded Systems  
**Faculty:** Shoubra Faculty of Engineering, Benha University

---

<p align="center">
  Made with ❤️ for Embedded Systems | Academic Year 2025/2026
</p>
