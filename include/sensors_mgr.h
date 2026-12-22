#pragma once
#include <Arduino.h>

#define PIR 46
#define LDR 19
#define Buzzer 20
#define LASER 4


void initSensor() {
    pinMode(PIR, INPUT);
    pinMode(LDR, INPUT);
    pinMode(Buzzer, OUTPUT);
    digitalWrite(Buzzer, LOW);

    pinMode(LASER, OUTPUT);
    digitalWrite(LASER, LOW);
}

bool isMotionDetected() {
    return digitalRead(PIR) == HIGH;
}

bool isDark() {
    return analogRead(LDR) < 1000;
}

void setAlarm(bool on) {
    digitalWrite(Buzzer, on ? HIGH : LOW);
}

void setLaser(bool on) {
    digitalWrite(LASER, on ? HIGH : LOW);
}