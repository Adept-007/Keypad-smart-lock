# Keypad Smart Lock System

An Arduino-based electronic lock prototype controlled by a 4x4 matrix keypad, using a servo motor for the locking mechanism and a 16x2 I2C LCD for real-time status display.

## How It Works
* **Unlock (`*`):** Rotates the servo motor to `180°` and displays `Unlocked` on the LCD.
* **Lock (`#`):** Rotates the servo motor to `0°` and displays `Locked` on the LCD.
* **Serial Logging:** Outputs every pressed key to the Serial Monitor at `9600` baud.

## Hardware & Pinout
| Component | Arduino Pin |
| :--- | :--- |
| **Keypad Rows (1–4)** | `D9`, `D8`, `D7`, `D6` |
| **Keypad Columns (1–4)** | `D5`, `D4`, `D3`, `D2` |
| **Servo Motor (Signal)** | `D10` |
| **16x2 I2C LCD (`0x27`)** | `SDA` (`A4`), `SCL` (`A5`) |

## Dependencies
* `Keypad`
* `LiquidCrystal_I2C`
* `Servo` (built-in)
* `Wire` (built-in)
## Simulation
Tested in Wokwi: [(https://wokwi.com/projects/482671002075954177)]
