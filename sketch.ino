#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <EEPROM.h>

Servo s1;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte number_of_rows = 4;
const byte number_of_columns = 4;
byte row_pins[number_of_rows] = {9, 8, 7, 6};
byte column_pins[number_of_columns] = {5, 4, 3, 2};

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
  LOCKOUT,
  VERIFY_OLD_PIN,
  CHANGE_PIN
};

const unsigned long UNLOCK_DURATION = 10000UL;   // 10 seconds
const unsigned long LOCKOUT_DURATION = 30000UL;  // 30 seconds
const int EEPROM_INIT_ADDR = 10;
const char EEPROM_INIT_FLAG = 'I';

LockState currentState = LOCKED;
char enteredPin[5];
byte pinLength = 0;
unsigned long unlockTime = 0;
unsigned long lockoutTime = 0;
int lastDisplayedSeconds = -1;
int failedAttempts = 0;

void getStoredPin(char *pinBuffer) {
  for (int i = 0; i < 4; i++) {
    pinBuffer[i] = EEPROM.read(i);
  }
  pinBuffer[4] = '\0';
}

void saveStoredPin(const char *newPin) {
  for (int i = 0; i < 4; i++) {
    EEPROM.update(i, newPin[i]);
  }
  EEPROM.update(EEPROM_INIT_ADDR, EEPROM_INIT_FLAG);
}

void showLockedScreen() {
  pinLength = 0;
  enteredPin[0] = '\0';
  currentState = LOCKED;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Pin:");
  lcd.setCursor(0, 1);
  lcd.print("A: Change Pin");
  Serial.println("State: LOCKED");
}

void triggerLockout() {
  pinLength = 0;
  enteredPin[0] = '\0';
  currentState = LOCKOUT;
  lockoutTime = millis();
  lastDisplayedSeconds = -1;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Locked Out!");
  Serial.println("3 failed attempts -> State: LOCKOUT (30s)");
}

void handleWrongPin() {
  pinLength = 0;
  enteredPin[0] = '\0';
  failedAttempts++;

  if (failedAttempts >= 3) {
    triggerLockout();
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Wrong Pin!");
    lcd.setCursor(0, 1);
    lcd.print("Tries left: ");
    lcd.print(3 - failedAttempts);
    Serial.print("Wrong PIN! Attempts remaining: ");
    Serial.println(3 - failedAttempts);
    delay(1000);
    showLockedScreen();
  }
}

void setup() {
  Serial.begin(9600);

  if (EEPROM.read(EEPROM_INIT_ADDR) != EEPROM_INIT_FLAG) {
    saveStoredPin("1234");
    Serial.println("First boot: initialized EEPROM with default PIN 1234");
  }

  char savedPin[5];
  getStoredPin(savedPin);
  Serial.print("Loaded PIN from EEPROM: ");
  Serial.println(savedPin);

  lcd.init();
  lcd.backlight();
  s1.attach(10);
  s1.write(0);

  Serial.println("=== Keypad Lock Ready ===");
  showLockedScreen();
}

void loop() {
  char key_pressed = k.getKey();

  if (key_pressed) {
    Serial.print("Key pressed: ");
    Serial.println(key_pressed);
  }

  switch (currentState) {
    case LOCKED:
      if (key_pressed >= '0' && key_pressed <= '9') {
        enteredPin[0] = key_pressed;
        pinLength = 1;
        currentState = ENTERING;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Enter Pin:");
        lcd.setCursor(0, 1);
        lcd.print("Pin: *");
        Serial.println("State: ENTERING");
      } else if (key_pressed == 'A') {
        pinLength = 0;
        enteredPin[0] = '\0';
        currentState = VERIFY_OLD_PIN;
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Old Pin:");
        lcd.setCursor(0, 1);
        lcd.print("Pin: ");
        Serial.println("State: VERIFY_OLD_PIN");
      }
      break;

    case ENTERING:
      if (key_pressed) {
        if (key_pressed == '*') {
          Serial.println("PIN entry cancelled");
          showLockedScreen();
        } else if (key_pressed >= '0' && key_pressed <= '9') {
          enteredPin[pinLength++] = key_pressed;
          lcd.print('*');

          if (pinLength == 4) {
            enteredPin[4] = '\0';
            char savedPin[5];
            getStoredPin(savedPin);

            if (strcmp(enteredPin, savedPin) == 0) {
              failedAttempts = 0;
              pinLength = 0;
              currentState = UNLOCKED;
              unlockTime = millis();
              s1.write(90);
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("Unlocked!");
              Serial.println("Access Granted -> State: UNLOCKED (10s)");
            } else {
              handleWrongPin();
            }
          }
        }
      }
      break;

    case VERIFY_OLD_PIN:
      if (key_pressed) {
        if (key_pressed == '*') {
          Serial.println("PIN change cancelled");
          showLockedScreen();
        } else if (key_pressed >= '0' && key_pressed <= '9') {
          enteredPin[pinLength++] = key_pressed;
          lcd.print('*');

          if (pinLength == 4) {
            enteredPin[4] = '\0';
            char savedPin[5];
            getStoredPin(savedPin);

            if (strcmp(enteredPin, savedPin) == 0) {
              failedAttempts = 0;
              pinLength = 0;
              enteredPin[0] = '\0';
              currentState = CHANGE_PIN;
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("New Pin:");
              lcd.setCursor(0, 1);
              lcd.print("Pin: ");
              Serial.println("Old PIN verified -> State: CHANGE_PIN");
            } else {
              handleWrongPin();
            }
          }
        }
      }
      break;

    case CHANGE_PIN:
      if (key_pressed) {
        if (key_pressed == '*') {
          Serial.println("New PIN entry cancelled");
          showLockedScreen();
        } else if (key_pressed >= '0' && key_pressed <= '9') {
          enteredPin[pinLength++] = key_pressed;
          lcd.print('*');

          if (pinLength == 4) {
            enteredPin[4] = '\0';
            saveStoredPin(enteredPin);
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("PIN Saved!");
            Serial.print("New PIN saved to EEPROM: ");
            Serial.println(enteredPin);
            delay(1500);
            showLockedScreen();
          }
        }
      }
      break;

    case UNLOCKED:
      if (millis() - unlockTime >= UNLOCK_DURATION) {
        s1.write(0);
        Serial.println("10s elapsed -> Auto-relocked");
        showLockedScreen();
      }
      break;

    case LOCKOUT: {
      unsigned long elapsed = millis() - lockoutTime;
      if (elapsed >= LOCKOUT_DURATION) {
        failedAttempts = 0;
        Serial.println("30s lockout ended");
        showLockedScreen();
      } else {
        int secondsLeft = (LOCKOUT_DURATION - elapsed + 999) / 1000;
        if (secondsLeft != lastDisplayedSeconds) {
          lastDisplayedSeconds = secondsLeft;
          lcd.setCursor(0, 1);
          lcd.print("Wait: ");
          lcd.print(secondsLeft);
          lcd.print("s   ");
        }
      }
      break;
    }
  }
}