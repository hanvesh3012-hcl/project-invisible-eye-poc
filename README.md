
# Project Invisible Eye — Offline V2I Blind-Curve & Speed Alert System

**Hackathon:** Road Safety Hackathon 2027 (CoERS, IIT Madras & PanIIT Alumni India)  
**Theme:** Theme 1 — Safer Speeds on Rural Roads and Highways  

## Overview
**Project Invisible Eye** is a zero-internet Vehicle-to-Infrastructure (V2I) alert system designed for rural blind curves, hairpin bends, and low-visibility ghat roads. It detects approaching vehicles, warns oncoming traffic on the opposite side of the curve using high-visibility LEDs and buzzers, and logs live traffic telemetry to a local offline web dashboard (`192.168.4.1`) with zero cellular or cloud dependency.

This repository contains the **working hardware Proof of Concept (PoC)** verifying real-time ultrasonic vehicle detection, visual alerting, and the offline ESP32-hosted live web logger.

---

## Hardware Wiring (Working PoC)
The current PoC runs on a single ESP32 Dev Module and a 3.3V-compatible HC-SR04 ultrasonic sensor (eliminating the need for a 5V-to-3.3V voltage divider on the ECHO pin).

| HC-SR04 Pin | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **VCC** | `3.3V` | Power (3.3V logic-safe) |
| **GND** | `GND` | Common Ground |
| **TRIG** | `GPIO 5` | Ultrasonic Trigger |
| **ECHO** | `GPIO 18` | Ultrasonic Echo Return |
| *Onboard LED* | `GPIO 2` | Visual Alert Indicator |

---

## How to Build & Run This PoC
1. **Wire the hardware** according to the pinout table above.
2. Open `InvisibleEye_PoC.ino` in **Arduino IDE** (with the ESP32 board package installed).
3. Select **Board:** `ESP32 Dev Module` and your active **COM Port**, then click **Upload**.
4. On your laptop or smartphone, connect to the ESP32's offline Wi-Fi hotspot:
   * **SSID:** `InvisibleEye_Test`
   * **Password:** `12345678`
   *(Note: If testing on a phone, turn off Mobile Data so the device stays on the local ESP32 network.)*
5. Open a browser and navigate to **`http://192.168.4.1`**.
6. Move an object (hand or scale model vehicle) within **25 cm** of the ultrasonic sensor. The ESP32 onboard LED triggers immediately, and the live distance, vehicle count, and timestamped alert log update automatically every 500 ms.

---

## Bill of Materials (BOM)

### Current Scale PoC (Verified)
| Component | Qty | Est. Cost (INR) |
| :--- | :---: | :--- |
| ESP32 Dev Module | 1 | ₹350 |
| HC-SR04 Ultrasonic Sensor (3.3V compatible) | 1 | ₹80 |
| Jumper Wires & Breadboard | 1 set | ₹100 |
| **Total PoC Cost** | | **₹530** |

### Planned Full Dual-Node Field Architecture (Per Blind Curve)
* **2x ESP32 Nodes (Node A & Node B)** + **2x SX1278 433 MHz LoRa Transceivers** for long-range peer-to-peer alerting without internet.
* **Dual-Sensor Directional Gates** (Outer + Inner sensors) to filter out exiting vehicles and calculate approach speed ($\text{Speed} = \Delta d / \Delta t$).
* **DHT22 Sensor** to detect dense fog/high humidity and switch alerts to high-penetration
