#include<Arduino.h>
#define LED_PIN 2
#define BUTTON_PIN 19

unsigned long previousMillis = 0;
unsigned long lastDebounceTime = 0;

const unsigned long interval = 1000;
const unsigned long debounceDelay = 50;

int ledState = LOW;

int buttonState = HIGH;
int lastButtonReading = HIGH;

int pressCount = 0;

void setup() {

    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("ESP32 Started");
}

void loop() {

    // 1. Non-blocking LED blinking

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval) {

        previousMillis = currentMillis;

        ledState = !ledState;

        digitalWrite(LED_PIN, ledState);
    }

    // 2. Read button

    int reading = digitalRead(BUTTON_PIN);

    // 3. Detect state change

    if (reading != lastButtonReading) {

        lastDebounceTime = millis();
    }

    // 4. Debouncing

    if ((millis() - lastDebounceTime) > debounceDelay) {

        if (reading != buttonState) {

            buttonState = reading;

            // 5. Count only one press

            if (buttonState == LOW) {

                pressCount++;

                Serial.print("Button Press Count: ");
                Serial.println(pressCount);
            }
        }
    }

    lastButtonReading = reading;
}
