//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_PHASEDETECTOR_H
#define FALL_PHASEDETECTOR_H
#include "fall/detector.h"


namespace fall {

    class PhaseDetector : public Detector{

    public:
        PhaseDetector(double fall_g = 0.5, double impact_g = 2.5, unsigned long window_ms = 500);


        bool process(const Measurement &m) override;

        void reset() override;

        std::string name() const override;
    private:
        enum class Phase { Waiting, Fallen, Impacted };

        Phase phase = Phase::Waiting;
        unsigned long fallStart_ms = 0;
        unsigned long impactTime_ms = 0;

        double fall_g;
        double impact_g;

        unsigned long window_ms;
    };

}

#endif //FALL_PHASEDETECTOR_H
