
#include <Arduino.h>

int counter = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("UART Communication Started");
}

void loop() {
    counter++;

    Serial.print("Counter: ");
    Serial.println(counter);

    delay(1000);
}
