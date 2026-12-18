// ESP check for the fall library (AP1, step 8).
// AI note: this file was written by Claude (go-ahead from Cedric on 17.12.2026).
//
// Checks on the ESP32-C3:
//   1. All library headers compile with the ESP compiler.
//   2. std::make_unique and polymorphism via std::unique_ptr to the base class.
//   3. Throwing and catching exceptions (std::invalid_argument).
//   4. Which C++ version the compiler uses (__cplusplus).

#include <Arduino.h>

#include <memory>
#include <stdexcept>
#include <string>

#include "fall/alarmsequence.h"
#include "fall/impactdetector.h"
#include "fall/notifier.h"
#include "fall/filesource.h"
#include "fall/detector.h"
#include "fall/factory.h"
#include "fall/source.h"
#include "fall/measurement.h"
#include "fall/phasedetector.h"
#include "fall/log.h"
#include "fall/line.h"
#include "fall/state.h"

// Small subclass of our own: the bodies are inside the class,
// so the linker needs no .cpp (the library's are still empty in AP1).
class TestDetector : public fall::Detector {
public:
    bool process(const fall::Measurement& m) override { return m.az > 2.0; }  // magnitude() only comes in AP2
    void reset() override {}
    std::string name() const override { return "TestDetector"; }
};

void setup() {
    Serial.begin(115200);
    delay(2000);  // USB serial needs a moment, otherwise the monitor misses the start

    Serial.println();
    Serial.println("=== ESP-Check fall (AP1) ===");

    // 4. C++ version: 201703 = C++17, 202002 = C++20
    Serial.print("__cplusplus = ");
    Serial.println(static_cast<long>(__cplusplus));

    // 2. make_unique + polymorphism
    std::unique_ptr<fall::Detector> v = std::make_unique<TestDetector>();
    fall::Measurement m;
    m.az = 3.0;
    Serial.print("Verfahren: ");
    Serial.println(v->name().c_str());
    Serial.print("process -> ");
    Serial.println(v->process(m) ? "true (OK)" : "false (FEHLER)");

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
