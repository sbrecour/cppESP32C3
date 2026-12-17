//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_FABRIK_H
#define CPPESP32C3_FABRIK_H
#include <memory>
#include <string>

#include "sturz/erkennungsverfahren.h"

namespace sturz {
    // "AufprallErkennung" oder "PhasenErkennung".
    // Wirft std::invalid_argument bei einem unbekannten Namen.
    std::unique_ptr<Erkennungsverfahren> erzeugeVerfahren(const std::string& name);
}


#endif //CPPESP32C3_FABRIK_H
