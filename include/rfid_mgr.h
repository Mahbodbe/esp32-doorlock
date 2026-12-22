#pragma once


#include <SPI.h>
#include <MFRC522.h>

#define RFID_SCK_PIN 14
#define RFID_MISO_PIN 47
#define RFID_MOSI_PIN 21
#define RFID_SS_PIN 48
#define RFID_RST_PIN 39


MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);

bool initRFID() {
    SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
    mfrc522.PCD_Init();
    byte v = mfrc522.PCD_ReadRegister(MFRC522::VersionReg);
    if(v == 0x00 || v == 0xFF) {
        Serial.println(F("RFID reader not found"));
        return false;
    }else if(v == 0x92 || v == 0x91) {
        Serial.println(F("RFID reader is MFRC522 clone"));
        return true;
    } 
    else {
        Serial.print(F("RFID reader version: 0x"));
        Serial.println(v, HEX);
        return true;
    }
}

bool readCardUID(String& uidOut) {
    if(!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
        return false;
    }

    uidOut = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        if (mfrc522.uid.uidByte[i] < 0x10) {
            uidOut += '0';
        }
        uidOut += String(mfrc522.uid.uidByte[i], HEX);
    }

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    return true;
}

bool rfidAuth(byte blockAddr, MFRC522::MIFARE_Key& key) {
    return mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockAddr, &key, &(mfrc522.uid)) == MFRC522::STATUS_OK;
}

bool rfidReadBlock(byte blockAddr, byte* buffer18, MFRC522::MIFARE_Key& key) {
    if (!rfidAuth(blockAddr, key)) return false;

    byte size = 18;
    return mfrc522.MIFARE_Read(blockAddr, buffer18, &size) == MFRC522::STATUS_OK;
}

bool rfidWriteBlock(byte blockAddr, const byte* data16, MFRC522::MIFARE_Key& key) {
    if(blockAddr % 4 == 3 || blockAddr == 0) {
        Serial.println(F("Cannot write to trailer block"));
        return false;
    }
    if (!rfidAuth(blockAddr, key)) return false;


    return mfrc522.MIFARE_Write(blockAddr, (byte*)data16, 16) == MFRC522::STATUS_OK;
    
}