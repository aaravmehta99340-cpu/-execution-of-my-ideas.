# Smart AQI Monitoring System

A beginner-friendly Arduino Uno project that detects harmful airborne gases (smoke, CO2, NH3, NOx, benzene, alcohol vapors) with an **MQ-135** gas sensor, prints live PPM levels on a **0.96-inch OLED display**, and flashes **Green / Yellow / Red** warning LEDs.

![Open-Top Enclosure for Smart AQI Monitor](assets/aqi_monitor_enclosure_diagram.jpg)

> **Note:** Just like the original specification sheet ([Smart_AQI_Monitoring_System.pdf](assets/Smart_AQI_Monitoring_System.pdf)), the MQ-135 detects **gas pollutants in PPM** and does **not** measure PM2.5 dust particles.

---

## What's Inside This Folder

| Folder / File | What It Is |
| :--- | :--- |
| [firmware/aqi_monitoring/aqi_monitoring.ino](firmware/aqi_monitoring/aqi_monitoring.ino) | Complete Arduino Uno code with beginner comments, boot LED test, 15s sensor warm-up, smooth averaging, OLED UI, and Serial Monitor logs |
| [docs/WIRING_README.md](docs/WIRING_README.md) | **"Explain Like I'm a Baby"** wire-by-wire setup, breadboard instructions, battery guide, and troubleshooting |
| [hardware/BOM.csv](hardware/BOM.csv) | Complete parts list (Arduino Uno, MQ-135, 0.96" I2C OLED, 3 LEDs, three 220Ω resistors, breadboard/Zero PCB, jumper wires, 9V battery) |
| [hardware/pinout_map.json](hardware/pinout_map.json) | Exact Arduino Uno pin map in JSON |
| [assets/](assets/) | Reference PDF, enclosure diagram, and 3D `.obj` enclosure model |

---

## Quick Pinout Summary

| Part | Pin on Part | Connect to Arduino Uno | Plain-English Job |
| :--- | :---: | :---: | :--- |
| **MQ-135 Sensor** | `VCC` | `5V` | Power for heater & sensor |
| **MQ-135 Sensor** | `GND` | `GND` | Ground return |
| **MQ-135 Sensor** | `AO` | `A0` | Sends air quality voltage to Arduino |
| **MQ-135 Sensor** | `DO` | *(Leave empty)* | Not needed |
| **0.96" OLED (I2C)** | `VCC` | `5V` | Screen power *(check your label!)* |
| **0.96" OLED (I2C)** | `GND` | `GND` | Ground return |
| **0.96" OLED (I2C)** | `SDA` | `A4` | Screen data wire |
| **0.96" OLED (I2C)** | `SCL` | `A5` | Screen clock wire |
| **Green LED** | `+` (via `220Ω` resistor) | `D2` | Turns ON when air is **OK** (`0 – 400 PPM`) |
| **Yellow/Orange LED** | `+` (via `220Ω` resistor) | `D3` | Turns ON when air is **AVERAGE** (`401 – 1000 PPM`) |
| **Red LED** | `+` (via `220Ω` resistor) | `D4` | Turns ON when air is **SEVERE** (`> 1000 PPM`) |

---

## Thresholds Shown on OLED & LEDs

| Air Quality State | MQ-135 Level (PPM) | OLED Display Output | LED Lit |
| :--- | :--- | :--- | :--- |
| **OK** | `0 – 400 PPM` | `AQI: 210 PPM \| OK` | Green (`D2`) |
| **Average** | `401 – 1000 PPM` | `AQI: 680 PPM \| AVERAGE` | Yellow / Orange (`D3`) |
| **Severe** | `Above 1000 PPM` | `AQI: 1350 PPM \| SEVERE` | Red (`D4`) |

---

## How to Build & Run (3 Easy Steps)

1. Read **[../docs/BEGINNER_TOOLKIT_GUIDE.md](../docs/BEGINNER_TOOLKIT_GUIDE.md)** to learn the parts and install `Adafruit SSD1306` + `Adafruit GFX Library` in Arduino IDE.
2. Follow **[docs/WIRING_README.md](docs/WIRING_README.md)** one wire at a time (with USB and battery unplugged!).
3. Open **[firmware/aqi_monitoring/aqi_monitoring.ino](firmware/aqi_monitoring/aqi_monitoring.ino)** in Arduino IDE, select **Arduino Uno** + your `COM` port, and click **Upload**.
