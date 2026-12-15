#include <Arduino.h>
#include <Wire.h>
#include <ADXL345_WE.h>

const int SDA_PIN = 6;
const int SCL_PIN = 7;

ADXL345_WE adxl(0x53);              // I2C, Adresse 0x53 (SDO an GND)

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);   // Bus selbst starten, die Bibliothek tut das nicht
    if (!adxl.init()) {             // weckt den Sensor, volle Aufloesung, prueft Verbindung
        Serial.println("ADXL345 nicht gefunden!");
    }
    adxl.setRange(ADXL345_RANGE_16G);           // Messbereich +-16 g
    adxl.setDataRate(ADXL345_DATA_RATE_100);    // Sensor misst intern mit 100 Hz
}

void loop() {
    xyzFloat g;                     // x, y, z als float
    if (adxl.getGValues(&g)) {      // true = Werte gelesen, schon in g
        Serial.printf("x=%6.3f  y=%6.3f  z=%6.3f  g\n", g.x, g.y, g.z);
    } else {
        Serial.println("Lesefehler");
    }
    delay(100);                     // 10 Werte pro Sekunde
}