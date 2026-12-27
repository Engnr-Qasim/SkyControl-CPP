#include "Flight.h"
#include <iomanip>
#include <ostream>

Flight::Flight(std::string id) : code(id) {}

bool Flight::waitOneTurn() {
    ++waiting;
    return true;
}

// Smaller priority numbers go first. Stable sorting preserves arrival order on ties.
bool Flight::operator<(const Flight& other) const {
    if (emergency() != other.emergency()) return emergency();
    if (priority() != other.priority()) return priority() < other.priority();
    return wait() > other.wait();
}

std::ostream& operator<<(std::ostream& out, const Flight& f) {
    using namespace std;
    return out << left << setw(12) << f.id() << setw(13) << f.type()
               << setw(11) << f.fuelText() << setw(9) << f.wait()
               << (f.emergency() ? "EMERGENCY" : f.priority()==0 ? "LOW FUEL" : "Normal");
}
