//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_ALARMABLAUF_H
#define CPPESP32C3_ALARMABLAUF_H

#include <memory>
#include <vector>

#include "sturz/benachrichtigung.h"
#include "sturz/erkennungsverfahren.h"
#include "sturz/messwert.h"
#include "sturz/zustand.h"


namespace sturz {

    class Alarmablauf {
    public:

        explicit Alarmablauf(std::unique_ptr<Erkennungsverfahren> verfahren, unsigned long countdown_ms = 10000, unsigned long sperrzeit_ms = 2000);

        void benachrichtigungHinzufuegen(std::unique_ptr<Benachrichtigung> b);
        void messwert(const Messwert& m);
        void doppeltipp(unsigned long zeit_ms);
        void zuruecksetzen();
        Zustand zustand() const;
        unsigned long restzeit_ms(unsigned long jetzt_ms) const;


    private:
        void wechseln(Zustand neu, unsigned long zeit_ms);

        Zustand aktuell = Zustand::Ueberwachen;
        unsigned long sturzzeit_ms = 0;
        unsigned long countdown_ms;
        unsigned long sperrzeit_ms;
        std::unique_ptr<Erkennungsverfahren> verfahren;
        std::vector<std::unique_ptr<Benachrichtigung>> benachrichtigungen;






    };

}

#endif //CPPESP32C3_ALARMABLAUF_H
