#include <Arduino.h>

#define BUTTON_PIN 18

int buttonState = HIGH;
int lastButtonReading = HIGH;

unsigned long lastDebounceTime = 0;

const unsigned long debounceDelay = 50;

int pressCount = 0;

void setup() {

    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("ESP32 Button Debouncing Started");
}

void loop() {

    int reading = digitalRead(BUTTON_PIN);

    // Detect a change in button reading
    if (reading != lastButtonReading) {

        lastDebounceTime = millis();
    }

    // Check whether the signal is stable
    if ((millis() - lastDebounceTime) > debounceDelay) {

        if (reading != buttonState) {

            buttonState = reading;

            // Count only when button is pressed
            if (buttonState == LOW) {

                pressCount++;

                Serial.print("Press Count: ");
                Serial.println(pressCount);
            }
        }
    }

    lastButtonReading = reading;
}