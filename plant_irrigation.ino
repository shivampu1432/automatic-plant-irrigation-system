#include &lt;Wire.h&gt;
#include &lt;LiquidCrystal_I2C.h&gt;

const byte MOISTURE_PIN = A0;
const byte RELAY_PIN = 7;
const byte LCD_ADDRESS = 0x27; // Common address; change to 0x3F if required
const bool RELAY_ACTIVE_LOW = true;

// Calibrate these two values for your sensor and soil.
// Read the raw sensor value in dry and wet soil, then replace these values.
const int DRY_VALUE = 800;
const int WET_VALUE = 350;
const int DRY_THRESHOLD_PERCENT = 35;
const int WET_STOP_PERCENT = 55; // hysteresis prevents rapid relay switching

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
bool pumpOn = false;

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LOW ? (on ? LOW : HIGH) : (on ? HIGH : LOW));
}

int moisturePercent(int raw) {
 long pct = map(raw, DRY_VALUE, WET_VALUE, 0, 100);
  return constrain((int)pct, 0, 100);
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false); // keep pump OFF at startup
 Serial.begin(9600);
 lcd.init();
 lcd.backlight();
 lcd.setCursor(0, 0);
 lcd.print("Plant Irrigation");
 lcd.setCursor(0, 1);
 lcd.print("System Starting");
  delay(1500);
}

void loop() {
 int raw = analogRead(MOISTURE_PIN);
 int moisture = moisturePercent(raw);

  // Start watering when dry; stop only after reaching the higher wet threshold.
  if (!pumpOn &amp;&amp; moisture &lt; DRY_THRESHOLD_PERCENT) setPump(true);
  else if (pumpOn &amp;&amp; moisture &gt;= WET_STOP_PERCENT) setPump(false);

 lcd.clear();
 lcd.setCursor(0, 0);
 lcd.print("Moisture: ");
 lcd.print(moisture);
 lcd.print("%");
 lcd.setCursor(0, 1);
 lcd.print("Pump: ");
 lcd.print(pumpOn ? "ON" : "OFF");

 Serial.print("Raw="); Serial.print(raw);
 Serial.print(" Moisture="); Serial.print(moisture);
 Serial.print("% Pump="); Serial.println(pumpOn ? "ON" : "OFF");
  delay(1000);
}
