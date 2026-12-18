#include <Arduino.h>
#include <Wire.h>
#include <ADXL345_WE.h>

const int SDA_PIN = 6;
const int SCL_PIN = 7;

ADXL345_WE adxl(0x53);              // I2C, address 0x53 (SDO to GND)

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);   // start the bus ourselves, the library doesn't
    if (!adxl.init()) {             // wakes the sensor, full resolution, checks the connection
        Serial.println("ADXL345 nicht gefunden!");
    }
    adxl.setRange(ADXL345_RANGE_16G);           // measuring range +-16 g
    adxl.setDataRate(ADXL345_DATA_RATE_100);    // sensor samples internally at 100 Hz
}

void loop() {
    xyzFloat g;                     // x, y, z as float
    if (adxl.getGValues(&g)) {      // true = values read, already in g
        Serial.printf("x=%6.3f  y=%6.3f  z=%6.3f  g\n", g.x, g.y, g.z);
    } else {
        Serial.println("Lesefehler");
    }
    delay(100);                     // 10 values per second
}