#pragma once
#include "Runway.h"
#include <vector>
#include <array>

class Tower {
    std::vector<std::unique_ptr<Flight>> line;
    std::array<Runway,2> strips;
    std::vector<std::string> events;
    int turn = 0, landed = 0, departed = 0, diverted = 0, totalWait = 0;
    void log(const std::string& message);
    void sortQueue();
public:
    static constexpr int capacity = 4;
    int active() const;
    bool add(std::unique_ptr<Flight> flight);
    bool demo();
    bool emergency(const std::string& id);
    bool toggle(int number);
    void advance();
    void display(std::ostream& out) const;
    bool save() const;
};
