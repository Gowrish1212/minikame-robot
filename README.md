# 🤖 MiniKame 8-DOF Quadruped Robot

An 8-DOF (Degrees of Freedom) bio-mimetic quadruped robot powered by an ESP32 microcontroller and a PCA9685 16-channel PWM driver. Features dual-rail isolated power architecture and wireless control over a local Wi-Fi web interface.

---


### Fully Assembled Robot
<p align="center">
  <img src="assets/7.jpg" alt="MiniKame Assembled" width="320"/>
</p>


### 🎥 Robot Walking Demo
[![Watch MiniKame Walking Demo](assets/7.jpg)](https://youtu.be/YOUR_VIDEO_ID)
> *Click the image above to watch the robot walking demo video.*



### Hardware Wiring & Bench Calibration
| ESP32 Soldered Pinout & Power Rail | Bench Calibration with PCA9685 & 8 Servos |
| :---: | :---: |
| <img src="assets/2.jpg" alt="ESP32 Wiring" width="260"/> | <img src="assets/3.jpg" alt="Bench Testing Setup" width="260"/> |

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
