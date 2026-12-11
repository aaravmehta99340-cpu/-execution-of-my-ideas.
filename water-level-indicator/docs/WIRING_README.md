# Smart Water Level Indicator — "Explain Like I'm a Baby" Wiring & Setup Guide

Before touching any wire:
> **GOLDEN RULE #1:** Unplug the USB cable (and any battery) before plugging in wires!
> **GOLDEN RULE #2 (Water Safety):** Keep the Arduino Uno, breadboard, and OLED **outside** the water container on a dry table. **Only** the two round silver "eyes" of the ultrasonic sensor look down through a cutout in the lid!

If you don't know what a breadboard, resistor, or LED long/short leg is yet, read **[../../docs/BEGINNER_TOOLKIT_GUIDE.md](../../docs/BEGINNER_TOOLKIT_GUIDE.md)** first!

---

## Step 1: Gather Your Parts on the Table

1. **1 × Arduino Uno** + USB cable
2. **1 × Breadboard** (for testing first) or **Zero PCB** (for neat final assembly)
3. **1 × HC-SR04 Ultrasonic Sensor** (looks like a tiny robot with two silver round eyes, and 4 pins: `VCC`, `TRIG`, `ECHO`, `GND`)
4. **1 × 0.96-inch OLED Display** (count the pins: this guide is for the **4-pin I2C** screen labeled `GND, VCC, SCL, SDA`)
5. **4 × LEDs** stacked vertically like a water meter:
   - **Green** (bottom = Low Level)
   - **Yellow** (middle-low = Half-Full)
   - **Orange** (middle-high = Near Full)
   - **Red** (top = Full Tank)
6. **4 × 220Ω Resistors** *(or 330Ω — one for every LED so none burn out!)*
7. **1 × Transparent Cylindrical Container** (~`20 cm` tall from bottom to lid sensor face)
8. **Jumper Wires** (Male-to-Male and Male-to-Female)

---

## Step 2: Build Your Shared Power (`5V`) & Ground (`GND`) Rails

1. **Wire #1 (Power `+`):** Plug one end of a **Red** wire into Arduino **`5V`**, and the other end into the breadboard's **Red `+` rail**.
2. **Wire #2 (Ground `-`):** Plug one end of a **Black** wire into Arduino **`GND`**, and the other end into the breadboard's **Blue `-` rail**.

---

## Step 3: Connect the HC-SR04 Ultrasonic Sensor (4 Pins)

Look at the 4 metal pins under the robot eyes: **`VCC`**, **`TRIG`**, **`ECHO`**, **`GND`**.
- **`TRIG`** = the sensor's "mouth" (Arduino tells it to shout an ultra-high silent sound wave down at the water).
- **`ECHO`** = the sensor's "ear" (listens for how long the sound takes to bounce back up).

Use **4 Male-to-Female jumper wires**:
1. **Wire #3:** HC-SR04 **`VCC`** -> breadboard **Red `+` rail (`5V`)**.
2. **Wire #4:** HC-SR04 **`GND`** -> breadboard **Blue `-` rail (`GND`)**.
3. **Wire #5:** HC-SR04 **`TRIG`** -> Arduino digital pin **`9`** (`D9`).
4. **Wire #6:** HC-SR04 **`ECHO`** -> Arduino digital pin **`10`** (`D10`).

---

## Step 4: Connect the 0.96-inch OLED Screen (4 Pins)

> **Check Your Screen Labels First!**
> Read the tiny letters printed on YOUR OLED (`VCC`, `GND`, `SDA`, `SCL`) — don't guess the order because some brands swap `VCC` and `GND`!

Use **4 Male-to-Female jumper wires**:
1. **Wire #7:** OLED **`VCC`** -> breadboard **Red `+` rail (`5V`)**.
2. **Wire #8:** OLED **`GND`** -> breadboard **Blue `-` rail (`GND`)**.
3. **Wire #9:** OLED **`SDA`** -> Arduino **`A4`** hole.
4. **Wire #10:** OLED **`SCL`** -> Arduino **`A5`** hole.

---

## Step 5: Connect the 4 Vertical Gauge LEDs

Remember:
- **Long leg** = `+` (connects through a `220Ω` resistor to the Arduino pin).
- **Short leg** = `-` (connects to `GND` on the breadboard Blue `-` rail).
- Stack them **Green at bottom -> Yellow -> Orange -> Red at top** so it looks like a real water meter!

### 1. Green LED ("Low Level" — `>= 5 cm` — Pin `D2`)
1. Push Green LED into breadboard rows `5e` (Long leg) and `6e` (Short leg).
2. Plug a **`220Ω` resistor** from row `5a` -> row `3a`.
3. **Wire #11:** Row `3b` -> Arduino **`D2`**.
4. **Wire #12:** Row `6b` -> breadboard **Blue `-` rail (`GND`)**.

### 2. Yellow LED ("Half-Full" — `>= 10 cm` — Pin `D3`)
1. Push Yellow LED into rows `10e` (Long leg) and `11e` (Short leg).
2. Plug a **`220Ω` resistor** from row `10a` -> row `8a`.
3. **Wire #13:** Row `8b` -> Arduino **`D3`**.
4. **Wire #14:** Row `11b` -> breadboard **Blue `-` rail (`GND`)**.

