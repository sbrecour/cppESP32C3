//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_MESSWERT_H
#define CPPESP32C3_MESSWERT_H

namespace sturz {

    struct Messwert {
        unsigned long zeit_ms = 0;

        // Beschleunigung in g
        double ax = 0.0;
        double ay = 0.0;
        double az = 0.0;

        // |a| = Wurzel aus ax² + ay² + az²
        double betrag() const;

    };

}

#endif //CPPESP32C3_MESSWERT_H
