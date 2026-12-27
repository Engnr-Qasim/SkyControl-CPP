#pragma once
#include "Flight.h"
#include <memory>

class Runway {
    bool closed = false;
    int remaining = 0;
    std::unique_ptr<Flight> current;
public:
    bool available() const { return !closed && !current; }
    bool toggle();
    std::string status() const;
    std::string id() const;
    bool assign(std::unique_ptr<Flight>& flight);
    std::unique_ptr<Flight> advance();
};
