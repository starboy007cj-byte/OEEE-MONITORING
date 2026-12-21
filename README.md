# OEEE-MONITORING

## Retrofit IoT Monitoring System for Production and Motor-Stall Detection on Legacy Machines

**Team:** ByteForge  
**Institution:** KPR Institute of Engineering and Technology (Autonomous), Coimbatore  
**Theme:** IoT and Industrial Automation and Robotics

## Project Overview

This project is a low-cost retrofit monitoring unit designed for legacy machines that do not have a PLC, network connection, or digital data output. It uses an ESP32 and an LJ12A3-4-Z/BX inductive proximity sensor to detect passing metal parts and estimate machine status from the time elapsed since the last detected part. The unit is designed to be added without connecting to or modifying the machine's existing control wiring.

## Working Principle

1. A metal part or marker passes the inductive proximity sensor once per machine cycle.
2. The ESP32 detects the sensor transition and increments the part count.
3. The ESP32 measures the time since the most recent part detection.
4. The LEDs and buzzer indicate the current production state.

| Time since last part | LED | Buzzer | Interpretation |
|---|---|---|---|
| Less than 5 seconds | Green | Silent | Parts arriving; machine running |
| 5 to less than 10 seconds | Yellow | Intermittent beep (150 ms on, 450 ms off) | Early warning |
| 10 seconds or more | Red | Continuous | Possible stall or motor failure |

The first subsequently detected part returns the indication to green.

## Hardware

- ESP32 DevKit (30-pin, ESP-WROOM-32)
- LJ12A3-4-Z/BX inductive proximity sensor (NPN, normally open)
- Green, yellow and red LEDs with current-limiting resistors
- Buzzer module
- Breadboard and jumper wires
- Demonstration conveyor, 12 V geared DC motor, PWM speed controller and steel washers

## Pin Mapping

| Component | ESP32 connection |
|---|---|
| Proximity sensor signal | GPIO 19 (through the specified signal interface) |
| Green LED | GPIO 14 |
| Yellow LED | GPIO 27 |
| Red LED | GPIO 13 |
| Buzzer signal | GPIO 23 |

**Electrical safety:** ESP32 GPIOs are 3.3 V logic. Verify and safely interface the sensor output before connecting it to the ESP32; do not apply 12 V directly to a GPIO. Keep the motor power circuit separate from the ESP32 control connections and use a common ground only as required by the circuit design.

## Repository Structure

- `Arduino_Code/` — ESP32 firmware (to be added after the final working code is confirmed).
- `Hardware_Components/` — component list and hardware notes.
- `Circuit_Diagram/` — circuit diagram and wiring documentation.
- `Documentation/` — project overview and report-related documentation.
- `Images/` — prototype and project photographs.

## Future Scope

Planned extensions include OEE calculation (Availability, Performance and Quality), slowdown warnings, operator event buttons, a local Wi-Fi dashboard, cloud monitoring, current sensing and monitoring multiple machines.

## Current Status

The prototype hardware has been assembled. The final verified ESP32 sketch will be added to `Arduino_Code/` when supplied and confirmed. The circuit diagram and prototype photographs will be added to their respective folders as repository assets.

---
**Team ByteForge**
