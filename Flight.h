#pragma once
#include <string>
#include <iosfwd>

class Flight {
    std::string code;
    int waiting = 0;
    bool urgent = false;
public:
    explicit Flight(std::string id);
    virtual ~Flight() = default;
    std::string id() const { return code; }
    int wait() const { return waiting; }
    bool emergency() const { return urgent; }
    void declareEmergency() { urgent = true; }
    virtual std::string type() const = 0;
    virtual std::string fuelText() const = 0;
    virtual int priority() const = 0;
    virtual bool waitOneTurn();
    virtual int duration() const = 0;
    bool operator<(const Flight& other) const;
};
std::ostream& operator<<(std::ostream& out, const Flight& f);