### 3. Orange LED ("Near Full" — `>= 15 cm` — Pin `D4`)
1. Push Orange LED into rows `15e` (Long leg) and `16e` (Short leg).
2. Plug a **`220Ω` resistor** from row `15a` -> row `13a`.
3. **Wire #15:** Row `13b` -> Arduino **`D4`**.
4. **Wire #16:** Row `16b` -> breadboard **Blue `-` rail (`GND`)**.

### 4. Red LED ("Full Tank" — `>= 18 cm` — Pin `D5`)
1. Push Red LED into rows `20e` (Long leg) and `21e` (Short leg).
2. Plug a **`220Ω` resistor** from row `20a` -> row `18a`.
3. **Wire #17:** Row `18b` -> Arduino **`D5`**.
4. **Wire #18:** Row `21b` -> breadboard **Blue `-` rail (`GND`)**.

---

## Master Pinout Table

| Part | Pin Name | Arduino Uno Pin | Notes |
| :--- | :---: | :---: | :--- |
| **HC-SR04 Sensor** | `VCC` | `5V` | 5V sensor power |
| **HC-SR04 Sensor** | `GND` | `GND` | Common ground |
| **HC-SR04 Sensor** | `TRIG` | `D9` | Sound trigger pulse |
| **HC-SR04 Sensor** | `ECHO` | `D10` | Sound echo return |
| **0.96" OLED (I2C)** | `VCC` | `5V` | Logic/display power |
| **0.96" OLED (I2C)** | `GND` | `GND` | Common ground |
| **0.96" OLED (I2C)** | `SDA` | `A4` | I2C Data |
| **0.96" OLED (I2C)** | `SCL` | `A5` | I2C Clock |
| **Green LED** | Long leg (`+`) via `220Ω` | `D2` | Lit at `>= 5.0 cm` |
| **Yellow LED** | Long leg (`+`) via `220Ω` | `D3` | Lit at `>= 10.0 cm` |
| **Orange LED** | Long leg (`+`) via `220Ω` | `D4` | Lit at `>= 15.0 cm` |
| **Red LED** | Long leg (`+`) via `220Ω` | `D5` | Lit at `>= 18.0 cm` |

---

## Step 6: Mount the Sensor on the Lid (Important!)

1. Cut two small holes (or one rectangular slot) in the container lid so the two silver circles of the **HC-SR04 face straight down** inside the container.
2. Measure with a ruler from the **inside flat bottom of the container** up to the **front face of the HC-SR04 eyes**.
   - If it is `20 cm`, leave `TANK_HEIGHT_CM = 20.0` as-is in the code.
   - If your jar is taller or shorter (for example `24.5 cm`), open `water_level_indicator.ino` and change `const float TANK_HEIGHT_CM = 20.0;` to `24.5`!
3. **Never let water get closer than `2.0 cm` to the HC-SR04!** Ultrasonic sensors have a ~2 cm "blind zone" right in front of the eyes, AND water splashes could short the board. That's why **Full Tank = `18.0 cm` water (`2.0 cm` gap)** in the reference table!

---

## Step 7: Upload the Code & Test!

1. Plug the USB cable into your computer and Arduino Uno.
2. Open **`water-level-indicator/firmware/water_level_indicator/water_level_indicator.ino`** in Arduino IDE.
3. Make sure **`Adafruit SSD1306`** and **`Adafruit GFX Library`** are installed (see [Beginner Toolkit Guide](../../docs/BEGINNER_TOOLKIT_GUIDE.md)).
4. Select **Board: Arduino Uno** and your **COM port**, then click **Upload (`->`)**.
5. At power-on, all 4 LEDs sweep up (`Green -> Yellow -> Orange -> Red`) and back off so you can verify your wiring!
6. **Dry Test Before Pouring Water:** Hold your hand or a flat book under the sensor at `20 cm`, `15 cm`, `10 cm`, `5 cm`, and `2.5 cm` — watch the OLED change (`0.0 cm`, `5.0 cm`, `10.0 cm`, `15.0 cm`, `17.5 cm`) and watch the LEDs climb step by step!
7. Once the dry test works, place the lid on the transparent container and slowly pour water while watching the ruler scale match the OLED!

---

## Troubleshooting (If Something Doesn't Work)

- **OLED says `0.0 cm` even when there is water, or reads `-1` in Serial Monitor:**
  - Check `TRIG -> D9` and `ECHO -> D10` (make sure they aren't swapped!).
  - Make sure `HC-SR04 VCC` is on **`5V`** (not `3.3V` — HC-SR04 needs 5V to work reliably).
- **Numbers jump around wildly:**
  - Wait 2 seconds for ripples on the water surface to calm down.
  - Make sure the sensor is facing straight down at the center of the water, not angled into the plastic cylinder wall!
- **One LED stays dark:**
  - Flip its two legs around (Long leg must face the `220Ω` resistor / Arduino pin; Short leg must face `GND`).
- **OLED stays completely black:**
  - Check `SDA -> A4`, `SCL -> A5`, and verify `VCC`/`GND` labels on your OLED.
  - Try changing `SCREEN_ADDRESS` in `water_level_indicator.ino` from `0x3C` to `0x3D`.
