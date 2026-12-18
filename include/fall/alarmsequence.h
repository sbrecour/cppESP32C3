//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_ALARMSEQUENCE_H
#define FALL_ALARMSEQUENCE_H

#include <memory>
#include <vector>

#include "fall/notifier.h"
#include "fall/detector.h"
#include "fall/measurement.h"
#include "fall/state.h"


namespace fall {

    class AlarmSequence {
    public:

        explicit AlarmSequence(std::unique_ptr<Detector> detector, unsigned long countdown_ms = 10000, unsigned long lockout_ms = 2000);

        void addNotifier(std::unique_ptr<Notifier> n);
        void measurement(const Measurement& m);
        void doubleTap(unsigned long time_ms);
        void reset();
        State state() const;
        unsigned long remaining_ms(unsigned long now_ms) const;


    private:
        void changeState(State next, unsigned long time_ms);

        State current = State::Monitoring;
        unsigned long fallTime_ms = 0;
        unsigned long countdown_ms;
        unsigned long lockout_ms;
        std::unique_ptr<Detector> detector;
        std::vector<std::unique_ptr<Notifier>> notifiers;






    };

}

#endif //FALL_ALARMSEQUENCE_H
