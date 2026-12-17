//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_PROTOKOLL_H
#define CPPESP32C3_PROTOKOLL_H

#include <vector>
#include "sturz/benachrichtigung.h"
#include <string>
#include "sturz/zustand.h"


namespace sturz {

    class Protokoll final : public Benachrichtigung {
    public:
        struct Eintrag {
            Zustand zustand = Zustand::Ueberwachen;
            unsigned long zeit_ms = 0;
            std::string verfahren;
        };

        void zustandGewechselt(Zustand z, unsigned long zeit_ms, const std::string &verfahren) override;

        const std::vector<Eintrag>& eintraege() const;

    private:

        std::vector<Eintrag> liste;

    };





}

#endif //CPPESP32C3_PROTOKOLL_H
