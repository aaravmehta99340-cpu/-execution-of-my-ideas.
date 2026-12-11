# Smart Water Level Indicator

A non-contact water level measurement project built with an **Arduino Uno**, a lid-mounted **HC-SR04 ultrasonic sensor**, a **0.96-inch OLED display** (showing live `cm`, `mm`, and `inches`), and a **4-LED vertical level gauge** (`Green`, `Yellow`, `Orange`, `Red`).

![Smart Water Level Indicator](assets/water_level_indicator_diagram.jpg)

---

## What's Inside This Folder

| Folder / File | What It Is |
| :--- | :--- |
| [firmware/water_level_indicator/water_level_indicator.ino](firmware/water_level_indicator/water_level_indicator.ino) | Complete Arduino Uno code with beginner comments, median-filtered ultrasonic pings (no random jumps), `cm`/`mm`/`in` OLED readout, and 4-LED progressive gauge |
| [docs/WIRING_README.md](docs/WIRING_README.md) | **"Explain Like I'm a Baby"** wire-by-wire guide, water safety tips, breadboard instructions, and troubleshooting |
| [hardware/BOM.csv](hardware/BOM.csv) | Complete parts list (Arduino Uno, HC-SR04, 0.96" I2C OLED, 4 LEDs, four 220Ω resistors, 20 cm transparent cylinder, breadboard/Zero PCB, jumper wires) |
| [hardware/pinout_map.json](hardware/pinout_map.json) | Exact Arduino Uno pin map in JSON |
| [assets/](assets/) | Reference PDF, diagram, and 3D `.obj` tank model |

---

## Quick Pinout Summary

| Part | Pin on Part | Connect to Arduino Uno | Plain-English Job |
| :--- | :---: | :---: | :--- |
| **HC-SR04 Ultrasonic** | `VCC` | `5V` | Sensor power |
| **HC-SR04 Ultrasonic** | `GND` | `GND` | Ground return |
| **HC-SR04 Ultrasonic** | `TRIG` | `D9` | Sends a silent sound pulse downward |
| **HC-SR04 Ultrasonic** | `ECHO` | `D10` | Listens for the bounce back from the water |
| **0.96" OLED (I2C)** | `VCC` | `5V` | Screen power *(check your label!)* |
| **0.96" OLED (I2C)** | `GND` | `GND` | Ground return |
| **0.96" OLED (I2C)** | `SDA` | `A4` | Screen data wire |
| **0.96" OLED (I2C)** | `SCL` | `A5` | Screen clock wire |
| **Green LED** | `+` (via `220Ω` resistor) | `D2` | Lights at **Low Level** (`>= 5.0 cm`) |
| **Yellow LED** | `+` (via `220Ω` resistor) | `D3` | Lights at **Half-Full** (`>= 10.0 cm`) |
| **Orange LED** | `+` (via `220Ω` resistor) | `D4` | Lights at **Near Full** (`>= 15.0 cm`) |
| **Red LED** | `+` (via `220Ω` resistor) | `D5` | Lights at **Full Tank** (`>= 18.0 cm`) |

---

## Visual Reference Table (20 cm Tall Container)

Formula used by the Arduino: `Water Height = 20.0 cm - Empty Gap From Sensor`

| Water State | Distance from Top Sensor | OLED Display Output | LEDs Lit |
| :--- | :--- | :--- | :--- |
| **Empty** | `20.0 cm` | `0.0 cm / 0 mm` | `0 LEDs` (All Off) |
| **Low Level** | `15.0 cm` | `5.0 cm / 50 mm` | `1 LED` (Green) |
| **Half-Full** | `10.0 cm` | `10.0 cm / 100 mm` | `2 LEDs` (Green + Yellow) |
| **Near Full** | `5.0 cm` | `15.0 cm / 150 mm` | `3 LEDs` (Green + Yellow + Orange) |
| **Full Tank** | `2.0 cm` | `18.0 cm / 180 mm` | `All 4 LEDs` (Green + Yellow + Orange + Red) |

*(Have a taller or shorter bottle/jar? Just change `TANK_HEIGHT_CM = 20.0;` at the top of `water_level_indicator.ino`!)*

---

## How to Build & Run (3 Easy Steps)

1. Read **[../docs/BEGINNER_TOOLKIT_GUIDE.md](../docs/BEGINNER_TOOLKIT_GUIDE.md)** to learn the parts and install `Adafruit SSD1306` + `Adafruit GFX Library` in Arduino IDE.
2. Follow **[docs/WIRING_README.md](docs/WIRING_README.md)** one wire at a time (keep water away from electronics while wiring!).
3. Open **[firmware/water_level_indicator/water_level_indicator.ino](firmware/water_level_indicator/water_level_indicator.ino)** in Arduino IDE, select **Arduino Uno** + your `COM` port, and click **Upload**.
