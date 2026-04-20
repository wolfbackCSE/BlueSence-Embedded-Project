# BlueSense: Smart Aquaculture Monitoring System

BlueSense is a portable aquaculture monitoring system built with Arduino. It measures **temperature**, **pH**, and **turbidity** in real time so fish farmers can quickly understand water quality and react before conditions become harmful.

![BlueSense cover](assets/images/cover.jpg)

## Project Overview

Maintaining water quality in aquaculture is difficult, especially when farmers need a low-cost and portable solution. BlueSense was designed to monitor important water parameters and show live readings on an LCD display. A buzzer is also used as an alert when values go outside expected limits.

## Main Features
- Real-time temperature monitoring
- Real-time pH monitoring
- Real-time turbidity monitoring
- LCD display output
- Buzzer alert for abnormal conditions
- Portable low-cost design

## How It Works

The Arduino Uno collects data from three sensors:
- **DS18B20 temperature sensor** for water temperature
- **pH sensor module** for acidity/alkalinity
- **Turbidity sensor module** for water clarity

The controller processes the sensor values and shows them on a **16x2 I2C LCD display**. When readings go beyond selected thresholds, the **buzzer** is activated.

## Components Used

| Component | Purpose |
|---|---|
| Arduino Uno R3 | Main controller |
| pH Sensor Module | Measures acidity / alkalinity |
| Turbidity Sensor Module | Measures water clarity |
| DS18B20 Temperature Sensor | Measures water temperature |
| LCD I2C 16x2 | Displays live data |
| Buzzer Module | Audio alert |
| Breadboard | Circuit prototyping |
| Jumper Wires | Connections |
| 9V Battery | Power supply |

## Project Structure

```text
BlueSense-GitHub-Project/
├── README.md
├── .gitignore
├── src/
│   └── bluesense.ino
├── assets/
│   ├── images/
│   └── code_screenshots/
└── docs/
    └── BlueSense_Presentation.pptx
```

## Circuit Diagram

![Circuit diagram](assets/images/circuit-diagram.png)

## Demo Setup

![Demo setup](assets/images/demo-setup.jpg)

## Source Code

Main Arduino code:
- `src/bluesense.ino`

Original code screenshots from the presentation:
- `assets/code_screenshots/`

## Important Note

The Arduino code in `src/bluesense.ino` was reconstructed from the code screenshots in the PowerPoint, so you should test and adjust calibration values, thresholds, and pin mapping before final hardware use.

## Original Presentation

The original PPTX is included for reference:
- `docs/BlueSense_Presentation.pptx`
