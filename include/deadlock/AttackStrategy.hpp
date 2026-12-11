#pragma once
#include "Network.hpp"
#include "AttackAnalyzer.hpp"
#include <string>

using namespace std;

namespace deadlock {

class AttackStrategy {
public:
    virtual ~AttackStrategy() = default;
    
    virtual PathResult execute(const Network& net, const string& startId, const string& targetId) const = 0;
    virtual string getName() const = 0;
};


class ShortestPathStrategy : public AttackStrategy {
public:
    PathResult execute(const Network& net, const string& startId, const string& targetId) const override;
    string getName() const override { return "Shortest Path (Fewest Hops)"; }
};


class LowestRiskStrategy : public AttackStrategy {
public:
    PathResult execute(const Network& net, const string& startId, const string& targetId) const override;
    string getName() const override { return "Lowest Risk (Lowest Cumulative Cost)"; }
};


class HighValueTargetStrategy : public AttackStrategy {
public:
    PathResult execute(const Network& net, const string& startId, const string& targetId) const override;
    string getName() const override { return "High Value Target (Maximize Impact)"; }
};

} 