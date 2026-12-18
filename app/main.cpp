#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "consolenotifier.h"
#include "fall/alarmsequence.h"
#include "fall/factory.h"
#include "fall/filesource.h"
#include "fall/line.h"
#include "fall/source.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Aufruf: " << argv[0] << " <Datei> <ImpactDetector|PhaseDetector>\n";
        return 1;
    }

    try {
        std::unique_ptr<fall::Source> source = std::make_unique<fall::FileSource>(argv[1]);

        fall::AlarmSequence sequence(fall::createDetector(argv[2]));
        sequence.addNotifier(std::make_unique<ConsoleNotifier>());

        fall::Line line;
        while (source->nextLine(line)) {
            if (line.type == fall::LineType::Measurement) {
                sequence.measurement(line.measurement);
            } else {
                sequence.doubleTap(line.measurement.time_ms);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Fehler: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
