# Beginner Toolkit & Setup Guide (Zero-Experience Edition)

Welcome! This guide assumes you have **never** connected a wire or programmed an Arduino before. Take it one tiny step at a time — electronics is just colorful LEGOs with electricity.

---

## 1. Meet Your Parts (In Plain Words)

### 1. Arduino Uno (The Brain)
- Think of the Arduino Uno as a tiny, tough robot brain.
- Along the edges, it has black plastic rows of tiny square holes called **pins**. You poke wire ends straight into those holes:
  - **Power Holes (`POWER` section):**
    - **`5V`**: Gives out gentle `5 volt` power (like a small battery) to turn on sensors and the screen.
    - **`3.3V`**: Gives out extra-gentle `3.3 volt` power.
    - **`GND`** (Ground): The "return path" or `-` (minus) side of electricity. **Every** sensor, screen, and LED needs a path back to `GND`.
    - **`VIN`**: Where a `9V` battery's `+` wire can go in to power the whole Arduino when unplugged from USB.
  - **Digital Holes (`DIGITAL` — `0` to `13`):** Think of these as light switches (`ON` or `OFF`). We plug LEDs and the ultrasonic sensor here.
  - **Analog Holes (`ANALOG IN` — `A0` to `A5`):** Think of these as measuring cups (they read smooth numbers like `0` to `1023`, not just ON/OFF).
    - `A0` reads our MQ-135 air gas sensor.
    - `A4` (`SDA`) and `A5` (`SCL`) are special talking pins used by the OLED screen!

### 2. Jumper Wires (The Bridges)
Jumper wires come in 3 tip styles:
- **Male-to-Male (M-M):** Sharp metal pin on **both** ends. Used to plug Arduino holes into a breadboard.
- **Male-to-Female (M-F):** Sharp metal pin on one end, plastic hole on the other end. Used to plug a sensor/OLED metal pin directly into an Arduino hole.
- **Female-to-Female (F-F):** Plastic hole on both ends.

> **Color Tip:** Wire color does **not** change the electricity inside! We suggest using **Red for `5V`/`VCC`**, **Black (or Blue/Brown) for `GND`**, and any other colors for signal pins so you don't get confused.

### 3. Breadboard vs. Zero PCB
- **Breadboard (for testing first — NO soldering!):** A white plastic block full of holes.
  - **Long `+` and `-` rails along the top/bottom edges:** All holes along the red `+` line are connected together inside. All holes along the blue `-` line are connected together inside. This gives you lots of extra `5V` and `GND` holes!
  - **Middle numbered rows (`1a..1e` and `1f..1j`):** Each tiny row of 5 holes is connected sideways, **separated by the middle trench**.
- **Zero PCB (for making it permanent):** A green/brown board with copper dots. Once your circuit works on a breadboard, you solder the wires onto the Zero PCB so nothing shakes loose. **Always test on a breadboard first!**

### 4. LEDs & Resistors (Tiny Lights & Their Bodyguards)
- **Look at an LED's two metal legs:**
  - **Long leg** = `+` (**Anode / Positive**). Signal goes IN here.
  - **Short leg** = `-` (**Cathode / Ground**). Connects to `GND`.
  - *(If someone cut the legs, feel the plastic rim at the bottom of the LED — the **flat edge** on the rim is the `-` short leg side!)*
- **Why do we need a `220 Ω` (or `330 Ω`) Resistor on every LED?**
  - An Arduino pin pushes too much current for a bare LED. Without a resistor, the LED shines super bright for half a second and burns out forever!
  - A resistor has **no `+` or `-` direction** — you can plug it in either way around.
  - Put one resistor in line with every LED (Arduino pin -> Resistor -> LED Long Leg -> LED Short Leg -> `GND`).

---

## 2. How to Check Your 0.96-inch OLED Screen (4-Pin vs. 7-Pin)

Pick up your tiny OLED screen and **count the metal pins** at the top:

