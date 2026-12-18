#include "consolenotifier.h"

#include <iostream>

namespace {

const char* stateText(fall::State s) {
    switch (s) {
        case fall::State::Monitoring:    return "Monitoring";
        case fall::State::Countdown:     return "Countdown";
        case fall::State::Cancelled:     return "Cancelled";
        case fall::State::EmergencyCall: return "EmergencyCall";
    }
    return "unknown";
}

}  // namespace

void ConsoleNotifier::stateChanged(fall::State s, unsigned long time_ms, const std::string& detector) {
    std::cout << "[" << time_ms << " ms] " << detector << ": " << stateText(s) << '\n';
}
