//
// Created by svebr on 17.12.2026.
//

#ifndef CPPESP32C3_DATEIQUELLE_H
#define CPPESP32C3_DATEIQUELLE_H

#include "sturz/zeile.h"
#include <string>
#include "sturz/messquelle.h"
#include <fstream>


namespace sturz {

    class DateiQuelle final : public Messquelle {
    public:
        explicit DateiQuelle(const std::string& pfad);

        bool naechsteZeile(Zeile& zeile) override;



    private:
        std::ifstream datei;

    };



}

#endif //CPPESP32C3_DATEIQUELLE_H
