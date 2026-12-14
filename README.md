# Arduino Keypad Door Lock System

An iterative Arduino electronic door lock prototype built with a 4x4 matrix keypad, a servo locking mechanism, and a 16x2 I2C LCD—evolving from a basic direct-switch lock in **Week 1**, to a finite-state-machine (FSM) PIN-authenticated security system in **Week 2**, a persistent user-configurable EEPROM lock in **Week 3**, and a fully verified, documented release in **Week 4**.

## Working Demo

### Week 4 Final Demo (EEPROM Persistence, PIN Change & 30s Lockout)


https://github.com/user-attachments/assets/c6789e90-6d78-40e4-b819-114a1c7f6b86








### Earlier Prototype Walkthrough (Week 2 FSM)
https://github.com/user-attachments/assets/daf29f7b-cd6d-49bb-ae3f-b57ba38456e6

---

## Project Progression

### Week 1 — Direct Keypad-Actuated Lock
The initial prototype focused on hardware integration and basic I/O control:
- **Direct Key Triggers:** Pressing `*` rotates the servo to `180°` (`Unlocked`), and pressing `#` returns it to `0°` (`Locked`).
- **Real-Time LCD Feedback:** Displays current lock status (`Locked` / `Unlocked`) on the 16x2 I2C display.
- **Serial Debugging:** Echoes every raw keypress to the Serial Monitor at `9600` baud.

### Week 2 — PIN Authentication & Finite State Machine
The second iteration replaced direct triggers with passcode security and non-blocking state management:
- **4-Digit PIN Validation:** Required entering the hardcoded passcode (`1234`) followed by `#` to unlock, displaying `*` on the LCD to mask digits.
- **4-State Finite State Machine (FSM):** Organized behavior into `LOCKED`, `ENTERING`, `UNLOCKED`, and `LOCKOUT` states using non-blocking `millis()` timers.
- **3-Strike Lockout & Auto-Relock:** Blocked keypad input for `10` seconds after 3 consecutive incorrect PIN entries, and automatically relocked the servo after `10` seconds in the `UNLOCKED` state.
- **Full PC Serial Telemetry:** Logged keypresses, state transitions, remaining attempt counts, and timer expirations to the PC Serial Monitor at `9600` baud.

### Week 3 — Persistent EEPROM Storage, PIN Change & 30s Lockout
The third iteration removed hardcoded credentials in favor of non-volatile memory, user-configurable passcodes, and stricter lockout penalties:
- **Non-Volatile EEPROM PIN Storage:** Stores the 4-digit PIN in EEPROM addresses `0`–`3` using `EEPROM.update()` (with an `'I'` initialization flag at address `10`), ensuring custom PINs survive power loss and reboots while minimizing EEPROM write wear.
- **Authenticated PIN Change Workflow:** Pressing `A` prompts the user to verify their current PIN (`VERIFY_OLD_PIN`) before entering and saving a new 4-digit PIN (`CHANGE_PIN`). Failed verification attempts count toward the 3-strike lockout.
- **Auto-Submit on 4th Digit:** Automatically validates the 4-character buffer against EEPROM via `strcmp()` as soon as the 4th digit is pressed—eliminating the need for `#` to submit.
- **Extended 30-Second Lockout with Countdown:** Increased the 3-strike penalty from `10` seconds to `30` seconds (`30,000 ms`) with a live second-by-second countdown on the LCD.

### Week 4 — End-to-End Verification, Documentation & Final Demo
The fourth iteration focused on systematic validation, repository documentation, and full system demonstration:
- **10-Scenario Verification Suite:** Executed and verified 10 functional, boundary, fault-injection, and persistence test cases in Wokwi—validating 4th-digit auto-submit, input sanitization, debounce stability, 3-strike lockout recovery, hardware-reset EEPROM persistence, and cold-boot initialization.
- **Complete Technical Documentation:** Documented the expanded 6-state FSM, hardware pinout, library dependencies, and reproducible Wokwi/Arduino IDE setup steps.
- **Final Working Demo:** Recorded an end-to-end walkthrough demonstrating unlock/auto-relock cycles, authenticated PIN updates across hardware resets, and 30-second lockout behavior.

---

## Controls & States (Final Build)

### Controls
| Key | Action |
| :--- | :--- |
| **`0`–`9`** | Enter PIN digits (masked as `*` on the LCD; auto-submits on the 4th digit) |
| **`A`** | Initiate PIN change (from `LOCKED` state) |
| **`*`** | Cancel current PIN entry or PIN change and return to `LOCKED` |

### System States & Diagram

<img width="641" height="452" alt="Untitled Diagram drawio" src="https://github.com/user-attachments/assets/ccd56db2-ec79-43d8-93e8-f79a7cf3d9d0" />

*(Diagram reflects the core 4-state Week 2 architecture; the final firmware expands the FSM with `VERIFY_OLD_PIN` and `CHANGE_PIN` states.)*

