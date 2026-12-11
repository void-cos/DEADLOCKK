#include "AttackStrategy.hpp"
#include <queue>
#include <unordered_map>
#include <stdexcept>

using namespace std;

namespace deadlock {

PathResult ShortestPathStrategy::execute(const Network& net, const string& startId, const string& targetId) const {
    return AttackAnalyzer::findFewestConnections(net, startId, targetId);
}

PathResult LowestRiskStrategy::execute(const Network& net, const string& startId, const string& targetId) const {
    return AttackAnalyzer::findLowestCost(net, startId, targetId);
}

PathResult HighValueTargetStrategy::execute(const Network& net, const string& startId, const string& targetId) const {
    if (!net.findAsset(startId)) throw invalid_argument("Start asset not found: " + startId);

    string actualTarget = targetId;

    
    if (actualTarget.empty()) {
        queue<string> q;
        unordered_map<string, bool> visited;
        q.push(startId);
        visited[startId] = true;

        double highestScore = -1.0;

        while (!q.empty()) {
            
            string u = q.front();
            q.pop();

            const Asset* asset = net.findAsset(u);
            
            
            double score = asset->getImportance() * (1.0 + asset->cumulativeRisk());
            
            
            if (asset->getType() == AssetType::CriticalTarget) {
                score *= 2.0;
            }

            if (score > highestScore && u != startId) {
                highestScore = score;
                actualTarget = u;
            }

            for (size_t idx : net.getOutgoingIndices(u)) {
                const Connection& conn = net.getConnection(idx);
                if (!conn.isEnabled()) continue;
                string v = conn.getTo();
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
    }

    if (actualTarget.empty() || actualTarget == startId) {
        return PathResult{}; 
    }

    
    return AttackAnalyzer::findLowestCost(net, startId, actualTarget);
}
} 