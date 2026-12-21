# Hardware Components

| Component | Purpose | Notes |
|---|---|---|
| ESP32 DevKit (ESP-WROOM-32, 30-pin) | Main controller | Confirm board pin labels before wiring. |
| LJ12A3-4-Z/BX inductive proximity sensor | Detects passing metal parts | NPN, normally-open type; use a suitable voltage-level interface. |
| Green LED | Running / recent detection indication | Use a current-limiting resistor. |
| Yellow LED | Short-idle indication | Use a current-limiting resistor. |
| Red LED | Prolonged-idle alert | Use a current-limiting resistor. |
| Passive buzzer | Audible state alert | Use a suitable driver if required. |
| Demonstration conveyor / metal target | Simulates production movement | Keep clear of moving parts. |
| Regulated power supply | Powers the prototype | Keep motor power separate from ESP32 power. |

## Pin mapping
- Sensor signal: GPIO 19
- Green LED: GPIO 14
- Yellow LED: GPIO 27
- Red LED: GPIO 13
- Buzzer: GPIO 23

## Electrical safety
Check the sensor datasheet and output circuit. Do not connect a sensor output directly to an ESP32 GPIO unless its voltage is confirmed safe; ESP32 GPIOs are 3.3 V logic.