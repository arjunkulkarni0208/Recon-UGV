# Recon-UGV

**Gyroscopic Gesture-Controlled Teleoperated Post-Disaster Reconnaissance Unmanned Ground Vehicle**

![Recon-UGV Prototype](visualised-image.png)

## Overview

**Recon-UGV** is a wireless, gesture-controlled unmanned ground vehicle designed for teleoperated reconnaissance in hazardous or post-disaster environments where direct human entry is unsafe.

Originally developed as a course project for **Sensors and Actuators**, this repository is now being expanded into a modular platform for low-latency remote inspection, survivor/motion detection, and live visual feedback.

---

## System Architecture

The platform is split into a handheld wearable/tilt controller and an onboard rover subsystem communicating over **ESP-NOW**:

1. **Gesture Controller (`M5C-Recon-UGV-Bot.ino`)**
   - Runs on an **M5Stack / M5StickC** unit using `M5Unified`.
   - Samples onboard IMU accelerometer axes (`M5.Imu.getAccel`) to compute **pitch** and **roll** angles in degrees.
   - Transmits `{gyroX, gyroY, gyroZ}` packets wirelessly to the rover over ESP-NOW.
   - Displays a real-time smoothed tilt indicator and angle readout on the landscape LCD, with long-press power-off support (`1.5 s` hold on `BtnPWR`).

2. **Rover Mobility & Motor Control (`ESP32_Recon-UGV_Bot.ino`)**
   - Runs on an **ESP32** in Wi-Fi Station mode (`WIFI_STA`) listening for ESP-NOW packets (`OnDataRecv`).
   - Maps incoming tilt values (`turn_val = 4 * roll`, `forw_val = -4 * pitch`) into differential drive commands:
     - **Turn Right / Left** when `|turn_val| > 150`
     - **Forward / Backward** with PWM speed clamping (`0–255`) when `|forw_val| > 60`
     - **Stop** within the neutral deadzone
   - Drives a dual-motor chassis via an **L298N** H-bridge motor driver.

3. **Auxiliary Sensor / Camera Module (`CAM-Recon-UGV-Bot.ino`)**
   - Currently holds a standalone **HC-SR501 PIR motion sensor** sketch (`PIR_PIN = 2`, `LED_PIN = 13`) with a 30-second ambient IR calibration warm-up and serial motion state logging.
   - Serves as the starting point for integrating live **ESP32-CAM** streaming and environmental/life-sign sensing into the rover payload.

---

## Hardware Components

- **Controller:** M5StickC / M5Unified-compatible ESP32 device with onboard IMU and display
- **Rover MCU:** ESP32 development board
- **Camera Module:** ESP32-CAM with external antenna (mounted on the front chassis)
- **Motor Driver:** L298N dual H-bridge module
- **Drivetrain:** 2WD acrylic chassis with dual DC gear motors and front caster wheel
- **Power:** Dual 18650 Li-ion battery pack
- **Sensors:** HC-SR501 PIR motion sensor (experimental/auxiliary module)

### ESP32 Motor Pinout (`ESP32_Recon-UGV_Bot.ino`)

| Signal | ESP32 GPIO | Function |
| :--- | :--- | :--- |
| `L1` | `26` | Left motor direction 1 |
| `L2` | `27` | Left motor direction 2 |
| `R1` | `33` | Right motor direction 1 |
| `R2` | `25` | Right motor direction 2 |
| `PWM` | `32` | Motor speed PWM |
| Aux PWM | `12` | Secondary PWM output pin (reserved for dual-channel L298N control) |

---

## Repository Contents

| File | Description |
| :--- | :--- |
| [`M5C-Recon-UGV-Bot.ino`](M5C-Recon-UGV-Bot.ino) | M5Unified IMU gesture transmitter with ESP-NOW and live display feedback |
| [`ESP32_Recon-UGV_Bot.ino`](ESP32_Recon-UGV_Bot.ino) | ESP32 ESP-NOW receiver and L298N differential motor controller |
| [`CAM-Recon-UGV-Bot.ino`](CAM-Recon-UGV-Bot.ino) | HC-SR501 PIR motion detection sketch (precursor to integrated payload firmware) |
| [`visualised-image.png`](visualised-image.png) | Hardware prototype render/photo |

---

## Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (or PlatformIO)
- ESP32 Arduino Core (v3.x callback signature is used for `esp_now_register_send_cb` and `esp_now_register_recv_cb`)
- [`M5Unified`](https://github.com/m5stack/M5Unified) library (for `M5C-Recon-UGV-Bot.ino`)

### Setup & Flashing

1. **Find the Rover ESP32 MAC Address**
   - Flash a quick MAC-address reader or inspect `WiFi.macAddress()` on the rover ESP32.
2. **Configure the Transmitter**
   - Open [`M5C-Recon-UGV-Bot.ino`](M5C-Recon-UGV-Bot.ino) and update `broadcastAddress[]` with your rover ESP32's MAC address:
     ```cpp
     uint8_t broadcastAddress[] = {0x68, 0x09, 0x47, 0x5E, 0xCB, 0xEC};
     ```
   - Flash [`M5C-Recon-UGV-Bot.ino`](M5C-Recon-UGV-Bot.ino) to your M5 device.
3. **Flash the Rover**
   - Wire the ESP32 and L298N according to the pinout table above.
   - Flash [`ESP32_Recon-UGV_Bot.ino`](ESP32_Recon-UGV_Bot.ino) to the rover ESP32.
4. **Operate**
   - Power on both units. Tilt the controller forward/backward for throttle and left/right for steering. Hold the M5 power button for 1.5 seconds to shut down the controller.

---

## Roadmap (Beyond the Course Project)

- [ ] **ESP32-CAM Live Video Feed:** Replace the placeholder sketch in `CAM-Recon-UGV-Bot.ino` with Wi-Fi MJPEG/RTSP streaming for real-time FPV reconnaissance.
- [ ] **Integrated Sensor Telemetry:** Send PIR motion, gas/air-quality, temperature, and ultrasonic distance readings back to the operator via bidirectional ESP-NOW.
- [ ] **Independent Left/Right PWM Mixing:** Implement smooth proportional arcade/tank steering instead of fixed full-speed turns.
- [ ] **Failsafe Watchdog:** Automatically stop motors if ESP-NOW packets time out (signal loss protection).
- [ ] **Chassis & Power Upgrades:** Move from breadboard prototyping to a soldered PCB/perfboard with regulated power distribution and ruggedized tires.
