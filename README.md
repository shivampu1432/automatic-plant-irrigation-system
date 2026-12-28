# Automatic Plant Irrigation System

[Arduino UNO sketch](plant_irrigation.ino) for a relay-controlled water pump. A capacitive soil moisture sensor provides the input. The controller displays moisture and pump state on a 16×2 I²C LCD and logs them with the raw sensor reading once per loop, roughly every second.

## Pump control

| Calculated moisture | Pump action |
| --- | --- |
| Below 35% | Switch on |
| 35% to below 55% | Keep the previous state |
| 55% or higher | Switch off |

The gap between thresholds prevents rapid switching. At 45%, for example, a running pump stays on and an idle pump stays off.

## Arduino UNO connections

| Signal | UNO pin | Sketch setting |
| --- | --- | --- |
| Sensor analog output | A0 | MOISTURE_PIN |
| Relay control input | D7 | RELAY_PIN, active low by default |
| LCD data | A4 / SDA | I²C |
| LCD clock | A5 / SCL | I²C |

These are signal connections only. Check the modules’ power requirements and the relay’s load rating. Use a suitable separate supply for the pump. Do not power it from a GPIO pin.

## Setup and calibration

1. Open [plant_irrigation.ino](plant_irrigation.ino) in the Arduino IDE. If prompted, let the IDE put the sketch in a folder named `plant_irrigation`. Select Arduino Uno.
2. The sketch uses Wire and LiquidCrystal_I2C. Use a LiquidCrystal_I2C version supporting `lcd.init()` and `lcd.backlight()`. Check the LCD address (default `0x27`) and relay polarity (`RELAY_ACTIVE_LOW`).
3. Keep the pump disconnected during calibration. Upload the sketch and open Serial Monitor at **9600 baud**.
4. Record the `Raw` readings in dry and wet soil. Replace `DRY_VALUE` (800) and `WET_VALUE` (350) with your distinct readings and upload again. The displayed percentage is a relative scale between these reference points.
5. Check the relay behavior at both thresholds before connecting the pump.

## Verification status

The table describes expected behavior from the source. This repository does not include simulation results or hardware test records.

## Author

Purushottam Kumar Mishra · ECE, Dayananda Sagar College of Engineering, Bengaluru
