#include "Tower.h"
#include "Arrival.h"
#include "Departure.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <cctype>
using namespace std;

void Tower::log(const string& message) {
    events.push_back("Turn "+to_string(turn)+" | "+message);
    cout << "  > " << message << '\n';
}
int Tower::active() const {
    int count = int(line.size());
    for (const auto& r : strips) if (!r.id().empty()) ++count;
    return count;
}
void Tower::sortQueue() {
    stable_sort(line.begin(), line.end(), [](const auto& a, const auto& b) {
        return *a < *b;
    });
}
bool Tower::add(unique_ptr<Flight> flight) {
    if (!flight || active() >= capacity) return false;
    string id = flight->id();
    if (id.empty() || id.size()>10) return false;
    for (unsigned char c : id) if (!isalnum(c) && c!='-') return false;
    for (const auto& f : line) if (f->id()==id) return false;
    for (const auto& r : strips) if (r.id()==id) return false;
    log(id+" requested "+flight->type()+" | fuel "+flight->fuelText());
    line.push_back(move(flight));
    sortQueue();
    return true;
}

bool Tower::demo() {
    if (active()) return false;
    add(make_unique<Arrival>("PK301"));
    add(make_unique<Departure>("EK205"));
    add(make_unique<Arrival>("QR402",15));
    add(make_unique<Departure>("PA105"));
    return true;
}

bool Tower::emergency(const string& id) {
    for (auto& f : line) {
        if (f->id()==id && !f->emergency()) {
            f->declareEmergency();
            log(id+" declared an emergency");
            sortQueue();
            return true;
        }
    }
    return false;
}
bool Tower::toggle(int number) {
    if (number<1 || number>2 || !strips[number-1].toggle()) return false;
    log("Runway "+to_string(number)+" is "+strips[number-1].status());
    return true;
}

void Tower::advance() {
    ++turn;
    // Finish old work before assigning the next planes.
    for (auto& runway : strips) {
        auto done = runway.advance();
        if (done) {
            bool landing = done->type()=="Landing";
            if (landing) ++landed;
            else ++departed;
            totalWait += done->wait();
            log(done->id()+(landing ? " landed" : " departed"));
        }
    }
    for (int i=0; i<2 && !line.empty(); ++i) {
        if (strips[i].assign(line.front())) {
            line.erase(line.begin());
            log(strips[i].id()+" assigned runway "+to_string(i+1));
        }
    }
    // Only aircraft still waiting use a turn of holding fuel.
    for (auto it=line.begin(); it!=line.end();) {
        if (!(*it)->waitOneTurn()) {
            log((*it)->id()+" diverted due to low reserve");
            ++diverted;
            it=line.erase(it);
        } else ++it;
    }
    sortQueue();
}

void Tower::display(ostream& out) const {
    const int completed = landed+departed;
    out << "\n=============================================================\n"
        << " SKYCONTROL    /    TURN " << turn << "    /    ACTIVE " << active() << "/4\n"
        << "=============================================================\n";
    for (int i=0; i<2; ++i) out << " Runway " << i+1 << "   " << strips[i].status() << '\n';
    out << "\n WAITING IN PRIORITY ORDER\n"
        << " Flight      Operation    Fuel       Wait     Status\n";
    if (line.empty()) out << " (queue empty)\n";
    for (const auto& f : line) out << ' ' << *f << '\n';
    out << "\n Landed " << landed << "   Departed " << departed << "   Diverted " << diverted
        << "   Avg wait ";
    if (completed) out << fixed << setprecision(2) << double(totalWait)/completed;
    else out << "-";
    out << "\n-------------------------------------------------------------\n";
}

bool Tower::save() const {
    ofstream report("SkyReport.txt");
    ofstream history("FlightLog.txt");
    if (!report || !history) return false;
    report << "SKYCONTROL | Fictional classroom simulation\n";
    display(report);
    report << "Average wait in turns for completed flights only.\n";
    for (const auto& event : events) history << event << '\n';
    report.close();
    history.close();
    return bool(report) && bool(history);
}
