#include "DefenseSimulator.hpp"
#include <algorithm>
#include <iostream>
#include <sstream>

using namespace std;

namespace deadlock {

DefenseSimulator::DefenseSimulator(const Network& initialNetwork) 
    : baseline(initialNetwork), current(initialNetwork) {}

ScenarioMetrics DefenseSimulator::evaluate(const Network& net, const string& start, const string& target) const {
    ScenarioMetrics m;
    auto findings = RiskAssessor::rankVulnerabilities(net);
    for (const auto& f : findings) m.totalNetworkRisk += f.normalizedRisk;

    auto path = AttackAnalyzer::findLowestCost(net, start, target);
    m.targetReachable = path.reachable;
    if (path.reachable) {
        m.pathHops = path.connectionIndices.size();
        m.pathRiskCost = path.totalCost;
    }
    return m;
}

bool DefenseSimulator::applyPatch(const string& assetId, const string& vulnId) {
    Asset* asset = current.findAsset(assetId);
    if (!asset) return false;
    
    Vulnerability* vuln = asset->findVulnerability(vulnId);
    if (!vuln || vuln->isPatched()) return false;

    vuln->patch();
    history.push({ActionType::PatchVulnerability, assetId, vulnId, 0, "Patched " + vulnId});
    eventLog_.push_back("Patched " + vulnId + " on " + assetId);
    return true;
}

bool DefenseSimulator::disableConnection(size_t connectionIdx) {
    if (connectionIdx >= current.getAllConnections().size()) return false;
    
    Connection& conn = current.getConnection(connectionIdx);
    if (!conn.isEnabled()) return false;

    conn.disable();
    history.push({ActionType::DisableConnection, "", "", connectionIdx, "Disabled connection"});
    eventLog_.push_back("Disabled connection " + conn.getFrom() + " -> " + conn.getTo());
    return true;
}

bool DefenseSimulator::enableConnection(size_t connectionIdx) {
    if (connectionIdx >= current.getAllConnections().size()) return false;
    
    Connection& conn = current.getConnection(connectionIdx);
    if (conn.isEnabled()) return false;

    conn.enable();
    history.push({ActionType::EnableConnection, "", "", connectionIdx, "Enabled connection"});
    eventLog_.push_back("Re-enabled connection " + conn.getFrom() + " -> " + conn.getTo());
    return true;
}

bool DefenseSimulator::undo() {
    if (history.empty()) return false;

    DefenseAction action = history.top();
    history.pop();

    if (action.type == ActionType::PatchVulnerability) {
        Asset* asset = current.findAsset(action.assetId);
        Vulnerability* vuln = asset->findVulnerability(action.vulnId);
        vuln->unpatch();
        eventLog_.push_back("Undid patch on " + action.vulnId);
    } 
    else if (action.type == ActionType::DisableConnection) {
        current.getConnection(action.connectionIdx).enable();
        eventLog_.push_back("Re-enabled connection " + to_string(action.connectionIdx));
    }
    else if (action.type == ActionType::EnableConnection) {
        current.getConnection(action.connectionIdx).disable();
        eventLog_.push_back("Re-disabled connection " + to_string(action.connectionIdx));
    }
    return true;
}

ScenarioMetrics DefenseSimulator::getCurrentMetrics(const string& start, const string& target) const {
    return evaluate(current, start, target);
}

ScenarioMetrics DefenseSimulator::getBaselineMetrics(const string& start, const string& target) const {
    return evaluate(baseline, start, target);
}

string DefenseSimulator::comparePaths(const string& start, const string& target) const {
    auto basePath = AttackAnalyzer::findLowestCost(baseline, start, target);
    auto currPath = AttackAnalyzer::findLowestCost(current, start, target);

    stringstream ss;
    if (basePath.reachable && !currPath.reachable) {
        ss << "Target is now UNREACHABLE. Defenses successfully cut all attack paths.";
    } else if (basePath.reachable && currPath.reachable) {
        if (basePath.assetIds != currPath.assetIds) {
            ss << "Alternative path found! Attackers routed around your defense.\n";
            ss << "New Path: ";
            for (size_t i = 0; i < currPath.assetIds.size(); ++i) {
                ss << currPath.assetIds[i] << (i < currPath.assetIds.size() - 1 ? " -> " : "");
            }
            ss << "\nNew Risk Cost: " << currPath.totalCost;
        } else {
            ss << "Path remains unchanged. Defenses had no effect on route.";
        }
    } else if (!basePath.reachable && !currPath.reachable) {
        ss << "Target was already unreachable at baseline.";
    }
    return ss.str();
}

vector<Recommendation> DefenseSimulator::getRecommendations(const string& start, const string& target) const {
    vector<Recommendation> recs;
    ScenarioMetrics baseMetrics = getBaselineMetrics(start, target);

    for (const auto& asset : baseline.getAssets()) {
        for (const auto& vuln : asset->getVulnerabilities()) {
            if (vuln.isPatched()) continue;

            Network sim = baseline;
            sim.findAsset(asset->getId())->findVulnerability(vuln.getId())->patch();
            ScenarioMetrics simMetrics = evaluate(sim, start, target);

            double riskReduction = baseMetrics.pathRiskCost - simMetrics.pathRiskCost;
            if (baseMetrics.targetReachable && !simMetrics.targetReachable) {
                riskReduction = baseMetrics.pathRiskCost * 2.0; 
            }
            
            if (riskReduction > 0) {
                double cost = vuln.getRemediationCost();
                double score = riskReduction / (cost + 1.0);

                string expl = "Patch " + vuln.getId() + " on " + asset->getId() + ". ";
                if (!simMetrics.targetReachable) expl += "Completely cuts attack path.";
                else expl += "Reduces path risk cost by " + to_string(static_cast<int>(riskReduction)) + ".";

                recs.push_back({
                    {ActionType::PatchVulnerability, asset->getId(), vuln.getId(), 0, "Patch " + vuln.getId()},
                    score, riskReduction, expl
                });
            }
        }
    }

    for (size_t i = 0; i < baseline.getAllConnections().size(); ++i) {
        if (!baseline.getConnection(i).isEnabled()) continue;

        Network sim = baseline;
        sim.getConnection(i).disable();
        ScenarioMetrics simMetrics = evaluate(sim, start, target);

        double riskReduction = baseMetrics.pathRiskCost - simMetrics.pathRiskCost;
        if (baseMetrics.targetReachable && !simMetrics.targetReachable) {
            riskReduction = baseMetrics.pathRiskCost * 2.0;
        }

        if (riskReduction > 0) {
            double cost = 1.0; 
            double score = riskReduction / (cost + 1.0);

            string expl = "Disable connection from " + baseline.getConnection(i).getFrom() + " to " + baseline.getConnection(i).getTo() + ". ";
            if (!simMetrics.targetReachable) expl += "Completely cuts attack path.";
            else expl += "Forces attacker to take a safer route.";

            recs.push_back({
                {ActionType::DisableConnection, "", "", i, "Disable connection " + to_string(i)},
                score, riskReduction, expl
            });
        }
    }

    sort(recs.begin(), recs.end(), [](const Recommendation& a, const Recommendation& b) {
        return a.score > b.score;
    });

    return recs;
}

} // namespace deadlock