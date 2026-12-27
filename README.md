# Automatic Plant Irrigation System

An automated plant irrigation system built using **Arduino UNO** that monitors soil moisture and controls water pump operation automatically.

## Overview

This project implements a smart irrigation solution that automatically waters plants based on soil moisture levels, reducing manual intervention and water wastage.

## Components Used

- **Arduino UNO** — Microcontroller for system control
- **Capacitive Soil Moisture Sensor** — Measures soil moisture levels without corroding
- **Relay Module** — Switches the water pump on/off based on sensor readings
- **Water Pump** — Delivers water to the plants when irrigation is needed

## Working Principle

The capacitive soil moisture sensor continuously monitors the soil moisture level and sends readings to the Arduino UNO. When the moisture level drops below a set threshold, the Arduino activates the relay module, which turns on the water pump. Once the soil reaches the desired moisture level, the pump is switched off automatically.

## Implementation

- **Simulation:** The system logic was first simulated to verify the control algorithm
- **Hardware Implementation:** The system was then implemented on actual hardware with the Arduino UNO and connected components

## Tech Stack

- **Microcontroller:** Arduino UNO
- **Programming:** C/C++ (Arduino)
- **Sensors:** Capacitive soil moisture sensor
- **Actuators:** Relay module, water pump

## Future Scope

- Source code files can be added to this repository
- Circuit diagrams can be added for reference
- Integration with IoT platforms for remote monitoring

## Author

**Shivam** — Third-year ECE student at Dayananda Sagar College of Engineering, Bengaluru
