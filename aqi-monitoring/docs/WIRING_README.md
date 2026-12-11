# Smart AQI Monitor — "Explain Like I'm a Baby" Wiring & Setup Guide

Before touching any wire:
> **GOLDEN RULE #1:** Unplug the USB cable AND disconnect the 9V battery from your Arduino Uno. **Never** wire things while power is plugged in!

If you don't know what a breadboard, resistor, or LED long/short leg is yet, read **[../../docs/BEGINNER_TOOLKIT_GUIDE.md](../../docs/BEGINNER_TOOLKIT_GUIDE.md)** first — it takes 2 minutes and makes everything super easy!

---

## Step 1: Gather Your Parts on the Table

Lay these out in front of you:
1. **1 × Arduino Uno** + USB cable
2. **1 × Breadboard** (for testing first) or **Zero PCB** (for final build inside the 3D enclosure)
3. **1 × MQ-135 Air Quality Sensor module** (the round silver-mesh sensor on a small blue/red board with 4 pins)
4. **1 × 0.96-inch OLED Display** (count the pins: this guide is for the **4-pin I2C** screen labeled `GND, VCC, SCL, SDA`)
5. **3 × LEDs**: 1 Green, 1 Yellow (or Orange), 1 Red
6. **3 × 220Ω Resistors** *(or 330Ω — look for bands Red-Red-Brown or Orange-Orange-Brown. Every LED gets its own resistor so it doesn't burn out!)*
7. **Jumper Wires** (Male-to-Male and Male-to-Female)
8. **Optional for portable use:** 1 × 9V Battery + 9V battery snap/barrel plug

---

## Step 2: Build Your Shared Power (`5V`) & Ground (`GND`) Rails

Think of the breadboard's long side strips as power extension cords so multiple parts can share `5V` and `GND`:

1. **Wire #1 (Power `+`):** Plug one end of a **Red** wire into the Arduino hole labeled **`5V`**. Plug the other end into any hole along the breadboard's **Red `+` rail**.
2. **Wire #2 (Ground `-`):** Plug one end of a **Black** wire into an Arduino hole labeled **`GND`**. Plug the other end into any hole along the breadboard's **Blue `-` rail**.

Now every hole on that Red `+` strip gives **`5V`**, and every hole on that Blue `-` strip is **`GND`**!

---

## Step 3: Connect the MQ-135 Gas Sensor (4 Pins)

Look at the tiny white letters printed next to the 4 metal pins on the back of your MQ-135 board: **`VCC`**, **`GND`**, **`DO`**, **`AO`**.

Use **3 Male-to-Female jumper wires** (leave `DO` completely empty):
1. **Wire #3:** Connect MQ-135 **`VCC`** -> breadboard **Red `+` rail (`5V`)**.
2. **Wire #4:** Connect MQ-135 **`GND`** -> breadboard **Blue `-` rail (`GND`)**.
3. **Wire #5:** Connect MQ-135 **`AO`** *(Analog Output)* -> Arduino **`A0`** hole.

> **Why does the MQ-135 get slightly warm?**
> Inside the silver mesh is a tiny heater that helps detect gases! That is 100% normal. When you turn it on for the very first time, let it sit in clean air for **2–3 minutes** so the sensor stabilizes.

---

## Step 4: Connect the 0.96-inch OLED Screen (4 Pins)

> **Check Your Screen Labels First!**
> Look closely at the 4 pins on YOUR OLED board. Some screens say `GND, VCC, SCL, SDA` and others say `VCC, GND, SCL, SDA`. Follow the **names printed on the pins**, not the left-to-right order!

Use **4 Male-to-Female jumper wires**:
1. **Wire #6:** OLED **`VCC`** -> breadboard **Red `+` rail (`5V`)** *(Most 0.96" OLED modules accept 3.3V–5V; check the back of yours if unsure — `3.3V` is also safe if labeled 3.3V only)*.
2. **Wire #7:** OLED **`GND`** -> breadboard **Blue `-` rail (`GND`)**.
3. **Wire #8:** OLED **`SDA`** -> Arduino **`A4`** hole.
4. **Wire #9:** OLED **`SCL`** -> Arduino **`A5`** hole.

---

## Step 5: Connect the 3 Warning LEDs (Green, Yellow, Red)

Remember:
- **Long leg** = `+` (goes through a `220Ω` resistor to the Arduino pin).
- **Short leg** = `-` (goes to `GND` on the breadboard Blue `-` rail).
- Never skip the resistor!

### 1. Green LED ("OK" Air — Pin `D2`)
1. Push the **Green LED** into two separate empty rows on the middle of the breadboard (for example: **Long leg** in row `10e`, **Short leg** in row `11e`).
2. Plug one leg of a **`220Ω` resistor** into row `10a` (same row as Long leg) and its other leg into an empty row like `8a`.
3. **Wire #10:** Connect row `8b` -> Arduino digital pin **`2`** (`D2`).
4. **Wire #11:** Connect row `11b` (Short leg row) -> breadboard **Blue `-` rail (`GND`)**.

### 2. Yellow / Orange LED ("Average" Air — Pin `D3`)
1. Push the **Yellow/Orange LED** into rows `15e` (Long leg) and `16e` (Short leg).
2. Plug a **`220Ω` resistor** from row `15a` -> row `13a`.
3. **Wire #12:** Connect row `13b` -> Arduino digital pin **`3`** (`D3`).
4. **Wire #13:** Connect row `16b` -> breadboard **Blue `-` rail (`GND`)**.

### 3. Red LED ("Severe" Air — Pin `D4`)
1. Push the **Red LED** into rows `20e` (Long leg) and `21e` (Short leg).
2. Plug a **`220Ω` resistor** from row `20a` -> row `18a`.
3. **Wire #14:** Connect row `18b` -> Arduino digital pin **`4`** (`D4`).
4. **Wire #15:** Connect row `21b` -> breadboard **Blue `-` rail (`GND`)**.

---

## Master Pinout Table

| Part | Pin Name | Arduino Uno Pin | Notes |
| :--- | :---: | :---: | :--- |
| **MQ-135 Sensor** | `VCC` | `5V` | Power for internal sensor heater |
| **MQ-135 Sensor** | `GND` | `GND` | Common ground |
| **MQ-135 Sensor** | `AO` | `A0` | Analog gas voltage |
| **MQ-135 Sensor** | `DO` | *Not connected* | Unused |
| **0.96" OLED (I2C)** | `VCC` | `5V` | Logic/display power |
| **0.96" OLED (I2C)** | `GND` | `GND` | Common ground |
| **0.96" OLED (I2C)** | `SDA` | `A4` | I2C Data |
| **0.96" OLED (I2C)** | `SCL` | `A5` | I2C Clock |
| **Green LED** | Long leg (`+`) via `220Ω` | `D2` | Short leg -> `GND` |
| **Yellow/Orange LED** | Long leg (`+`) via `220Ω` | `D3` | Short leg -> `GND` |
| **Red LED** | Long leg (`+`) via `220Ω` | `D4` | Short leg -> `GND` |

---

## Step 6: Upload the Code & Test!

1. Double-check that **`5V` and `GND` are NOT touching anywhere**.
2. Plug the USB cable into your computer and Arduino Uno.
3. Open **`aqi-monitoring/firmware/aqi_monitoring/aqi_monitoring.ino`** in Arduino IDE.
4. Make sure **`Adafruit SSD1306`** and **`Adafruit GFX Library`** are installed (see [Beginner Toolkit Guide](../../docs/BEGINNER_TOOLKIT_GUIDE.md)).
5. Select **Board: Arduino Uno** and your **COM port**, then click **Upload (`->`)**.
6. Watch what happens on boot:
   - All 3 LEDs blink one by one (**Green -> Yellow -> Red**) so you know all LEDs are wired properly!
   - The OLED displays **`Warming Sensor...`** for 15 seconds.
   - Then it shows live readings like **`AQI: 210 PPM | OK`** and lights the matching LED!

### Fun & Safe Way to Test the Sensor:
- Hold an open **hand sanitizer bottle, permanent marker, or incense stick** (not touching!) a few centimeters away from the MQ-135 mesh. Watch the PPM climb past `400` (**Yellow LED**) and `1000` (**Red LED**)! Move it away and blow clean air over it to watch it drop back to **Green (`OK`)**.

---

## Step 7: Optional 9V Battery Power (No Laptop Needed!)

Once the code is uploaded and working:
1. Unplug the USB cable.
2. Either:
   - Plug a **9V battery clip with a black barrel plug** directly into the Arduino's round black power jack, **OR**
   - Connect **9V Battery `+` (Red)** -> Arduino **`VIN`** pin, and **9V Battery `-` (Black)** -> Arduino **`GND`** pin.
3. **WARNING:** NEVER connect a 9V battery directly to the `5V` pin — that will destroy the Arduino and OLED!

> **Battery Tip:** Because the MQ-135 has a tiny heater inside, a small 9V battery will last around 1–2 hours for school demos. For all-day use, plug a USB phone power bank into the Arduino's USB port instead!

---

## Troubleshooting (If Something Doesn't Work)

- **OLED stays totally black:**
  - Check `SDA -> A4` and `SCL -> A5` (most beginners swap these two!).
  - Verify `VCC` and `GND` aren't backwards on your OLED's pin labels.
  - Open **Serial Monitor (`9600 baud`)** — if it says `OLED not found!`, try changing `SCREEN_ADDRESS` in `aqi_monitoring.ino` from `0x3C` to `0x3D`.
- **One of the LEDs never lights up:**
  - Pull that LED out, flip its two legs around, and plug it back in (you probably had Long/Short leg backwards!).
- **Numbers always read super high (`> 1000 PPM`) in clean air:**
  - A brand-new MQ-135 needs a couple minutes to warm up, OR its baseline differs slightly.
  - Open **Serial Monitor (`9600 baud`)** in clean room air, look at the `Raw ADC:` number (for example `320`), and adjust `RAW_CLEAN_BASELINE` at the top of `aqi_monitoring.ino` if needed!
