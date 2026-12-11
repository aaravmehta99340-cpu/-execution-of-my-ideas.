/*
 * Smart AQI Monitoring System (MQ-135 + Arduino Uno + 0.96" I2C OLED + 3 LEDs)
 * ---------------------------------------------------------------------------
 * Required Libraries (install in Arduino IDE -> Library Manager):
 *   1. Adafruit SSD1306
 *   2. Adafruit GFX Library
 *
 * Wiring Summary (4-pin I2C OLED):
 *   MQ-135 VCC -> 5V        | OLED VCC -> 5V (check label!)
 *   MQ-135 GND -> GND       | OLED GND -> GND
 *   MQ-135 AO  -> A0        | OLED SDA -> A4
 *                           | OLED SCL -> A5
 *   Green LED  (+ via 220R) -> D2
 *   Yellow LED (+ via 220R) -> D3
 *   Red LED    (+ via 220R) -> D4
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
const int PIN_MQ135      = A0; // Analog output (AO) of MQ-135
const int PIN_LED_GREEN  = 2;  // OK (0 - 400 PPM)
const int PIN_LED_YELLOW = 3;  // Average (401 - 1000 PPM)
const int PIN_LED_RED    = 4;  // Severe (> 1000 PPM)

// -------------------- AQI Thresholds ----------------------
const int PPM_OK_MAX      = 400;
const int PPM_AVERAGE_MAX = 1000;

// -------------------- Sensor Settings ---------------------
// Brand-new MQ-135 sensors usually read around 120-260 raw ADC in clean indoor air.
// If your clean room reads higher/lower in Serial Monitor, adjust RAW_TO_PPM_SCALE
// or RAW_CLEAN_OFFSET below.
const int WARMUP_SECONDS   = 15;   // Short demo warm-up (sensor stabilizes best after 2-3 mins)
const int SAMPLE_COUNT     = 10;   // Average 10 readings to avoid jumpy numbers
const int RAW_CLEAN_OFFSET = 50;   // Minimum ADC baseline offset
const float PPM_PER_STEP   = 2.2;  // Scales raw gas change into demo PPM range (0 - ~2000)

void setStatusLeds(bool greenOn, bool yellowOn, bool redOn) {
  digitalWrite(PIN_LED_GREEN,  greenOn  ? HIGH : LOW);
  digitalWrite(PIN_LED_YELLOW, yellowOn ? HIGH : LOW);
  digitalWrite(PIN_LED_RED,    redOn    ? HIGH : LOW);
}

void runStartupLedTest() {
  setStatusLeds(true, false, false);
  delay(250);
  setStatusLeds(false, true, false);
  delay(250);
  setStatusLeds(false, false, true);
  delay(250);
  setStatusLeds(false, false, false);
}

int readSmoothedRaw() {
  long sum = 0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    sum += analogRead(PIN_MQ135);
    delay(20);
  }
  return (int)(sum / SAMPLE_COUNT);
}

int convertRawToPpm(int rawValue) {
  int adjusted = rawValue - RAW_CLEAN_OFFSET;
  if (adjusted < 0) adjusted = 0;
  int ppm = (int)(adjusted * PPM_PER_STEP);
  return constrain(ppm, 0, 5000);
}

const char* getAirStateLabel(int ppm) {
  if (ppm <= PPM_OK_MAX) {
    return "OK";
  } else if (ppm <= PPM_AVERAGE_MAX) {
    return "AVERAGE";
  } else {
    return "SEVERE";
  }
}

void showWarmupScreen(int secondsLeft) {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(10, 6);
  display.println(F("SMART AQI MONITOR"));
  display.drawLine(0, 18, 127, 18, SSD1306_WHITE);

  display.setCursor(12, 28);
  display.println(F("Warming MQ-135..."));

  display.setTextSize(2);
  display.setCursor(44, 44);
  display.print(secondsLeft);
  display.println(F("s"));
  display.display();
}

void showAqiScreen(int ppm, const char* stateLabel) {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Top title
  display.setTextSize(1);
  display.setCursor(10, 2);
  display.println(F("SMART AQI MONITOR"));
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  // Main PPM number
  display.setTextSize(2);
  display.setCursor(4, 20);
  display.print(ppm);
  display.print(F(" PPM"));

  // Exact status format: "AQI: 210 PPM | OK"
  display.setTextSize(1);
  display.setCursor(4, 46);
  display.print(F("AQI: "));
  display.print(ppm);
  display.print(F(" PPM | "));
  display.println(stateLabel);

  display.display();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_LED_GREEN,  OUTPUT);
  pinMode(PIN_LED_YELLOW, OUTPUT);
  pinMode(PIN_LED_RED,    OUTPUT);

  // Blink all 3 LEDs once at power-on so you know wiring works
  runStartupLedTest();

  // Start 0.96" I2C OLED
  if (display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    oledReady = true;
    Serial.println(F("OLED initialized successfully."));
  } else {
    oledReady = false;
    Serial.println(F("OLED not found! Check VCC/GND/SDA(A4)/SCL(A5) or try 0x3D."));
  }

  Serial.println(F("Smart AQI Monitoring System Starting..."));

  // Warm-up countdown so the MQ-135 heater heats up a bit first
  for (int sec = WARMUP_SECONDS; sec > 0; sec--) {
    showWarmupScreen(sec);
    Serial.print(F("Warming up MQ-135: "));
    Serial.print(sec);
    Serial.println(F("s"));
    delay(1000);
  }
}

void loop() {
  int raw = readSmoothedRaw();
  int ppm = convertRawToPpm(raw);
  const char* state = getAirStateLabel(ppm);

  // Light the single matching status LED
  if (ppm <= PPM_OK_MAX) {
    setStatusLeds(true, false, false);
  } else if (ppm <= PPM_AVERAGE_MAX) {
    setStatusLeds(false, true, false);
  } else {
    setStatusLeds(false, false, true);
  }

  // Update OLED
  showAqiScreen(ppm, state);

  // Print debug info to PC Serial Monitor (9600 baud)
  Serial.print(F("Raw ADC: "));
  Serial.print(raw);
  Serial.print(F(" | AQI: "));
  Serial.print(ppm);
  Serial.print(F(" PPM | "));
  Serial.println(state);

  delay(800);
}
