//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_ZEILE_H
#define CPPESP32C3_ZEILE_H

#include "messwert.h"
#include <string>


namespace sturz {
    enum class Zeilenart {Messung, Tipp};

    struct Zeile {
        Zeilenart art = Zeilenart::Messung;
        Messwert messwert;
    };


    // Zerlegt "M;<millis>;<ax>;<ay>;<az>" oder "T;<millis>".
    // Wirft std::invalid_argument, wenn der Text kaputt ist.
    Zeile zeileZerlegen(const std::string& text);

}



#endif //CPPESP32C3_ZEILE_H
