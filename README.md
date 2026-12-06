# 🤖 MiniKame 8-DOF Quadruped Robot

An 8-DOF (Degrees of Freedom) bio-mimetic quadruped robot powered by an ESP32 microcontroller and a PCA9685 16-channel PWM driver. Features dual-rail isolated power architecture and wireless control over a local Wi-Fi web interface.

---

## 📸 Hardware Build & Testing

### 🎥 Robot Walking Demo
https://github.com/user-attachments/assets/f098f178-947c-41d6-a2fd-da092de25a66

### Assembled Prototype & Bench Testing
| Fully Assembled Robot | ESP32 Power & Pinout | Bench Test & Calibration |
| :---: | :---: | :---: |
| <img src="assets/7.jpg" alt="MiniKame Assembled" width="240"/> | <img src="assets/2.jpg" alt="ESP32 Wiring" width="240"/> | <img src="assets/3.jpg" alt="Bench Testing Setup" width="240"/> |

---

## 📌 Project Overview
* **Oscillator Gait Engine:** Bio-mimetic trigonometric sine-wave locomotion coordinating hip and knee servos for continuous trot and turn gaits.
* **Isolated Power Architecture:** Powered by a dual 18650 Li-ion battery pack with dedicated buck converters to supply 6V to high-torque servos while isolating the ESP32 5V logic rail to prevent brownouts.
* **Wireless Web Control:** Hosted ESP32 SoftAP Web Server serving an HTML/CSS/JavaScript interface with asynchronous HTTP fetch requests for zero-latency directional commands.

---

## 🛠️ Tech Stack & Hardware Components
* **Microcontroller:** ESP32 (Xtensa Dual-Core 32-bit LX6)
* **Motor Driver:** PCA9685 16-Channel 12-bit PWM I2C Driver
* **Actuators:** 8x Micro Servos (SG90 / MG90S)
* **Power Supply:** 2x 18650 Li-ion Batteries + Buck Converters + Decoupling Capacitor
* **Firmware:** C / C++ (Arduino ESP32 Core Framework)
* **Web UI:** HTML5, CSS3, JavaScript (Fetch API)

---

## 📁 Repository Structure
