#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

Servo s1;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const char number_of_rows = 4;
const char number_of_columns = 4;
char row_pins[number_of_rows] = {9, 8, 7, 6};
char column_pins[number_of_columns] = {5, 4, 3, 2};
char key_array[number_of_rows][number_of_columns] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

Keypad k = Keypad(makeKeymap(key_array), row_pins, column_pins, number_of_rows, number_of_columns);

enum LockState {
  LOCKED,
  ENTERING,
  UNLOCKED,
  LOCKOUT
};

LockState currentState = LOCKED;
String enteredPin = "";
unsigned long unlockTime = 0;
unsigned long lockoutTime = 0;
int failedAttempts = 0;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  s1.attach(10);
  s1.write(0);

  lcd.print("Enter Pin:");
  Serial.println("=== Keypad Lock Ready ===");
  Serial.println("State: LOCKED | Enter Pin:");
}

void loop() {
  char key_pressed = k.getKey();

  // Log every physical keypress to PC Serial Monitor
  if (key_pressed) {
    Serial.print("Key pressed: ");
    Serial.println(key_pressed);
  }

  switch (currentState) {
    case LOCKED:
      if (key_pressed >= '0' && key_pressed <= '9') {
        enteredPin = String(key_pressed);
        currentState = ENTERING;
        lcd.clear();
        lcd.print("Pin: *");
        Serial.println("State: ENTERING");
      }
      break;

    case ENTERING:
      if (key_pressed) {
        if (key_pressed >= '0' && key_pressed <= '9') {
          enteredPin += key_pressed;
          lcd.print('*');
        } 
        else if (key_pressed == '*') {
          enteredPin = "";
          currentState = LOCKED;
          lcd.clear();
          lcd.print("Enter Pin:");
          Serial.println("PIN cleared -> State: LOCKED");
        } 
        else if (key_pressed == '#') {
          if (enteredPin == "1234") {
            failedAttempts = 0;
            enteredPin = "";
            currentState = UNLOCKED;
            unlockTime = millis();
            s1.write(90);
            lcd.clear();
            lcd.print("Unlocked!");
            Serial.println("Access Granted -> State: UNLOCKED (Auto-relock in 10s)");
          } else {
            enteredPin = "";
            failedAttempts++;
            if (failedAttempts >= 3) {
              currentState = LOCKOUT;
              lockoutTime = millis();
              lcd.clear();
              lcd.print("Locked Out!");
              Serial.println("3 failed attempts -> State: LOCKOUT (10s)");
            } else {
              lcd.clear();
              lcd.print("Wrong Pin");
              Serial.print("Wrong PIN! Attempts remaining: ");
              Serial.println(3 - failedAttempts);
              delay(1000);
              lcd.clear();
              lcd.print("Enter Pin:");
              currentState = LOCKED;
              Serial.println("State: LOCKED");
            }
          }
        }
      }
      break;

    case UNLOCKED:
      if (millis() - unlockTime >= 10000) {
        currentState = LOCKED;
        s1.write(0);
        lcd.clear();
        lcd.print("Locked");
        enteredPin = "";
        Serial.println("10s elapsed -> Auto-relocked (State: LOCKED)");
      }
      break;

    case LOCKOUT:
      if (millis() - lockoutTime >= 10000) {
        failedAttempts = 0;
        currentState = LOCKED;
        lcd.clear();
        lcd.print("Enter Pin:");
        Serial.println("Lockout ended -> State: LOCKED");
      }
      break;
  }
}