#pragma once
#include <stack>
#include <string>
#include <vector>
#include <memory>
#include "Network.hpp"
#include "AttackAnalyzer.hpp"
#include "RiskAssessor.hpp"

namespace deadlock {

enum class ActionType {
    PatchVulnerability,
    DisableConnection,
    EnableConnection
};

struct DefenseAction {
    ActionType type;
    std::string assetId;
    std::string vulnId;
    size_t connectionIdx;
    std::string description;
};

struct ScenarioMetrics {
    bool targetReachable = false;
    size_t pathHops = 0;
    double pathRiskCost = 0.0;
    double totalNetworkRisk = 0.0;
};

struct Recommendation {
    DefenseAction action;
    double score;
    double riskReduction;
    std::string explanation;
};

class DefenseSimulator {
private:
    Network baseline;
    Network current;
    std::stack<DefenseAction> history;
    std::vector<std::string> eventLog_;

    ScenarioMetrics evaluate(const Network& net, const std::string& start, const std::string& target) const;

public:
    DefenseSimulator(const Network& initialNetwork);

    bool applyPatch(const std::string& assetId, const std::string& vulnId);
    bool disableConnection(size_t connectionIdx);
    bool enableConnection(size_t connectionIdx);
    bool undo();

    ScenarioMetrics getCurrentMetrics(const std::string& start, const std::string& target) const;
    ScenarioMetrics getBaselineMetrics(const std::string& start, const std::string& target) const;
    std::string comparePaths(const std::string& start, const std::string& target) const;
    std::vector<Recommendation> getRecommendations(const std::string& start, const std::string& target) const;

    const Network& getCurrentNetwork() const { return current; }
    const Network& getBaselineNetwork() const { return baseline; }
    
    const std::vector<std::string>& getEventLog() const { return eventLog_; }
    void logEvent(const std::string& event) { eventLog_.push_back(event); }
    void clearLog() { eventLog_.clear(); while(!history.empty()) history.pop(); }
};

} // namespace deadlock