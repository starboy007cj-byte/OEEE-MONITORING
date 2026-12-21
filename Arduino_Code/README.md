# ESP32 Firmware

The initial combined prototype sketch is:

- `ByteForge_OEE_ESP32.ino`

## Board and libraries

- ESP32 DevKit V1, ESP-WROOM-32, 30-pin
- Adafruit GFX Library
- Adafruit SSD1306

## Pin mapping

| Component | ESP32 pin |
|---|---|
| Proximity sensor interface output | GPIO19 |
| Green LED | GPIO14 |
| Yellow LED | GPIO27 |
| Red LED | GPIO13 |
| Passive buzzer | GPIO23 |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |
| Button 1 — NO PROBLEM | GPIO32 |
| Button 2 — A LITTLE BREAKDOWN | GPIO33 |
| Button 3 — MACHINE BROKE DOWN | GPIO25 |
| Button 4 — PLANNED BREAK | GPIO26 |

OLED I2C address in the sketch: `0x3C`.

## Behaviour

- Automatic mode: a new sensor pulse increments the part count.
- Less than 5 seconds since the last part: green / normal.
- 5 to less than 10 seconds: yellow / intermittent passive-buzzer tone.
- 10 seconds or more: red / continuous tone.
- A new part pulse in automatic mode returns the indicator to green.
- Button 1: NO PROBLEM, green, buzzer off, automatic mode.
- Button 2: A LITTLE BREAKDOWN, yellow, intermittent beep.
- Button 3: MACHINE BROKE DOWN, red, continuous buzzer.
- Button 4: PLANNED BREAK, yellow, buzzer off.

## Critical sensor electrical warning

The LJ12A3-4-Z/BX is a 12 V NPN normally-open sensor. **Do not connect its black output directly to GPIO19.** Use a suitable signal-conditioning / isolation interface that presents a verified 3.3 V logic signal to the ESP32. The sketch assumes an active-LOW signal from that interface.

## Important status

This is an initial prototype sketch, not a verified production controller. Check actual wiring, OLED address, button pin order, LED polarity and sensor-interface output polarity. Test the sensor input and motor/industrial machine isolation separately. Full OEE calculations are not yet implemented; this sketch counts parts and displays machine status.