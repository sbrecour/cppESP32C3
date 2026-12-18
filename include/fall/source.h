//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_SOURCE_H
#define FALL_SOURCE_H

#include "fall/line.h"

namespace fall {

    class Source {
        public:
        virtual ~Source() = default;

        // Returns false when there is no more data.
        virtual bool nextLine(Line& line) = 0;

    };


}

#endif //FALL_SOURCE_H