### Case A: It has **4 pins** (Most Common — I2C OLED)
Look at the tiny white letters printed next to the 4 pins. They say:
- `GND`, `VCC`, `SCL`, `SDA` *(sometimes `VCC` and `GND` are swapped — ALWAYS read the label on YOUR board!)*

Our code is written for this **4-pin I2C SSD1306** screen! You will only need 4 wires (`VCC`, `GND`, `SDA -> A4`, `SCL -> A5`).

### Case B: It has **7 pins** (SPI OLED)
If your screen has 7 pins labeled `GND, VCC, D0, D1, RES, DC, CS`, that is an **SPI** OLED (not I2C). You can either:
1. Swap it for a 4-pin I2C `SSD1306` OLED, **or**
2. Switch the display setup lines in the `.ino` code from `Adafruit_SSD1306(128, 64, &Wire, -1)` to the SPI constructor (`D0->13, D1->11, RES->8, DC->7, CS->6`).

### What if my 4-pin screen stays black after uploading?
1. Check if `VCC` and `GND` were swapped on your module's PCB label.
2. Some I2C OLEDs use address `0x3D` instead of `0x3C` (change `SCREEN_ADDRESS` at the top of the `.ino` file).
3. Some slightly larger/blue-board 0.96" or 1.3" OLEDs use the `SH1106` chip instead of `SSD1306` (if it shows static/garbage lines, install **Adafruit SH110X** in Library Manager).

---

## 3. Step-by-Step Software Setup (Arduino IDE)

1. **Open Arduino IDE** on your Windows PC.
2. **Install the 2 OLED Libraries (Do this once!):**
   - Look on the left edge of Arduino IDE and click the **Books icon** (**Library Manager**, or press `Ctrl + Shift + I`).
   - Type **`Adafruit SSD1306`** in the search box.
   - Click **Install**. If a popup asks *"Install all dependencies?"* (including **`Adafruit GFX Library`** and **`Adafruit BusIO`**), click **Install All**!
   - *(If it doesn't ask, also search for **`Adafruit GFX Library`** and click **Install**.)*
3. **Open the Project Code:**
   - Click **File -> Open...**
   - Pick the `.ino` file inside its matching folder:
     - For AQI Monitor: `aqi-monitoring/firmware/aqi_monitoring/aqi_monitoring.ino`
     - For Water Level: `water-level-indicator/firmware/water_level_indicator/water_level_indicator.ino`
4. **Connect Your Arduino Uno to Your PC:**
   - Plug the big blue/black USB cable into the Arduino Uno and into your computer's USB port.
   - A small green `ON` light on the Arduino should turn on!
5. **Select Board & Port:**
   - At the top bar of Arduino IDE, click the dropdown (**Select Board**):
     - Choose **`Arduino Uno`**
     - Choose the **`COM`** port (for example `COM3` or `COM4` — whichever says `Arduino Uno` or appears when you plug it in).
6. **Upload the Code:**
   - Click the **Right Arrow (`->`) Upload** button in the top-left corner.
   - Wait ~10 seconds until the bottom corner says **`Done uploading.`**.
7. **See Live Numbers on Your PC (Optional):**
   - Click the **Magnifying Glass** icon in the top-right corner (**Serial Monitor**).
   - Change the speed dropdown at the bottom-right of Serial Monitor to **`9600 baud`**.
   - You will see live sensor readings printed every second!

---

## 4. Golden Safety Rules (Never Break These!)

1. **Unplug First:** Never move or plug wires while the USB cable or 9V battery is connected.
2. **Never Touch `5V` Directly to `GND`:** That is a short circuit (makes wires hot and shuts down USB).
3. **Never Put a 9V Battery on the `5V` Pin:** A 9V battery `+` goes ONLY into **`VIN`** (or the round black barrel plug). Putting 9V into `5V` will fry the Arduino and OLED instantly!
4. **Check `VCC` and `GND` Twice:** Before plugging in USB, trace your red (`5V`) and black (`GND`) wires with your finger to make sure none are swapped.
