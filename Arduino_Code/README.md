# ESP32 Firmware

Place the final tested Arduino sketch in this folder, for example `ByteForge_OEE_Monitor.ino`.

## Intended pin mapping
- Proximity sensor: GPIO 19
- Green LED: GPIO 14
- Yellow LED: GPIO 27
- Red LED: GPIO 13
- Buzzer: GPIO 23

## Demonstration logic
- Green: recent part detection / running state.
- Yellow: short idle interval, with intermittent buzzer.
- Red: prolonged idle interval, with continuous buzzer.

The report's demonstration thresholds are 5 seconds and 10 seconds. Confirm these match the final firmware before presenting. Test components individually and verify sensor voltage compatibility before connecting the complete circuit.