#include <Arduino.h>
#include "rfid_mgr.h"
#include "keypad_mgr.h"
#include "auth_mgr.h"
#include "sensors_mgr.h"

enum SystemMode {
  MODE_NORMAL,
  MODE_UNLOCKED,
  MODE_ADMIN_MENU,
  MODE_ADMIN_CHANGE_PASS,
  MODE_ADMIN_WRITE_RFID,
  MODE_ADMIN_CLEAR_RFID
};

enum ArmMode {
  ARM_OFF,
  ARM_DAY_PIR,
  ARM_NIGHT_LDR,
  ARM_BOTH
};

static SystemMode mode = MODE_NORMAL;
static ArmMode armMode = ARM_OFF;
static const char* RFID_TOKEN = "MahbodDoor1405";
static bool AlarmActivated = false;

MFRC522::MIFARE_Key getDefaultKey() {
  MFRC522::MIFARE_Key key;
  for (byte i = 0; i < 6; i++) key.keyByte[i] = 0xFF;
  return key;
}

void cycleArmMode() {
  static int __armmode = 0;
  __armmode = (__armmode + 1) % 4;
  if (__armmode == 0) {
    armMode = ARM_OFF;
    setLaser(false);
    Serial.println(F("Arm mode: OFF"));
  } else if (__armmode == 1) {
    armMode = ARM_DAY_PIR;
    setLaser(false);
    Serial.println(F("Arm mode: DAY (PIR)"));
  } else if (__armmode == 2) {
    armMode = ARM_NIGHT_LDR;
    setLaser(true);
    Serial.println(F("Arm mode: NIGHT (LDR/Laser)"));
  } else {
    armMode = ARM_BOTH;
    setLaser(true);
    Serial.println(F("Arm mode: BOTH"));
  }
}

void enterUnlockedMode() {
  if (AlarmActivated) {
    setAlarm(false);
    AlarmActivated = false;
  }
  mode = MODE_UNLOCKED;
  Serial.println(F("\n--- DOOR UNLOCKED 🔓 ---"));
  Serial.println(F("[B] Cycle Arm Mode"));
  Serial.println(F("[*] Lock Door"));
}

void setup() {
  Serial.begin(115200);
  initRFID();
  initAuth();
  initSensor();
  Serial.println(F("DoorLock Ready (Normal Mode)"));
}

