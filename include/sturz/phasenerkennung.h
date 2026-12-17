//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_PHASENERKENNUNG_H
#define CPPESP32C3_PHASENERKENNUNG_H
#include "erkennungsverfahren.h"


namespace sturz {

    class PhasenErkennung : public Erkennungsverfahren{

    public:
        PhasenErkennung(double fall_g = 0.5, double aufprall_g = 2.5, unsigned long fenster_ms = 500);


        bool verarbeiten(const Messwert &m) override;

        void zuruecksetzen() override;

        std::string name() const override;
    private:
        enum class Phase { Warten, Gefallen, Aufgeprallt };

        Phase phase = Phase::Warten;
        unsigned long zeitFallen_ms = 0;
        unsigned long zeitAufprall_ms = 0;

        double fall_g;
        double aufprall_g;

        unsigned long fenster_ms;
    };

}

#endif //CPPESP32C3_PHASENERKENNUNG_H
