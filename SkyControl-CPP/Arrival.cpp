#include "Arrival.h"
#include <stdexcept>

Arrival::Arrival(std::string id) : Arrival(id, 60) {}

Arrival::Arrival(std::string id, int percentage) : Flight(id), fuel(percentage) {
    if (fuel < 1 || fuel > 100) throw std::invalid_argument("Invalid fuel");
}
std::string Arrival::fuelText() const { return std::to_string(fuel) + "%"; }
int Arrival::priority() const { return fuel <= 20 ? 0 : 1; }

bool Arrival::waitOneTurn() {
    Flight::waitOneTurn();
    // Fictional model. Divert if another 5-point wait would exhaust the reserve.
    if (fuel <= 5) return false;
    fuel -= 5;
    return true;
}
