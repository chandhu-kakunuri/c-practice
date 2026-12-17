
#include <Arduino.h>
#include <string.h>

#define LED_PIN 18

bool ledState = false;

void led_on() {
    digitalWrite(LED_PIN, HIGH);
    ledState = true;
    Serial.println("LED is ON");
}

void led_off() {
    digitalWrite(LED_PIN, LOW);
    ledState = false;
    Serial.println("LED is OFF");
}

void led_status() {
    if (ledState) {
        Serial.println("LED Status: ON");
    } else {
        Serial.println("LED Status: OFF");
    }
}

// Command structure
struct Command {
    const char *name;
    void (*function)();
};

// Command table
Command commands[] = {
    {"led_on", led_on},
    {"led_off", led_off},
    {"status", led_status}
};

const int commandCount =
    sizeof(commands) / sizeof(commands[0]);

char input[32];
int index = 0;

void handleCommand(char *input) {
    bool found = false;

    for (int i = 0; i < commandCount; i++) {
        if (strcmp(input, commands[i].name) == 0) {
            commands[i].function();
            found = true;
            break;
        }
    }

    if (!found) {
        Serial.println("Invalid command!");
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("ESP32 UART Command Handler");
    Serial.println("Commands: led_on, led_off, status");
}

void loop() {
    while (Serial.available() > 0) {
        char ch = Serial.read();

        if (ch == '\n' || ch == '\r') {
            if (index > 0) {
                input[index] = '\0';

                handleCommand(input);

                index = 0;
            }
        }
        else if (index < sizeof(input) - 1) {
            input[index++] = ch;
        }
    }
}
