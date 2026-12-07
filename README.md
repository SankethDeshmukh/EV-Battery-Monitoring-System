# EV Battery Monitoring System ⚡
An IoT-based EV Battery Monitoring System developed using **ESP32** for real-time monitoring of battery voltage, current, power, and temperature. The system integrates multiple sensors, an LCD display, visual and audible alerts, and a Wi-Fi-based web dashboard for live battery parameter monitoring.

## 📌 Project Overview

Electric vehicle batteries require continuous monitoring to observe their operating conditions and identify abnormal voltage and temperature levels.

This project implements an ESP32-based monitoring system that collects battery parameters using dedicated sensors and displays the information locally through an LCD and remotely through a web dashboard.

The system also provides LED indications and buzzer alerts when the measured battery voltage or temperature exceeds the configured limits.

## 🎯 Objectives

- Monitor EV battery voltage, current, power, and temperature in real time.
- Develop an IoT-based monitoring dashboard using ESP32.
- Provide visual and audible alerts for abnormal battery conditions.
- Display battery parameters through an LCD interface.
- Implement a MOSFET interface as part of the hardware system.

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main controller and Wi-Fi connectivity |
| INA219 | Current, voltage, and power monitoring |
| DS18B20 | Battery temperature measurement |
| Voltage Sensor | Battery voltage measurement |
| MOSFET Module | Switching interface |
| 16×2 I2C LCD | Local parameter display |
| Green LED | Normal operating indication |
| Red LED | Warning indication |
| Buzzer | Audible alert |
| Connecting Wires | Hardware connections |

## 💻 Software & Technologies

- Arduino IDE
- Embedded C/C++
- ESP32
- HTML
- CSS
- JavaScript
- Wi-Fi Access Point
- HTTP Web Server
- JSON API

### Required Arduino Libraries

- WiFi.h
- WebServer.h
- Wire.h
- Adafruit_INA219
- LiquidCrystal_I2C
- OneWire
- DallasTemperature

## ⚙️ Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| Voltage Sensor | GPIO 34 |
| DS18B20 Data | GPIO 4 |
| Buzzer | GPIO 25 |
| Red LED | GPIO 26 |
| Green LED | GPIO 27 |
| MOSFET Signal | GPIO 18 |
| I2C SDA | GPIO 21 |
| I2C SCL | GPIO 22 |

**Note:** The INA219 and LCD communicate through the I2C interface.

## 🔄 Working Principle

1. **Data Acquisition:** The ESP32 collects battery voltage readings from the voltage sensor and current, bus voltage, and power readings from the INA219.

2. **Temperature Monitoring:** The DS18B20 sensor measures battery temperature.

3. **Data Processing:** The ESP32 processes the sensor readings and checks them against predefined voltage and temperature limits.

4. **LCD Display:** The measured battery voltage, current, and temperature are displayed on the LCD.

5. **Alert System:** The red LED and buzzer activate when the battery voltage or measured temperature exceeds the configured limits. The green LED indicates that the readings are within those limits.

6. **IoT Dashboard:** The ESP32 creates its own Wi-Fi access point and hosts a web dashboard that displays live battery parameters.

## 🌐 Web Dashboard

The project includes a built-in web dashboard hosted directly on the ESP32.

**Dashboard Features:**
- Live battery voltage monitoring.
- Current measurement.
- Power measurement.
- INA219 bus voltage display.
- Battery temperature monitoring.
- Battery status indication.
- INA219 sensor connection status.
- Automatic data refresh every second.

### How to Access the Dashboard

1. Power ON the ESP32.
2. Connect your mobile phone or laptop to the ESP32 Wi-Fi network.
3. Open a web browser.
4. Enter the ESP32 access point IP address: `192.168.4.1`.
5. The EV Battery Monitoring Dashboard will appear.
6. Monitor the battery parameters in real time.

The dashboard uses an HTTP server and a JSON API endpoint (`/api`) to transfer sensor readings to the web interface.

## 🚨 Alert Conditions

The current firmware uses the following configured limits:

| Parameter | Configured Limit |
|---|---|
| Low Battery Voltage | Below 6.4 V |
| High Battery Voltage | Above 8.4 V |
| High Temperature | Above 45°C |

**Normal Condition:**
- Green LED ON.
- Red LED OFF.
- Buzzer OFF.

**Alert Condition:**
- Red LED ON.
- Green LED OFF.
- Buzzer ON.

These are firmware thresholds and should be adjusted according to the actual battery chemistry, pack configuration, and manufacturer specifications.

## 🔌 MOSFET Interface

The system includes a MOSFET module connected to ESP32 GPIO 18.

In the current firmware, the MOSFET signal is maintained LOW as a safety lock. Automatic battery disconnection through the MOSFET is not enabled in this version.

## 📂 Project Structure

```text
EV-Battery-Monitoring-System/
│
├── EV_Battery_Monitoring_System.ino
│
├── Images/
│   ├── hardware_setup.jpg
│   ├── lcd_display.jpg
│   └── dashboard.jpg
│
├── Circuit/
│   └── circuit_diagram.png
│
├── Documentation/
│   └── project_report.pdf
│
└── README.md
```

## 🚀 Future Improvements

- Implement State of Charge (SoC) estimation.
- Add battery State of Health (SoH) monitoring.
- Introduce data logging and historical analysis.
- Implement configurable battery protection thresholds.
- Develop automatic fault detection and battery isolation with a properly designed protection circuit.
- Extend the system for multi-cell battery monitoring.

## 🎓 Applications

- Electric Vehicle Battery Monitoring
- Battery Testing and Analysis
- Battery Research Laboratories
- Educational Embedded Systems Projects
- IoT-Based Battery Monitoring Applications

## ⚠️ Safety Disclaimer

This project is an educational battery monitoring prototype and is not a certified Battery Management System (BMS).

The configured voltage limits, sensor scaling, and protection mechanisms must be validated for the actual battery pack. The current MOSFET implementation does not provide automatic battery isolation. Appropriate independent battery protection, fusing, and safe electrical isolation are necessary for practical EV applications.

## 👨‍💻 Project Information

**Project Name:** EV Battery Monitoring System

**Controller:** ESP32

**Domain:** Embedded Systems | IoT | Electric Vehicles

**Programming Language:** Embedded C/C++

---

⭐ If you find this project interesting, consider giving this repository a star!

**Developed as an Embedded Systems and IoT project.**
