#include "konsolenmeldung.hpp"

#include <iostream>

namespace {

const char* zustandText(sturz::Zustand z) {
    switch (z) {
        case sturz::Zustand::Ueberwachen: return "Ueberwachen";
        case sturz::Zustand::Countdown:   return "Countdown";
        case sturz::Zustand::Abgebrochen: return "Abgebrochen";
        case sturz::Zustand::Notruf:      return "Notruf";
    }
    return "unbekannt";
}

}  // namespace

void KonsolenMeldung::zustandGewechselt(sturz::Zustand z, unsigned long zeit_ms,
                                        const std::string& verfahren) {
    std::cout << "[" << zeit_ms << " ms] " << verfahren << ": "
              << zustandText(z) << '\n';
}
