#pragma once
#include <Preferences.h>

Preferences prefs;

void initAuth() {
    prefs.begin("doorlock", false);
}

bool verifyPassword(const String& input) {
    String storedPassword = prefs.getString("pass", "1234");
    return input == storedPassword;
}

void changePassword(const String& newPass) {
    prefs.putString("pass", newPass);
}

bool verifyAdminPassword(const String& input) {
    String adminPass = prefs.getString("adminPass", "9999");
    return input == adminPass;
}
