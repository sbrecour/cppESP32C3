//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_ERKENNUNGSVERFAHREN_H
#define CPPESP32C3_ERKENNUNGSVERFAHREN_H

#include <string>

#include "sturz/messwert.h"

namespace sturz {
    class Erkennungsverfahren {
        public:
        virtual ~Erkennungsverfahren() = default;
        virtual bool verarbeiten(const Messwert& m) = 0;

        virtual void zuruecksetzen() = 0;
        virtual std::string name() const = 0;
    };
}

#endif //CPPESP32C3_ERKENNUNGSVERFAHREN_H
