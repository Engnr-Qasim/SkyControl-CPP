#include "Tower.h"
#include "Arrival.h"
#include "Departure.h"
#include <iostream>
#include <sstream>
#include <cctype>
using namespace std;

int number(const string& prompt, int low, int high) {
    string input;
    while (cout << prompt && getline(cin,input)) {
        istringstream in(input);
        int value;
        char extra;
        if (in >> value && !(in >> extra) && value>=low && value<=high) return value;
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
    return -1;
}
string flightID() {
    cout << "Flight ID (e.g. PK301): ";
    string id;
    getline(cin,id);
    for (char& c : id) c=char(toupper(static_cast<unsigned char>(c)));
    return id;
}
void saveReports(const Tower& tower) {
    cout << (tower.save() ? "Saved SkyReport.txt and FlightLog.txt in the working folder.\n"
                         : "Save failed. Check folder write access.\n");
}
int main() {
    Tower tower;
    cout << "SKYCONTROL | Classroom simulator | Fictional scheduling rules\n";
    while (cin) {
        tower.display(cout);
        cout << " 1  Load four-plane demo     2  Add landing request\n"
             << " 3  Add takeoff request      4  Declare emergency\n"
             << " 5  Advance one turn         6  Close / reopen runway\n"
             << " 7  Save reports             0  Save and exit\n";
        int choice=number("Select: ",0,7);
        if (choice<=0) break;
        if (choice==1) {
            if (!tower.demo()) cout << "Finish active flights before loading the demo.\n";
        } else if (choice==2 || choice==3) {
            if (tower.active()==Tower::capacity) {
                cout << "Capacity reached. Advance until a flight finishes.\n";
                continue;
            }
            string id=flightID();
            unique_ptr<Flight> request;
            if (choice==2) {
                int fuel=number("Fuel percentage (1-100): ",1,100);
                if (fuel<0) break;
                request=make_unique<Arrival>(id,fuel);
            } else request=make_unique<Departure>(id);
            if (!tower.add(move(request)))
                cout << "Use a unique active ID with 1-10 letters, digits or hyphens.\n";
        } else if (choice==4) {
            if (!tower.emergency(flightID()))
                cout << "Choose a waiting flight without an existing emergency.\n";
        } else if (choice==5) tower.advance();
        else if (choice==6) {
            int runway=number("Runway (1 or 2): ",1,2);
            if (runway<0) break;
            if (!tower.toggle(runway)) cout << "Busy runway cannot be closed.\n";
        } else saveReports(tower);
    }
    saveReports(tower);
}
