#pragma once
#include "Flight.h"
class Arrival final : public Flight {
    int fuel;
public:
    explicit Arrival(std::string id);
    Arrival(std::string id, int percentage);
    std::string type() const override { return "Landing"; }
    std::string fuelText() const override;
    int priority() const override;
    bool waitOneTurn() override;
    int duration() const override { return 2; }
};
