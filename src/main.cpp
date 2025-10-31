#include <Arduino.h>
#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

// BOOT button is GPIO 0 (built-in, no wiring needed)
const int BOOT_BUTTON = 0;
const int LED_PIN = 2;

// The text to type when button is pressed
const char* TEXT_TO_TYPE = "YOUR_COMMAND_IS_HERE";

bool buttonPressed = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BOOT_BUTTON, INPUT_PULLUP);

  // Initialize USB HID Keyboard
  Keyboard.begin();
  USB.begin();

  // LED startup pattern to show we're ready
  delay(1000); // Wait for USB to enumerate

  for (int i = 0; i < 3; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(150);
    digitalWrite(LED_PIN, LOW);
    delay(150);
  }
}

void loop() {
  // Detect button press (BOOT button is active LOW)
  if (digitalRead(BOOT_BUTTON) == LOW && !buttonPressed) {
    // Debounce
    delay(50);
    if (digitalRead(BOOT_BUTTON) == LOW) {
      buttonPressed = true;

      // LED on while typing
      digitalWrite(LED_PIN, HIGH);

      // Wait longer to ensure the system is ready to receive input
      delay(1500);

      // Type the predetermined text
      Keyboard.print(TEXT_TO_TYPE);
      delay(100);
      Keyboard.write(KEY_RETURN);

      // LED off when done
      digitalWrite(LED_PIN, LOW);

      // Wait for button release
      while (digitalRead(BOOT_BUTTON) == LOW) {
        delay(10);
      }

      buttonPressed = false;
    }
  }

  delay(10);
}