- **`LOCKED`:** Servo rests at `0°` and LCD prompts `Enter Pin:` / `A: Change Pin`. Numeric keys transition to `ENTERING`; pressing `A` transitions to `VERIFY_OLD_PIN`.
- **`ENTERING`:** Buffers up to 4 digits and masks input with `*`. Matching the EEPROM PIN transitions to `UNLOCKED`; 3 failed attempts trigger `LOCKOUT`.
- **`VERIFY_OLD_PIN`:** Prompts `Old Pin:` and validates the 4-digit entry against EEPROM before allowing a passcode update. Incorrect entries increment the strike counter.
- **`CHANGE_PIN`:** Prompts `New Pin:`, writes the new 4-digit passcode to EEPROM via `EEPROM.update()`, displays `PIN Saved!`, and returns to `LOCKED`.
- **`UNLOCKED`:** Rotates servo to `90°` and displays `Unlocked!`. Automatically returns to `LOCKED` (`0°`) after `10,000 ms` (10 seconds).
- **`LOCKOUT`:** Suspends keypad entry and displays `Locked Out!` with a live countdown for `30,000 ms` (30 seconds) before resetting failed attempts to `0`.

---

## Hardware & Pinout
| Component | Arduino Pin |
| :--- | :--- |
| **Keypad Rows (1–4)** | `D9`, `D8`, `D7`, `D6` |
| **Keypad Columns (1–4)** | `D5`, `D4`, `D3`, `D2` |
| **Servo Motor (Signal)** | `D10` |
| **16x2 I2C LCD (`0x27`)** | `SDA` (`A4`), `SCL` (`A5`) |

## Dependencies
- `Keypad`
- `LiquidCrystal_I2C`
- `Servo` (built-in)
- `Wire` (built-in)
- `EEPROM` (built-in)

## Running the Simulation (Wokwi / Arduino IDE)
1. Clone this repository and open the sketch in **Wokwi** or **Arduino IDE**.
2. Install the `Keypad` and `LiquidCrystal_I2C` libraries if running locally.
3. Start the simulation (or upload to an Arduino Uno) and open the **Serial Monitor** at **`9600` baud** to observe state transitions and EEPROM telemetry.

---

## Verification & Test Results (Week 4 — 10 Scenarios)

All 10 functional, edge-case, and persistence scenarios were executed and verified in Wokwi against the final build:

| # | Scenario | Test Action Executed | Expected & Observed Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **1** | **Happy Path (Unlock & Auto-Relock)** | Enter the valid 4-digit PIN (`1234`) from `LOCKED` and wait 10 seconds. | Masked digits as `****`, auto-submitted on the 4th digit, rotated servo from `0°` to `90°` (`Unlocked!`), logged to Serial, and auto-relocked to `0°` after `10s`. | `[x] Pass` |
| **2** | **Idle & Unused Keys in `LOCKED`** | Leave keypad idle and press unmapped keys (`#`, `B`, `C`, `D`) while in `LOCKED`. | Ignored unmapped keys cleanly, kept servo at `0°`, and preserved the `Enter Pin:` prompt without state glitches. | `[x] Pass` |
| **3** | **Wrong PIN Rejection** | Enter an invalid 4-digit code (`9999`). | Auto-submitted on the 4th digit, denied access, incremented the failed-attempt counter (`1/3`), kept servo at `0°`, and logged failure via Serial. | `[x] Pass` |
| **4** | **Cancel Mid-Entry (`*` Key)** | Enter 2 digits (`12`), press `*` to cancel, then enter the valid PIN (`1234`). | `*` cleared the partial buffer and returned cleanly to `LOCKED`, allowing the subsequent valid PIN entry to unlock normally. | `[x] Pass` |
| **5** | **4-Digit Auto-Submit Boundary** | Rapidly press 6 digits (`123456`) in sequence. | Triggered validation immediately on the 4th digit (`1234`) without overflowing the 4-character buffer or corrupting subsequent states. | `[x] Pass` |
| **6** | **Non-Numeric Keys Mid-Entry** | Press `A`, `B`, `C`, `D`, or `#` while actively typing digits in `ENTERING` or `CHANGE_PIN`. | Ignored invalid keys without corrupting the masked `*` display or writing non-numeric characters to the PIN buffer. | `[x] Pass` |
| **7** | **Rapid / Double Key Presses** | Double-click digit keys rapidly during PIN entry and PIN updates. | Keypad debouncing prevented unintended duplicate digits from registering or double-triggering state transitions. | `[x] Pass` |
| **8** | **3-Strike Security Lockout (`30s`)** | Enter an incorrect PIN 3 consecutive times (verified across both `ENTERING` and `VERIFY_OLD_PIN`). | Entered `LOCKOUT`, blocked all keypad input, displayed a live `30s` countdown on the LCD, and reset strikes to `0` upon returning to `LOCKED`. | `[x] Pass` |
| **9** | **PIN Change & Reset Persistence** | Press `A`, verify old PIN (`1234`), save new PIN (`5678`), press the Arduino **Reset** button, and test both `1234` and `5678`. | Rejected old PIN (`1234`) and unlocked with new PIN (`5678`), confirming `EEPROM.update()` persistence across hardware resets. | `[x] Pass` |
| **10** | **Cold Boot & Serial Telemetry** | Reload Wokwi to clear virtual EEPROM (`0xFF`), start simulation, and inspect `9600` baud Serial output. | Detected missing `'I'` flag at address `10`, initialized default PIN in addresses `0`–`3`, and logged all FSM state transitions cleanly. | `[x] Pass` |
