//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_IMPACTDETECTOR_H
#define FALL_IMPACTDETECTOR_H
#include "fall/detector.h"


namespace fall {
    class ImpactDetector final : public Detector {
    public:
        explicit ImpactDetector(double threshold_g = 2.5);

        bool process(const Measurement &m) override;

        void reset() override;

        std::string name() const override;

    private:
        double threshold_g;
    };

    
}

#endif //FALL_IMPACTDETECTOR_H
