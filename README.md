# GPU fan controller

Measures a heatsink and speeds up a PC fan as it warms, quietly.

**[Try it in your browser](https://nodenexus.github.io/Temperature_meter_GPU/)**

[![GPU fan controller, shown in its browser demo](https://nodenexus.github.io/Temperature_meter_GPU/preview.png)](https://nodenexus.github.io/Temperature_meter_GPU/)

## What it does

- Starts the fan at 35 °C, reaches full speed at 60 °C and stops below 32 °C.
- Drives the fan at 25 kHz, as PC fans expect, so it does not whine.
- Reads the sensor in steps of about 0.1 °C.
- Runs the fan at full speed when the sensor fails, because too much cooling is the safe mistake.

## Parts

- Arduino Uno
- LM35 temperature sensor
- 4-pin PC fan and a 12 V supply
- 16×2 LCD (parallel)
- 10 kΩ potentiometer for the contrast

## Wiring

| Part | Pin | Board |
|---|---|---|
| LM35 | OUT | A0 |
| Fan | PWM (4th wire) | D9 |
| LCD | RS, EN | D12, D11 |
| LCD | D4 to D7 | D5, D4, D3, D2 |

The fan runs from 12 V. Join the 12 V ground to the Arduino ground. Sensor and display take 5 V, and the display's RW pin goes to GND.

## Build it

1. Open `Temp_gpu.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. Fix the LM35 to the heatsink with thermal tape, away from the fan's airflow.

Libraries, from the Arduino Library Manager: LiquidCrystal 1.0.7.

## Settings

At the top of `Temp_gpu.ino`:

| Setting | Default | What it does |
|---|---|---|
| `FAN_START_C`, `FAN_FULL_C` | 35, 60 | Where the fan starts and where it reaches full speed. |
| `FAN_STOP_C` | 32 | Lower than the start, so the fan does not stutter. |
| `MIN_FAN_PCT` | 30 | Slowest speed that still turns your fan. |

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- It measures the outside of the heatsink. The chip inside is hotter.
- The LM35 connected this way reads from about 2 °C to 107 °C.

## Licence

[MIT](LICENSE)
