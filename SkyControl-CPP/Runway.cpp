#include "Runway.h"
bool Runway::toggle() {
    if (current) return false;
    closed = !closed;
    return true;
}
std::string Runway::id() const { return current ? current->id() : ""; }
std::string Runway::status() const {
    if (closed) return "CLOSED";
    if (!current) return "OPEN";
    return id()+" / "+current->type()+" / "+std::to_string(remaining)+" turn(s) left";
}
bool Runway::assign(std::unique_ptr<Flight>& flight) {
    if (!available() || !flight) return false;
    remaining = flight->duration();
    current = std::move(flight);
    return true;
}
std::unique_ptr<Flight> Runway::advance() {
    if (current && --remaining == 0) return std::move(current);
    return nullptr;
}
