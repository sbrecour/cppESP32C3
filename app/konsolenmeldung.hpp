#pragma once

#include <string>

#include "sturz/benachrichtigung.hpp"
#include "sturz/zustand.hpp"

class KonsolenMeldung final : public sturz::Benachrichtigung {
public:
    void zustandGewechselt(sturz::Zustand z, unsigned long zeit_ms,
                           const std::string& verfahren) override;
};
