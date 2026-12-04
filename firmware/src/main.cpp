#include <Arduino.h>
#include <Wire.h>

const int SDA_PIN = 6;
const int SCL_PIN = 7;

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);   // nicht Wire.begin(): das nimmt andere Pins
}

void loop() {
    Serial.println("Suche I2C-Geraete ...");
    int anzahl = 0;

    for (uint8_t adresse = 1; adresse < 127; adresse++) {
        Wire.beginTransmission(adresse);
        if (Wire.endTransmission() == 0) {          // 0 = Geraet hat geantwortet
            Serial.printf("  gefunden: 0x%02X\n", adresse);
            anzahl++;
        }
    }

    if (anzahl == 0) {
        Serial.println("  kein Geraet gefunden");
    }
    delay(3000);                                    // alle 3 s neu suchen
}