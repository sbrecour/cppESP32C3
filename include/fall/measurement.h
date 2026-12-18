//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_MEASUREMENT_H
#define FALL_MEASUREMENT_H

namespace fall {

    struct Measurement {
        unsigned long time_ms = 0;

        // Acceleration in g
        double ax = 0.0;
        double ay = 0.0;
        double az = 0.0;

        // |a| = square root of ax² + ay² + az²
        double magnitude() const;

    };

}

#endif //FALL_MEASUREMENT_H
