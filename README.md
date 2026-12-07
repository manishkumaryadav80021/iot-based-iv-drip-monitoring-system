# IoT-Based IV Drip Monitoring System

**Major Project | B.Tech Computer Science and Engineering | 2025–2026**  
**Institution:** I.T.S Engineering College, Greater Noida

An ESP32-based academic prototype for monitoring IV drip drops and estimating the remaining fluid volume and time using load-cell measurements and flow-rate analysis.

> **Safety notice:** This is an academic prototype, not a certified medical device. It must not be used to control an infusion or make patient-care decisions.

## System architecture

![System architecture](images/system_architecture.png)

The load cell is mechanically connected between the IV stand and the IV bottle hanger, so it measures the bottle's total weight (bottle plus remaining fluid). The IR drop sensor is mounted around the drip chamber to detect drops.

## Main functions in the supplied ESP32 sketch

- Reads IR drop pulses on GPIO 4.
- Reads the load cell through the HX711 amplifier (DT: GPIO 32, SCK: GPIO 33).
- Smooths flow-rate readings using an exponential moving average and a rolling mean.
- Uses a simple linear-regression calculation on recent flow samples to predict the next flow-rate value.
- Estimates remaining time from the measured remaining weight and estimated flow rate.
- Displays flow, time and status on a 16x2 I2C LCD (configured at address `0x27`).
- Uses a buzzer on GPIO 5 for selected alert states.

**Not implemented in the supplied source code:** Wi-Fi, Blynk, cloud dashboard and remote notifications. These may appear in conceptual material but are not claimed as working features of this code.

## Hardware arrangement

- **Load cell:** between the IV stand and bottle hanger; measures total suspended bottle weight.
- **HX711:** amplifies/converts the load-cell signal for the ESP32.
- **IR drop sensor:** mounted at the drip chamber; detects individual drops.
- **ESP32:** processes the sensor readings and calculates flow and estimated remaining time.
- **LCD and buzzer:** provide local display and audible alerts.

See `images/equipment_overview.jpg` for an equipment overview.

## Repository structure

```text
.
├── src/
│   └── maincode.ino
├── calibration/
│   └── load_cell_calibration.ino
├── images/
│   ├── system_architecture.png
│   └── equipment_overview.jpg
├── docs/
│   └── Major_Project_Report_Public.pdf
└── README.md
```

## Arduino IDE setup

1. Install ESP32 board support in Arduino IDE.
2. Install the `HX711` library.
3. Install a compatible `LiquidCrystal_I2C` library.
4. Open `src/maincode.ino` and select the correct ESP32 board and serial port.
5. Check the wiring, sensor output polarity, LCD I2C address, drop-volume factor and thresholds against your actual hardware before powering the setup.

## Load-cell calibration

1. Open `calibration/load_cell_calibration.ino`.
2. Upload it to the ESP32 with the load cell and HX711 connected.
3. Tare with no load, then place a known reference mass.
4. Enter the known mass in grams in Serial Monitor (115200 baud) and note the calculated calibration factor.
5. Verify the factor with more than one known mass. Update `calibration_factor` in `src/maincode.ino` only after validation.

The supplied main sketch currently contains `calibration_factor = 762.63`; this is a project-specific value and must be calibrated for the actual load cell and mounting arrangement.

## Important assumptions and limitations

- The sketch uses an approximate `1 g = 1 mL` conversion. Bottle tare weight and actual fluid density are not separately accounted for in the supplied code.
- The linear regression predicts a future flow-rate value; remaining time is then calculated from estimated remaining volume divided by estimated flow.
- The configured drop-volume factor (`0.05 mL/drop`) and flow thresholds are code settings and need experimental verification; they are not clinical limits.
- Sensor polarity, mechanical stability, calibration and measurement accuracy need validation on the physical prototype.
- This repository does not provide clinical validation or independently verified accuracy results.

## Project documentation

The public-copy project report is in `docs/`. Personal email addresses and student roll numbers were redacted from the copy prepared for public sharing. Review the PDF visually before publishing, and ensure all team members agree to public release.

## Team

Hemant Kumar, Manish Kumar Yadav, Deeksha Kumari and Nishu Kumari  
I.T.S Engineering College, Greater Noida
