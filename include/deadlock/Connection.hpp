#pragma once
#include <iostream>
#include <string>

using namespace std;

namespace deadlock {

class Connection {
public:
    Connection(string from, string to, double cost,
               bool enabled = true, string restriction = "");

    const string& getFrom() const noexcept { return from_; }
    const string& getTo() const noexcept { return to_; }
    double getCost() const noexcept { return cost_; }
    bool isEnabled() const noexcept { return enabled_; }
    const string& getRestriction() const noexcept { return restriction_; }

    void disable() noexcept { enabled_ = false; }
    void enable()  noexcept { enabled_ = true;  }
    void setRestriction(string r) { restriction_ = move(r); }

private:
    string from_;
    string to_;
    double cost_;
    bool   enabled_;
    string restriction_;
};

} 