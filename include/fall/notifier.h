//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_NOTIFIER_H
#define FALL_NOTIFIER_H

#include "fall/state.h"
#include <string>

namespace fall {

    class Notifier {
    public:
        virtual ~Notifier() = default;

        virtual void stateChanged(State s, unsigned long time_ms, const std::string& detector) = 0;


    };





}

#endif //FALL_NOTIFIER_H
