// ESP-Check fuer die Bibliothek sturz (AP1, Schritt 8).
// KI-Hinweis: Diese Datei hat Claude geschrieben (Go von Cedric am 17.12.2026).
//
// Prueft auf dem ESP32-C3:
//   1. Alle Header der Bibliothek kompilieren mit dem ESP-Compiler.
//   2. std::make_unique und Polymorphie ueber std::unique_ptr auf die Basisklasse.
//   3. Exceptions (std::invalid_argument) werfen und fangen.
//   4. Welche C++-Version der Compiler benutzt (__cplusplus).

#include <Arduino.h>

#include <memory>
#include <stdexcept>
#include <string>

#include "sturz/alarmablauf.h"
#include "sturz/aufprallerkennung.h"
#include "sturz/benachrichtigung.h"
#include "sturz/dateiquelle.h"
#include "sturz/erkennungsverfahren.h"
#include "sturz/fabrik.h"
#include "sturz/messquelle.h"
#include "sturz/messwert.h"
#include "sturz/phasenerkennung.h"
#include "sturz/protokoll.h"
#include "sturz/zeile.h"
#include "sturz/zustand.h"

// Eigene kleine Unterklasse: Die Rümpfe stehen direkt in der Klasse,
// darum braucht der Linker keine .cpp (die der Bibliothek sind in AP1 noch leer).
class TestVerfahren : public sturz::Erkennungsverfahren {
public:
    bool verarbeiten(const sturz::Messwert& m) override { return m.az > 2.0; }  // betrag() kommt erst in AP2
    void zuruecksetzen() override {}
    std::string name() const override { return "TestVerfahren"; }
};

void setup() {
    Serial.begin(115200);
    delay(2000);  // USB-Seriell braucht kurz, sonst fehlt der Anfang im Monitor

    Serial.println();
    Serial.println("=== ESP-Check sturz (AP1) ===");

    // 4. C++-Version: 201703 = C++17, 202002 = C++20
    Serial.print("__cplusplus = ");
    Serial.println(static_cast<long>(__cplusplus));

    // 2. make_unique + Polymorphie
    std::unique_ptr<sturz::Erkennungsverfahren> v = std::make_unique<TestVerfahren>();
    sturz::Messwert m;
    m.az = 3.0;
    Serial.print("Verfahren: ");
    Serial.println(v->name().c_str());
    Serial.print("verarbeiten -> ");
    Serial.println(v->verarbeiten(m) ? "true (OK)" : "false (FEHLER)");

    // 3. Exceptions
    try {
        throw std::invalid_argument("Test-Ausnahme");
    } catch (const std::invalid_argument& e) {
        Serial.print("Exception gefangen: ");
        Serial.println(e.what());
    }

    Serial.println("=== Check fertig ===");
}

void loop() {
}
