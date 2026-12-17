//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_BENACHRICHTIGUNG_H
#define CPPESP32C3_BENACHRICHTIGUNG_H

#include "sturz/zustand.h"
#include <string>

namespace sturz {

    class Benachrichtigung {
    public:
        virtual ~Benachrichtigung() = default;

        virtual void zustandGewechselt(Zustand z, unsigned long zeit_ms, const std::string& verfahren) = 0;


    };





}

#endif //CPPESP32C3_BENACHRICHTIGUNG_H
