#include <Arduino.h>
#include <Wire.h>
#include <ADXL345_WE.h>

const int SDA_PIN = 6;
const int SCL_PIN = 7;
const unsigned long ABSTAND_MS = 10;    // 10 ms = 100 Messungen pro Sekunde

ADXL345_WE adxl(0x53);                  // I2C, Adresse 0x53 (SDO an GND)
unsigned long letzteMessung = 0;

void setup() {
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(400000);              // I2C mit 400 kHz
    adxl.init();
    adxl.setRange(ADXL345_RANGE_16G);
    adxl.setDataRate(ADXL345_DATA_RATE_100);

    // Doppeltippen: alle Achsen, Schwelle 3 g, Dauer 30 ms, Totzeit 100 ms, Fenster 250 ms
    adxl.setGeneralTapParameters(ADXL345_XYZ, 3.0, 30, 100.0);
    adxl.setAdditionalDoubleTapParameters(false, 250);
    adxl.setInterrupt(ADXL345_DOUBLE_TAP, INT_PIN_1);   // schaltet das Ereignis im Register ein, wir lesen es per I2C
    adxl.readAndClearInterrupts();      // alte Meldungen loeschen

    letzteMessung = millis();
}

void loop() {
    unsigned long jetzt = millis();
    if (jetzt - letzteMessung < ABSTAND_MS) {
        return;                         // noch nicht Zeit fuer die naechste Messung
    }
    letzteMessung += ABSTAND_MS;        // festes Raster, kein Wegdriften

    // Doppeltippen per Bus: Register lesen (loescht die Meldung), Bit 5 = Doppeltipp
    uint8_t quelle = adxl.readAndClearInterrupts();
    if (quelle & 0x20) {
        // Zeilenformat: T;<millis>
        Serial.printf("T;%lu\n", jetzt);
    }

    xyzFloat g;
    if (!adxl.getGValues(&g)) {
        return;                         // Lesefehler: lieber keine Zeile als falsche Nullen
    }

    // Zeilenformat: M;<millis>;<ax>;<ay>;<az>  (Werte in g)
    Serial.printf("M;%lu;%.3f;%.3f;%.3f\n", jetzt, g.x, g.y, g.z);
}
