# ESP32-S3 Smart DoorLock (RFID + Keypad + NVS)

Modular ESP32-S3 access control system featuring MIFARE Classic RFID (read/write/authentication), a 4×4 matrix keypad, persistent NVS password storage (`Preferences`), and an Admin Mode for live provisioning and revocation.

> **Background / Migration:** This project evolved from my earlier AVR (ATmega32) prototype ([Mahbodbe/DoorLock](https://github.com/Mahbodbe/DoorLock)), redesigned and rewritten in modular C++ for ESP32-S3 with NVS storage and non-blocking state management.

![ESP32-S3 DoorLock Hardware Setup (red LED used in place of the buzzer in the photo)](docs/setup.jpg)

### Serial Monitor Demos
| RFID & Lock | Admin Mode | Arming Modes |
| :---: | :---: | :---: |
| ![RFID](docs/demo_rfid.png) | ![Admin](docs/demo_admin.png) | ![Arm](docs/demo_arm.png) |

## Features
- **MFRC522 RFID (`rfid_mgr.h`):** Non-blocking card detection, MIFARE Classic Block 4 authentication, read, write, and revocation.
- **4×4 Keypad (`keypad_mgr.h`):** Non-blocking matrix scanning (`*` clear, `#` submit).
- **Persistent Auth (`auth_mgr.h`):** User password (default `1234`) and Admin password (default `9999`) stored in ESP32 NVS (`Preferences.h`), surviving reboots and firmware updates.
- **Unlocked User Menu:** After unlocking via Keypad or RFID:
  - `[B]` Cycle Arm Mode (`OFF → DAY (PIR) → NIGHT (LDR/Laser) → BOTH`)
  - `[*]` Lock Door & Return to Normal Mode
- **Admin Mode (`9999#`):**
  - `[1]` Change User Password
  - `[2]` Authorize New RFID Tag (writes token to Block 4)
  - `[3]` De-authorize RFID Tag (clears Block 4)
  - `[*]` Exit
- **Sensors & Alarm (`sensors_mgr.h`):** PIR motion sensor, Laser + LDR beam-break sensor (laser auto-enabled only in `NIGHT`/`BOTH` modes), and active buzzer alarm (triggered by armed sensors or 3 wrong password attempts).

## Roadmap
- [x] **Phase 1 — RFID (`rfid_mgr.h`):** MFRC522 SPI setup, card UID reading, Block 4 auth/read/write.
- [x] **Phase 2 — Keypad & NVS (`keypad_mgr.h`, `auth_mgr.h`):** 4×4 matrix keypad, persistent user/admin passwords in NVS, Admin Mode (change password, authorize/de-authorize RFID tags).
- [x] **Phase 3 — Sensors & Alarm (`sensors_mgr.h`):** PIR + Laser/LDR (`Day/Night/Both` arming modes) and wrong-password / intrusion buzzer alarm.

## Hardware & Pinout (`freenove_esp32_s3_wroom`)
Pins are chosen to avoid conflicts with Camera and OPI PSRAM for future integration:

| Module | Pin | ESP32-S3 GPIO |
| :--- | :--- | :--- |
| **RC522** | SCK / MOSI / MISO | `14` / `21` / `47` |
| **RC522** | SS (SDA) / RST | `48` / `39` |
| **Keypad** | Rows (R1–R4) | `41`, `42`, `2`, `1` |
| **Keypad** | Cols (C1–C4) | `3`, `45`, `38`, `40` |
| **PIR** | OUT | `46` |
| **LDR** | Signal | `19` |
| **Buzzer** | + | `20` |
| **Laser** | S | `4` |

## Build & Upload
Built with **PlatformIO** (`espressif32`, `framework = arduino`).
