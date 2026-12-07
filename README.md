
# IoT-Based IV Drip Monitoring System

**Major Project | B.Tech Computer Science and Engineering | 2025–2026**

**Institution:** I.T.S Engineering College, Greater Noida

## Project Overview

An ESP32-based smart IV drip monitoring system designed to monitor IV fluid levels, detect individual drops, calculate flow rate, and estimate remaining fluid volume and time using sensor data and Linear Regression.

> **Safety Notice:** This is an academic prototype, not a certified medical device. It must not be used for patient-care decisions.

## System Architecture

![System Architecture](images/system_architecture.png)

## Hardware Setup

![Equipment Overview](images/equipment_overview.jpg)

### Hardware Components

- **ESP32:** Main microcontroller for sensor data processing.
- **Load Cell:** Connected between the IV stand and bottle hanger to measure the total weight of the IV bottle.
- **HX711 Amplifier:** Interfaces the load cell with ESP32.
- **IR Drop Sensor:** Mounted around the drip chamber to detect individual drops.
- **16x2 I2C LCD:** Displays flow rate, remaining time, and system status.
- **Buzzer:** Generates alerts for selected abnormal conditions.

## Key Features

- Real-time IV drop detection and counting.
- Remaining fluid estimation using load cell measurements.
- Flow rate calculation.
- Sensor data smoothing using Exponential Moving Average.
- Linear Regression-based flow rate prediction.
- Estimated remaining fluid time calculation.
- LCD-based real-time monitoring.
- Buzzer alerts for abnormal conditions.

## Technologies Used

- ESP32
- Embedded C/C++
- Arduino IDE
- IR Drop Sensor
- Load Cell
- HX711 Amplifier
- 16x2 I2C LCD
- Linear Regression
- Exponential Moving Average

## Working Principle

1. The load cell measures the total weight of the suspended IV bottle.
2. The HX711 amplifier sends the load cell readings to the ESP32.
3. The IR sensor detects and counts individual drops in the drip chamber.
4. ESP32 processes the sensor data and calculates the flow rate.
5. Linear Regression is used to predict the next flow-rate value.
6. The system estimates the remaining fluid volume and time.
7. Results are displayed on the LCD, with buzzer alerts for selected conditions.

## Repository Structure

```text
iot-based-iv-drip-monitoring-system/
│
├── src/
│   └── maincode.ino
│
├── calibration/
│   └── load_cell_calibration.ino
│
├── images/
│   ├── system_architecture.png
│   └── equipment_overview.jpg
│
├── docs/
│   └── projectreport.pdf
│
├── README.md
└── .gitignore
```

## Installation and Setup

1. Install Arduino IDE.
2. Install ESP32 board support.
3. Install the HX711 library.
4. Install a compatible LiquidCrystal_I2C library.
5. Open `src/maincode.ino`.
6. Select the appropriate ESP32 board and COM port.
7. Verify sensor connections and load cell calibration before testing.

## Load Cell Calibration

The separate calibration program is available in:

`calibration/load_cell_calibration.ino`

Upload this program to the ESP32, use a known reference weight, and calculate the calibration factor. Verify the calibration before using it in the main program.

## Important Notes

- Remaining fluid estimation uses an approximate weight-to-volume conversion.
- Load cell calibration and sensor accuracy require experimental validation.
- Wi-Fi, Blynk and cloud notifications are not implemented in the supplied source code.
- This project is an academic prototype and has not been clinically validated.

## Project Team

- Hemant Kumar
- Manish Kumar Yadav
- Deeksha Kumari
- Nishu Kumari

**Institution:** I.T.S Engineering College, Greater Noida

**Academic Year:** 2025–2026
