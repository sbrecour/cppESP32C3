//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_LINE_H
#define FALL_LINE_H

#include "fall/measurement.h"
#include <string>


namespace fall {
    enum class LineType {Measurement, DoubleTap};

    struct Line {
        LineType type = LineType::Measurement;
        Measurement measurement;
    };


    // Parses "M;<millis>;<ax>;<ay>;<az>" or "T;<millis>".
    // Throws std::invalid_argument if the text is malformed.
    Line parseLine(const std::string& text);

}



#endif //FALL_LINE_H
