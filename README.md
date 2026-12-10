# Arduino Keypad Door Lock System

An iterative Arduino electronic door lock prototype built with a 4x4 matrix keypad, a servo locking mechanism, and a 16x2 I2C LCD—evolving from a basic direct-switch lock in **Week 1** to a finite-state-machine (FSM) PIN-authenticated security system in **Week 2**.

## Working Demo

<!-- Drag and drop your .mp4/.mov file here in the GitHub web editor to auto-generate the embedded player -->


https://github.com/user-attachments/assets/daf29f7b-cd6d-49bb-ae3f-b57ba38456e6





---

## Project Progression

### Week 1 — Direct Keypad-Actuated Lock
The initial prototype focused on hardware integration and basic I/O control:
* **Direct Key Triggers:** Pressing `*` rotates the servo to `180°` (`Unlocked`), and pressing `#` returns it to `0°` (`Locked`).
* **Real-Time LCD Feedback:** Displays current lock status (`Locked` / `Unlocked`) on the 16x2 I2C display.
* **Serial Debugging:** Echoes every raw keypress to the Serial Monitor at `9600` baud.

### Week 2 — PIN Authentication & Finite State Machine
The second iteration replaced direct triggers with passcode security and non-blocking state management:
* **4-Digit PIN Validation:** Requires entering the passcode (`1234`) followed by `#` to unlock, displaying `*` on the LCD to mask digits.
* **4-State Finite State Machine (FSM):** Organizes behavior into `LOCKED`, `ENTERING`, `UNLOCKED`, and `LOCKOUT` states using non-blocking `millis()` timers.
* **3-Strike Lockout & Auto-Relock:** Blocks keypad input for `10` seconds after 3 consecutive incorrect PIN entries, and automatically relocks the servo after `10` seconds in the `UNLOCKED` state.
* **Full PC Serial Telemetry:** Logs keypresses, state transitions, remaining attempt counts, and timer expirations to the PC Serial Monitor at `9600` baud.

---

## Week 2 Controls & States

### Controls
| Key | Action |
| :--- | :--- |
| **`0`–`9`** | Enter PIN digits (masked as `*` on the LCD) |
| **`#`** | Submit entered PIN |
| **`*`** | Clear current entry and reset to `LOCKED` |

### System States & Diagram

<img width="641" height="452" alt="Untitled Diagram drawio" src="https://github.com/user-attachments/assets/ccd56db2-ec79-43d8-93e8-f79a7cf3d9d0" />


* **`LOCKED`:** Servo rests at `0°`. Captures the first numeric keypress and transitions to `ENTERING`.
* **`ENTERING`:** Buffers digits and updates LCD masking. Validating `1234` transitions to `UNLOCKED`; 3 failed attempts trigger `LOCKOUT`.
* **`UNLOCKED`:** Rotates servo to `90°` and displays `Unlocked!`. Automatically returns to `LOCKED` (`0°`) after `10,000 ms` (10 seconds).
* **`LOCKOUT`:** Suspends keypad entry and displays `Locked Out!` for `10,000 ms` before resetting failed attempts to `0`.

---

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
