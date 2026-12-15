#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "konsolenmeldung.hpp"
#include "sturz/alarmablauf.hpp"
#include "sturz/aufprallerkennung.hpp"
#include "sturz/dateiquelle.hpp"
#include "sturz/erkennungsverfahren.hpp"
#include "sturz/messquelle.hpp"
#include "sturz/phasenerkennung.hpp"
#include "sturz/zeile.hpp"

namespace {

std::unique_ptr<sturz::Erkennungsverfahren> erzeugeVerfahren(const std::string& name) {
    if (name == "AufprallErkennung") {
        return std::make_unique<sturz::AufprallErkennung>();
    }
    if (name == "PhasenErkennung") {
        return std::make_unique<sturz::PhasenErkennung>();
    }
    throw std::invalid_argument("Unbekanntes Verfahren: " + name);
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Aufruf: " << argv[0]
                  << " <Datei> <AufprallErkennung|PhasenErkennung>\n";
        return 1;
    }

    try {
        std::unique_ptr<sturz::Messquelle> quelle =
            std::make_unique<sturz::DateiQuelle>(argv[1]);

        sturz::Alarmablauf ablauf(erzeugeVerfahren(argv[2]));
        ablauf.benachrichtigungHinzufuegen(std::make_unique<KonsolenMeldung>());

        sturz::Zeile zeile;
        while (quelle->naechsteZeile(zeile)) {
            if (zeile.art == sturz::Zeilenart::Messung) {
                ablauf.messwert(zeile.messwert);
            } else {
                ablauf.doppeltipp(zeile.messwert.zeit_ms);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Fehler: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
