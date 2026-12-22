# ESP32-S3 Smart DoorLock (RFID + Keypad + NVS)

Modular ESP32-S3 access control system featuring MIFARE Classic RFID (read/write/authentication), a 4×4 matrix keypad, persistent NVS password storage (`Preferences`), and an Admin Mode for live provisioning and revocation.

> **Background / Migration:** This project evolved from my earlier AVR (ATmega32) prototype ([Mahbodbe/DoorLock](https://github.com/Mahbodbe/DoorLock)), redesigned and rewritten in modular C++ for ESP32-S3 with NVS storage and non-blocking state management.

![ESP32-S3 DoorLock Hardware Setup](docs/setup.jpg)

## Features (Phase 1 & 2)
- **MFRC522 RFID (`rfid_mgr.h`):** Non-blocking card detection, MIFARE Classic Block 4 authentication, read, write, and revocation.
- **4×4 Keypad (`keypad_mgr.h`):** Non-blocking matrix scanning (`*` clear, `#` submit).
- **Persistent Auth (`auth_mgr.h`):** User password (default `1234`) and Admin password (default `9999`) stored in ESP32 NVS (`Preferences.h`), surviving reboots and firmware updates.
- **Admin Mode (`9999#`):**
  - `[1]` Change User Password
  - `[2]` Authorize New RFID Tag (writes token to Block 4)
  - `[3]` De-authorize RFID Tag (clears Block 4)
  - `[*]` Exit
- **Auto-Lock:** Automatically re-locks 3 seconds after unlocking.

## Roadmap
- [x] **Phase 1 — RFID (`rfid_mgr.h`):** MFRC522 SPI setup, card UID reading, Block 4 auth/read/write.
- [x] **Phase 2 — Keypad & NVS (`keypad_mgr.h`, `auth_mgr.h`):** 4×4 matrix keypad, persistent user/admin passwords in NVS, Admin Mode (change password, authorize/de-authorize RFID tags), and auto-lock.
- [ ] **Phase 3 — Sensors, LCD & Alarm:** LDR + PIR (Day/Night/Both arming modes), I2C LCD status display, and wrong-password alarm.

## Hardware & Pinout (`freenove_esp32_s3_wroom`)
Pins are chosen to avoid conflicts with Camera and OPI PSRAM for future integration:

| Module | Pin | ESP32-S3 GPIO |
| :--- | :--- | :--- |
| **RC522** | SCK / MOSI / MISO | `14` / `21` / `47` |
| **RC522** | SS (SDA) / RST | `48` / `39` |
| **Keypad** | Rows (R1–R4) | `41`, `42`, `2`, `1` |
| **Keypad** | Cols (C1–C4) | `3`, `45`, `38`, `40` |

## Build & Upload
Built with **PlatformIO** (`espressif32`, `framework = arduino`).
