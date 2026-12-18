//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_LOG_H
#define FALL_LOG_H

#include <vector>
#include "fall/notifier.h"
#include <string>
#include "fall/state.h"


namespace fall {

    class Log final : public Notifier {
    public:
        struct Entry {
            State state = State::Monitoring;
            unsigned long time_ms = 0;
            std::string detector;
        };

        void stateChanged(State s, unsigned long time_ms, const std::string &detector) override;

        const std::vector<Entry>& entries() const;

    private:

        std::vector<Entry> entryList;

    };





}

#endif //FALL_LOG_H
