# Execution of My Ideas

The complete, build-ready hardware, Arduino firmware, and step-by-step beginner wiring repository for the projects planned in [`project-idea`](https://github.com/aaravmehta99340-cpu/project-idea).

Everything here is structured cleanly (just like [`The-gizmo`](https://github.com/aaravmehta99340-cpu/The-gizmo)) with:
- **`firmware/`** — Ready-to-upload Arduino Uno `.ino` code
- **`docs/`** — "Explain Like I'm a Baby" wire-by-wire setup guides
- **`hardware/`** — Exact Bill of Materials (`BOM.csv`) and machine-readable pin maps (`pinout_map.json`)
- **`assets/`** — Reference diagrams, project sheets, and 3D enclosure/tank `.obj` files

---

## Projects Included

| Project | What It Does | Start Here | Arduino Sketch | Wiring Guide |
| :--- | :--- | :--- | :--- | :--- |
| **1. Smart AQI Monitoring System** | Measures air pollution gases (`PPM`) with an MQ-135 sensor, shows status on a 0.96" OLED, and lights Green/Yellow/Red LEDs | [aqi-monitoring/README.md](aqi-monitoring/README.md) | [aqi_monitoring.ino](aqi-monitoring/firmware/aqi_monitoring/aqi_monitoring.ino) | [WIRING_README.md](aqi-monitoring/docs/WIRING_README.md) |
| **2. Smart Water Level Indicator** | Measures water height (`cm`, `mm`, `inches`) in a 20 cm tank without touching the water using an HC-SR04 sensor + OLED + 4-LED gauge | [water-level-indicator/README.md](water-level-indicator/README.md) | [water_level_indicator.ino](water-level-indicator/firmware/water_level_indicator/water_level_indicator.ino) | [WIRING_README.md](water-level-indicator/docs/WIRING_README.md) |

---

## Never Built an Arduino Project Before? Read This First!

If this is your very first electronics project, read **[docs/BEGINNER_TOOLKIT_GUIDE.md](docs/BEGINNER_TOOLKIT_GUIDE.md)** before plugging anything in. It explains:
1. What every piece in your box actually does (Arduino Uno, Breadboard, Zero PCB, Resistors, LEDs, Jumper Wires).
2. How to tell if your 0.96" OLED screen is **4-pin I2C** or **7-pin SPI** (super important!).
3. How to install the 2 required OLED libraries in **Arduino IDE** and upload the code in 5 clicks.
