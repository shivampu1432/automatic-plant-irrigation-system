/*
 * plant_irrigation.ino
 *
 * RECONSTRUCTED SOURCE FILE - This is NOT the original source code.
 * This sketch has been reconstructed based on project requirements
 * and specifications. The original source may have differed in structure,
 * variable names, or implementation details.
 *
 * ASSUMPTIONS:
 *   - The pin map (MOISTURE_PIN=A0, RELAY_PIN=7) is an assumption
 *     and may differ from the original hardware configuration.
 *   - Calibration values (DRY_VALUE=800, WET_VALUE=350) are assumptions
 *     based on typical sensor readings and should be verified against
 *     actual hardware sensor calibration.
 *   - The LCD I2C address (0x27) is a common default but may vary.
 *
 * Automatic Plant Irrigation System
 * Uses a soil moisture sensor and relay-controlled pump with LCD display.
 */

#include &lt;Wire.h&gt;
#include &lt;LiquidCrystal_I2C.h&gt;

// Pin definitions (ASSUMPTION - verify against actual wiring)
#define MOISTURE_PIN A0
#define RELAY_PIN 7

// LCD configuration
#define LCD_ADDRESS 0x27

// Relay configuration
#define RELAY_ACTIVE_LOW true

// Sensor calibration values (ASSUMPTION - verify with actual sensor)
#define DRY_VALUE 800
#define WET_VALUE 350

// Moisture percentage thresholds
#define DRY_THRESHOLD_PERCENT 35
#define WET_STOP_PERCENT 55

// Global objects
LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

void setup() {
  // Initialize serial communication
 Serial.begin(9600);

  // Initialize LCD
 lcd.init();
 lcd.backlight();
 lcd.setCursor(0, 0);
 lcd.print("Plant Irrigation");
 lcd.setCursor(0, 1);
 lcd.print("System Initializing");

  // Initialize relay pin
  pinMode(RELAY_PIN, OUTPUT);
  // Set relay to OFF state initially
  #if RELAY_ACTIVE_LOW
    digitalWrite(RELAY_PIN, HIGH);
  #else
    digitalWrite(RELAY_PIN, LOW);
  #endif

  delay(2000);
 lcd.clear();
}

void loop() {
  // Read moisture sensor value
 int sensorValue = analogRead(MOISTURE_PIN);

  // Compute moisture percentage
 int moisturePercent = map(sensorValue, DRY_VALUE, WET_VALUE, 0, 100);
 moisturePercent = constrain(moisturePercent, 0, 100);

 bool pumpOn = false;

  // Read current pump state to implement hysteresis
  // Check if pump was previously on
  if (digitalRead(RELAY_PIN) == (RELAY_ACTIVE_LOW ? HIGH : LOW)) {
 pumpOn = true;
  }

  // Control pump based on moisture thresholds
  if (!pumpOn &amp;&amp; moisturePercent &lt; DRY_THRESHOLD_PERCENT) {
    // Turn pump ON when moisture is below dry threshold
    #if RELAY_ACTIVE_LOW
      digitalWrite(RELAY_PIN, LOW);
    #else
      digitalWrite(RELAY_PIN, HIGH);
    #endif
 pumpOn = true;
  } else if (pumpOn &amp;&amp; moisturePercent &gt;= WET_STOP_PERCENT) {
    // Turn pump OFF when moisture reaches wet stop threshold
    #if RELAY_ACTIVE_LOW
      digitalWrite(RELAY_PIN, HIGH);
    #else
      digitalWrite(RELAY_PIN, LOW);
    #endif
 pumpOn = false;
  }

  // Print to Serial monitor
 Serial.print("Moisture: ");
 Serial.print(moisturePercent);
 Serial.println("%");
 Serial.print("Pump: ");
 Serial.println(pumpOn ? "ON" : "OFF");
 Serial.println("---");

  // Display on LCD
 lcd.setCursor(0, 0);
 lcd.print("Moist: ");
 lcd.print(moisturePercent);
 lcd.print("%   ");

 lcd.setCursor(0, 1);
 lcd.print("Pump: ");
 lcd.print(pumpOn ? "ON " : "OFF");
 lcd.print("       ");

  // Wait 1 second before next reading
  delay(1000);
}
