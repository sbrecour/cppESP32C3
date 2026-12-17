//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_AUFPRALLERKENNUNG_H
#define CPPESP32C3_AUFPRALLERKENNUNG_H
#include "erkennungsverfahren.h"


namespace sturz {
    class AufprallErkennung final : public Erkennungsverfahren {
    public:
        explicit AufprallErkennung(double schwelle_g = 2.5);

        bool verarbeiten(const Messwert &m) override;

        void zuruecksetzen() override;

        std::string name() const override;

    private:
        double schwelle_g;
    };

    
}

#endif //CPPESP32C3_AUFPRALLERKENNUNG_H
