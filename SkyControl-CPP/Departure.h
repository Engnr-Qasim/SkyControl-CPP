#pragma once
#include "Flight.h"
class Departure final : public Flight {
public:
    explicit Departure(std::string id);
    std::string type() const override { return "Takeoff"; }
    std::string fuelText() const override { return "-"; }
    int priority() const override;
    int duration() const override { return 1; }
};
