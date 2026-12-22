# Smart Alarm Clock

Arduino / ATmega8 project repository for `smart_alarm_clock.ino`.

> **Current status:** The uploaded sketch currently implements the **10kΩ NTC thermistor temperature monitor** displaying Celsius and Fahrenheit on a 16×2 I2C LCD (`0x27`). Real-time clock (RTC) and alarm features are not yet present in this file.

## Features (Currently Implemented)

- Reads a 10kΩ NTC thermistor on analog pin `A0` (ATmega8 physical pin 23 / `PC0`).
- Computes temperature using the Steinhart–Hart **B-parameter equation** (`B = 3950`).
- Displays both **Celsius (`°C`)** and **Fahrenheit (`°F`)** on a 16×2 I2C LCD.
- Shows a boot splash screen (`System Boot...` / `welcome sreenath`) for 2 seconds on startup.
- Refreshes readings every 500 ms.

## Hardware Requirements

| Component | Specification |
| --- | --- |
| Microcontroller | ATmega8 (or compatible Arduino board, e.g. Uno / Nano) |
| Display | 16×2 Character LCD with I2C backpack (address `0x27`) |
| Sensor | 10kΩ NTC thermistor (`B = 3950`, nominal 25°C) |
| Resistor | 10kΩ fixed resistor (for voltage divider) |
| Misc | Breadboard and jumper wires, 5V power supply |

## Wiring

### Thermistor Voltage Divider

The calculation in the sketch (`seriesResistor / ((1023.0 / analogValue) - 1.0)`) expects the thermistor on the **low side (GND)** and the fixed 10kΩ resistor on the **high side (5V)**:

```text
5V ──── [ 10kΩ Resistor ] ────┬──── A0 (ATmega8 Pin 23 / PC0)
                              │
                        [ 10kΩ NTC ]
                              │
GND ──────────────────────────┘
```

### I2C 16×2 LCD (`0x27`)

| LCD Pin | ATmega8 (DIP-28) | Arduino Uno / Nano |
| --- | --- | --- |
| `VCC` | 5V | 5V |
| `GND` | GND | GND |
| `SDA` | Pin 27 (`PC4`) | `A4` |
| `SCL` | Pin 28 (`PC5`) | `A5` |

## Software & Libraries

- [Arduino IDE](https://www.arduino.cc/en/software) (1.8.x or 2.x)
- Built-in library: `Wire`
- External library: `LiquidCrystal_I2C` (install via **Sketch → Include Library → Manage Libraries…**)
- *(Optional for standalone ATmega8)*: [MiniCore](https://github.com/MCUdude/MiniCore) board package

## Configuration

Key constants at the top of [smart_alarm_clock.ino](smart_alarm_clock.ino):

| Constant | Default Value | Description |
| --- | --- | --- |
| `lcd` address / size | `0x27`, `16`, `2` | I2C address and LCD dimensions |
| `thermistorPin` | `A0` | Analog input pin (`PC0` on ATmega8) |
| `seriesResistor` | `10000.0` | Fixed series resistor value in ohms |
| `nominalResistance` | `10000.0` | Thermistor resistance at 25°C in ohms |
| `nominalTemperature` | `25.0` | Reference temperature in °C |
| `bCoefficient` | `3950.0` | Thermistor Beta coefficient |

## Getting Started

1. Clone or download this repository.
2. Open `smart_alarm_clock.ino` in the Arduino IDE (keep it inside a folder named `smart_alarm_clock`).
3. Install the `LiquidCrystal_I2C` library from Library Manager.
4. Select your board (e.g., **ATmega8** via MiniCore, or **Arduino Uno / Nano**) and COM port.
5. Click **Upload**.

## Repository Structure

```text
smart_alarm_clock/
├── smart_alarm_clock.ino   # Main Arduino sketch
├── README.md               # Project documentation and wiring guide
├── .gitignore              # Ignored build, editor, and OS files
└── LICENSE                 # MIT License
```

## Notes / Known Improvements

- In `loop()`, the comment mentions waiting 1 second while the code uses `delay(500)`.
- Guarding `analogValue` against `0` and `1023` avoids division by zero if the thermistor is disconnected or shorted.
- Add RTC (e.g., DS3231 / DS1307) and buzzer/button alarm code when integrating the full clock functionality.

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.