void loop() {
  static String inputBuffer = "";
  MFRC522::MIFARE_Key key = getDefaultKey();
  char k = readKeypad();

  if (mode == MODE_NORMAL && armMode != ARM_OFF) {
    bool triggered = false;
    if (armMode == ARM_DAY_PIR && isMotionDetected()) triggered = true;
    else if (armMode == ARM_NIGHT_LDR && isDark()) triggered = true;
    else if (armMode == ARM_BOTH && (isMotionDetected() || isDark())) triggered = true;

    if (triggered && !AlarmActivated) {
      setAlarm(true);
      AlarmActivated = true;
      Serial.println(F("ALARM TRIGGERED! 🚨"));
    }
  }

  if (mode == MODE_NORMAL) {
    // 1. Check RFID
    if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      byte readBuf[18] = {0};
      if (rfidReadBlock(4, readBuf, key) && strcmp((char*)readBuf, RFID_TOKEN) == 0) {
        Serial.println(F("RFID Unlocked ✅"));
        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        enterUnlockedMode();
      } else {
        Serial.println(F("RFID Access Denied ❌"));
        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        mfrc522.PCD_Init();
      }
      delay(400);
    }

    // 2. Check Keypad
    if (k) {
      static int __counter = 0;
      if (k == '*') {
        inputBuffer = "";
        Serial.println(F("Input cleared."));
      } else if (k == '#') {
        if (verifyPassword(inputBuffer)) {
          Serial.println(F("Keypad Unlocked ✅"));
          __counter = 0;
          enterUnlockedMode();
        } else if (verifyAdminPassword(inputBuffer)) {
          if (AlarmActivated) {
            setAlarm(false);
            AlarmActivated = false;
          }
          mode = MODE_ADMIN_MENU;
          Serial.println(F("\n--- ADMIN MODE ---"));
          Serial.println(F("[1] Change User Password"));
          Serial.println(F("[2] Authorize New RFID Tag"));
          Serial.println(F("[3] De-authorize RFID Tag"));
          Serial.println(F("[*] Exit"));
          __counter = 0;
        } else {
          Serial.println(F("Wrong password ❌"));
          __counter++;
          if (__counter >= 3) {
            setAlarm(true);
            AlarmActivated = true;
            Serial.println(F("ALARM: 3 wrong attempts! 🚨"));
          }
        }
        inputBuffer = "";
      } else {
        inputBuffer += k;
        Serial.print(F("Current input: "));
        Serial.println(inputBuffer);
      }
    }
  } else if (mode == MODE_UNLOCKED) {
    if (k == 'B') {
      cycleArmMode();
    } else if (k == '*') {
      mode = MODE_NORMAL;
      Serial.println(F("Door Locked 🔒 (Normal Mode)"));
    }
  } else if (mode == MODE_ADMIN_MENU) {
    if (k == '1') {
      inputBuffer = "";
      mode = MODE_ADMIN_CHANGE_PASS;
      Serial.println(F("Enter new user password + #:"));
    } else if (k == '2') {
      mode = MODE_ADMIN_WRITE_RFID;
      Serial.println(F("Tap RFID card to authorize (or * to cancel)..."));
    } else if (k == '3') {
      mode = MODE_ADMIN_CLEAR_RFID;
      Serial.println(F("Tap RFID card to DE-AUTHORIZE (or * to cancel)..."));
    } else if (k == '*') {
      mode = MODE_NORMAL;
      Serial.println(F("Exited Admin Mode."));
    }
  } else if (mode == MODE_ADMIN_CHANGE_PASS) {
    if (k) {
      if (k == '*') {
        inputBuffer = "";
        mode = MODE_NORMAL;
        Serial.println(F("Cancelled. Back to Normal Mode."));
      } else if (k == '#') {
        if (inputBuffer.length() > 0) {
          changePassword(inputBuffer);
          Serial.println(F("User password updated ✅"));
        }
        inputBuffer = "";
        mode = MODE_NORMAL;
      } else {
        inputBuffer += k;
        Serial.print(F("New pass: "));
        Serial.println(inputBuffer);
      }
    }
  } else if (mode == MODE_ADMIN_WRITE_RFID) {
    if (k == '*') {
      mode = MODE_NORMAL;
      Serial.println(F("Cancelled. Back to Normal Mode."));
    } else if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      byte writeData[16] = {0};
      strncpy((char*)writeData, RFID_TOKEN, 16);
      if (rfidWriteBlock(4, writeData, key)) {
        Serial.println(F("RFID Card Authorized ✅"));
      } else {
        Serial.println(F("RFID Write Failed ❌"));
      }
      mfrc522.PICC_HaltA();
      mfrc522.PCD_StopCrypto1();
      mfrc522.PCD_Init();
      delay(400);
      mode = MODE_NORMAL;
    }
  } else if (mode == MODE_ADMIN_CLEAR_RFID) {
    if (k == '*') {
      mode = MODE_NORMAL;
      Serial.println(F("Cancelled. Back to Normal Mode."));
    } else if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      byte zeroData[16] = {0};
      if (rfidWriteBlock(4, zeroData, key)) {
        Serial.println(F("RFID Card De-authorized ✅"));
      } else {
        Serial.println(F("RFID Clear Failed ❌"));
      }
      mfrc522.PICC_HaltA();
      mfrc522.PCD_StopCrypto1();
      mfrc522.PCD_Init();
      delay(400);
      mode = MODE_NORMAL;
    }
  }
}
