//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_DETECTOR_H
#define FALL_DETECTOR_H

#include <string>

#include "fall/measurement.h"

namespace fall {
    class Detector {
        public:
        virtual ~Detector() = default;
        virtual bool process(const Measurement& m) = 0;

        virtual void reset() = 0;
        virtual std::string name() const = 0;
    };
}

#endif //FALL_DETECTOR_H
