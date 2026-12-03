#include <Arduino.h>

const int LED_PIN = 8;          // blaue LED am SuperMini, active low

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
}

void loop() {
    digitalWrite(LED_PIN, LOW);     // LOW = LED an
    Serial.println("LED an");
    delay(1000);

    digitalWrite(LED_PIN, HIGH);    // HIGH = LED aus
    Serial.println("LED aus");
    delay(1000);
}