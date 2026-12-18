#ifndef APP_CONSOLENOTIFIER_H
#define APP_CONSOLENOTIFIER_H

#include <string>

#include "fall/notifier.h"
#include "fall/state.h"

class ConsoleNotifier final : public fall::Notifier {
public:
    void stateChanged(fall::State s, unsigned long time_ms, const std::string& detector) override;
};

#endif // APP_CONSOLENOTIFIER_H
