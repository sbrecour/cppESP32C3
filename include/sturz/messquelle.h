//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_MESSQUELLE_H
#define CPPESP32C3_MESSQUELLE_H

#include "sturz/zeile.h"

namespace sturz {

    class Messquelle {
        public:
        virtual ~Messquelle() = default;

        // Gibt false zurück, wenn es keine Daten mehr gibt.
        virtual bool naechsteZeile(Zeile& zeile) = 0;

    };


}

#endif //CPPESP32C3_MESSQUELLE_H
