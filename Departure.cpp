#include "Departure.h"
Departure::Departure(std::string id) : Flight(id) {}

// After three turns a departure competes equally with normal arrivals.
int Departure::priority() const { return wait() >= 3 ? 1 : 2; }
