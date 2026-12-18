//
// Created by svebr on 17.12.2026.
//

#ifndef FALL_FILESOURCE_H
#define FALL_FILESOURCE_H

#include "fall/line.h"
#include <string>
#include "fall/source.h"
#include <fstream>


namespace fall {

    class FileSource final : public Source {
    public:
        explicit FileSource(const std::string& path);

        bool nextLine(Line& line) override;



    private:
        std::ifstream file;

    };



}

#endif //FALL_FILESOURCE_H
