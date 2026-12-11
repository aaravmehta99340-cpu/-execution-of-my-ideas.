/*
 * Smart Water Level Indicator (HC-SR04 + Arduino Uno + 0.96" I2C OLED + 4 LEDs)
 * -----------------------------------------------------------------------------
 * Required Libraries (install in Arduino IDE -> Library Manager):
 *   1. Adafruit SSD1306
 *   2. Adafruit GFX Library
 *
 * Wiring Summary (4-pin I2C OLED):
 *   HC-SR04 VCC  -> 5V       | OLED VCC -> 5V (check label!)
 *   HC-SR04 GND  -> GND      | OLED GND -> GND
 *   HC-SR04 TRIG -> D9       | OLED SDA -> A4
 *   HC-SR04 ECHO -> D10      | OLED SCL -> A5
 *   Green  LED (+ via 220R) -> D2  (>= 5.0 cm  - Low Level)
 *   Yellow LED (+ via 220R) -> D3  (>= 10.0 cm - Half-Full)
 *   Orange LED (+ via 220R) -> D4  (>= 15.0 cm - Near Full)
 *   Red    LED (+ via 220R) -> D5  (>= 18.0 cm - Full Tank)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------------------- Display Settings --------------------
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
#define OLED_RESET      -1
#define SCREEN_ADDRESS  0x3C   // Change to 0x3D if your screen stays blank

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
bool oledReady = false;

// -------------------- Pin Definitions ---------------------
const int PIN_TRIG       = 9;   // HC-SR04 Trigger (sends sound pulse)
const int PIN_ECHO       = 10;  // HC-SR04 Echo (receives bounce)

const int PIN_LED_GREEN  = 2;   // 1st LED: Low Level (>= 5 cm)
const int PIN_LED_YELLOW = 3;   // 2nd LED: Half-Full (>= 10 cm)
const int PIN_LED_ORANGE = 4;   // 3rd LED: Near Full (>= 15 cm)
const int PIN_LED_RED    = 5;   // 4th LED: Full Tank (>= 18 cm)

// -------------------- Container Settings ------------------
// Measure from the inside bottom of your container up to the HC-SR04 sensor face.
const float TANK_HEIGHT_CM    = 20.0;

// Water height thresholds (matching the 20 cm reference table)
const float LEVEL_LOW_CM      = 5.0;   // 15.0 cm empty gap -> 5.0 cm water
const float LEVEL_HALF_CM     = 10.0;  // 10.0 cm empty gap -> 10.0 cm water
const float LEVEL_NEARFULL_CM = 15.0;  //  5.0 cm empty gap -> 15.0 cm water
const float LEVEL_FULL_CM     = 18.0;  //  2.0 cm empty gap -> 18.0 cm water

// Number of ultrasonic pings to take each cycle (odd number for median filter)
const int PING_SAMPLES = 5;

void setLevelLeds(int litCount) {
  digitalWrite(PIN_LED_GREEN,  litCount >= 1 ? HIGH : LOW);
  digitalWrite(PIN_LED_YELLOW, litCount >= 2 ? HIGH : LOW);
  digitalWrite(PIN_LED_ORANGE, litCount >= 3 ? HIGH : LOW);
  digitalWrite(PIN_LED_RED,    litCount >= 4 ? HIGH : LOW);
}

void runStartupLedSweep() {
  for (int i = 1; i <= 4; i++) {
    setLevelLeds(i);
    delay(180);
  }
  delay(200);
  setLevelLeds(0);
}

// Single ultrasonic distance measurement in cm (returns -1.0 on timeout)
float measureSingleDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // Timeout after 30,000 us (~5 meters max) so Arduino never freezes
  unsigned long durationUs = pulseIn(PIN_ECHO, HIGH, 30000UL);
  if (durationUs == 0) {
    return -1.0;
  }

  // Speed of sound = 0.0343 cm/us (divide by 2 for round-trip)
  return (durationUs * 0.0343f) / 2.0f;
}

// Take 5 readings, sort them, and pick the middle (median) to ignore ripple spikes
float readFilteredDistanceCm() {
  float readings[PING_SAMPLES];
  int validCount = 0;

  for (int i = 0; i < PING_SAMPLES; i++) {
    float d = measureSingleDistanceCm();
    if (d > 0.0f && d <= 400.0f) {
      readings[validCount++] = d;
    }
    delay(35);
  }

  if (validCount == 0) {
    return -1.0;
  }

  // Simple insertion/bubble sort on tiny array (<= 5 items)
  for (int i = 0; i < validCount - 1; i++) {
    for (int j = i + 1; j < validCount; j++) {
      if (readings[j] < readings[i]) {
        float tmp = readings[i];
        readings[i] = readings[j];
        readings[j] = tmp;
      }
    }
  }

  return readings[validCount / 2];
}

int getLedCountForHeight(float waterCm) {
  if (waterCm >= LEVEL_FULL_CM)     return 4; // Green + Yellow + Orange + Red
  if (waterCm >= LEVEL_NEARFULL_CM) return 3; // Green + Yellow + Orange
  if (waterCm >= LEVEL_HALF_CM)     return 2; // Green + Yellow
  if (waterCm >= LEVEL_LOW_CM)      return 1; // Green
  return 0;                                   // Empty (All Off)
}

const char* getWaterStateLabel(float waterCm) {
  if (waterCm >= LEVEL_FULL_CM)     return "FULL TANK";
  if (waterCm >= LEVEL_NEARFULL_CM) return "NEAR FULL";
  if (waterCm >= LEVEL_HALF_CM)     return "HALF-FULL";
  if (waterCm >= LEVEL_LOW_CM)      return "LOW LEVEL";
  return "EMPTY";
}

void showWaterScreen(float waterCm, const char* stateLabel, bool sensorOk) {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Header
  display.setTextSize(1);
  display.setCursor(10, 2);
  display.println(F("WATER LEVEL METER"));
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  if (!sensorOk) {
    display.setCursor(8, 28);
    display.println(F("Sensor timeout!"));
    display.setCursor(8, 42);
    display.println(F("Check TRIG/ECHO"));
    display.display();
    return;
  }

  float waterMm = waterCm * 10.0f;
  float waterInches = waterCm / 2.54f;

  // Big cm reading
  display.setTextSize(2);
  display.setCursor(4, 18);
  display.print(waterCm, 1);
  display.print(F(" cm"));

  // mm & inches line
  display.setTextSize(1);
  display.setCursor(4, 40);
  display.print((int)round(waterMm));
  display.print(F(" mm  |  "));
  display.print(waterInches, 2);
  display.println(F(" in"));

  // State label
  display.setCursor(4, 53);
  display.print(F("State: "));
  display.println(stateLabel);

  display.display();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);

  pinMode(PIN_LED_GREEN,  OUTPUT);
  pinMode(PIN_LED_YELLOW, OUTPUT);
  pinMode(PIN_LED_ORANGE, OUTPUT);
  pinMode(PIN_LED_RED,    OUTPUT);

  // Sweep all 4 LEDs at boot so you know wiring works
  runStartupLedSweep();

  if (display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    oledReady = true;
    Serial.println(F("OLED initialized successfully."));
  } else {
    oledReady = false;
    Serial.println(F("OLED not found! Check VCC/GND/SDA(A4)/SCL(A5) or try 0x3D."));
  }

  Serial.println(F("Smart Water Level Indicator Ready."));
}

void loop() {
  float distanceCm = readFilteredDistanceCm();

  if (distanceCm < 0.0f) {
    setLevelLeds(0);
    showWaterScreen(0.0f, "ERROR", false);
    Serial.println(F("HC-SR04 timeout! Check VCC(5V), GND, TRIG(D9), ECHO(D10)."));
    delay(500);
    return;
  }

  float waterCm = TANK_HEIGHT_CM - distanceCm;
  if (waterCm < 0.0f) waterCm = 0.0f;
  if (waterCm > TANK_HEIGHT_CM) waterCm = TANK_HEIGHT_CM;

  int ledsLit = getLedCountForHeight(waterCm);
  const char* state = getWaterStateLabel(waterCm);

  setLevelLeds(ledsLit);
  showWaterScreen(waterCm, state, true);

  Serial.print(F("Gap from Sensor: "));
  Serial.print(distanceCm, 1);
  Serial.print(F(" cm | Water Height: "));
  Serial.print(waterCm, 1);
  Serial.print(F(" cm / "));
  Serial.print((int)round(waterCm * 10.0f));
  Serial.print(F(" mm | State: "));
  Serial.print(state);
  Serial.print(F(" | LEDs: "));
  Serial.println(ledsLit);

  delay(400);
}
