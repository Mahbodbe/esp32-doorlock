#pragma once
#include <Keypad.h>


byte rowPins[] = {1, 2, 42, 41}; // Connect to the row pinouts of the keypad
byte colPins[] = {40, 38, 45, 3}; // Connect to the column pinouts of the keypad
char keymap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

Keypad keypad = Keypad(makeKeymap(keymap), rowPins, colPins, 4, 4);

char readKeypad() {
  char key = keypad.getKey();
  if (key) {
    return key;
  }
  return '\0'; // Return null character if no key is pressed
}

