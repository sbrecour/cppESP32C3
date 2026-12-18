//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_FACTORY_H
#define FALL_FACTORY_H
#include <memory>
#include <string>

#include "fall/detector.h"

namespace fall {
    // "ImpactDetector" or "PhaseDetector".
    // Throws std::invalid_argument for an unknown name.
    std::unique_ptr<Detector> createDetector(const std::string& name);
}


#endif //FALL_FACTORY_H
