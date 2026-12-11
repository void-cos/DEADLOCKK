#include "AttackAnalyzer.hpp"
#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <utility>    
#include <functional> 
using namespace std;

namespace deadlock {


static PathResult reconstructPath(
    const string& startId, 
    const string& targetId,
    const unordered_map<string, string>& parent,
    const unordered_map<string, size_t>& viaConn,
    double totalCost) 
{
    PathResult result;
    result.reachable = true;
    result.totalCost = totalCost;

    string curr = targetId;
    while (curr != startId) {
        result.assetIds.push_back(curr);
        result.connectionIndices.push_back(viaConn.at(curr));
        curr = parent.at(curr);
    }
    result.assetIds.push_back(startId);

    
    reverse(result.assetIds.begin(), result.assetIds.end());
    reverse(result.connectionIndices.begin(), result.connectionIndices.end());
    
    return result;
}

PathResult AttackAnalyzer::findFewestConnections(const Network& net, const string& startId, const string& targetId) {
    if (!net.findAsset(startId)) throw invalid_argument("Start asset not found: " + startId);
    if (!net.findAsset(targetId)) throw invalid_argument("Target asset not found: " + targetId);

    if (startId == targetId) {
        PathResult r;
        r.reachable = true;
        r.assetIds.push_back(startId);
        return r;
    }

    queue<string> q;
    unordered_map<string, bool> visited;
    unordered_map<string, string> parent;
    unordered_map<string, size_t> viaConn;

    q.push(startId);
    visited[startId] = true;

    while (!q.empty()) {
        string u = q.front();
        q.pop();

        if (u == targetId) break;

        for (size_t idx : net.getOutgoingIndices(u)) {
            const Connection& conn = net.getConnection(idx);
            if (!conn.isEnabled()) continue; 

            string v = conn.getTo();
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                viaConn[v] = idx;
                q.push(v);
            }
        }
    }

    if (!visited[targetId]) return PathResult{}; 
    return reconstructPath(startId, targetId, parent, viaConn, 0.0);
}

PathResult AttackAnalyzer::findLowestCost(const Network& net, const string& startId, const string& targetId) {
    if (!net.findAsset(startId)) throw invalid_argument("Start asset not found: " + startId);
    if (!net.findAsset(targetId)) throw invalid_argument("Target asset not found: " + targetId);

    if (startId == targetId) {
        PathResult r;
        r.reachable = true;
        r.assetIds.push_back(startId);
        return r;
    }

    
    typedef pair<double, string> pdi;
    priority_queue<pdi, vector<pdi>, greater<pdi> > pq;
    
    unordered_map<string, double> dist;
    unordered_map<string, string> parent;
    unordered_map<string, size_t> viaConn;

    
    for (const auto& a : net.getAssets()) {
        dist[a->getId()] = numeric_limits<double>::infinity();
    }

    dist[startId] = 0.0;
    pq.push(pdi(0.0, startId));

    while (!pq.empty()) {
        
        pdi top = pq.top();
        pq.pop();
        double d = top.first;
        string u = top.second;

        if (d > dist[u]) continue; 
        if (u == targetId) break;

        for (size_t idx : net.getOutgoingIndices(u)) {
            const Connection& conn = net.getConnection(idx);
            if (!conn.isEnabled()) continue;

            string v = conn.getTo();
            
            
            double weight = conn.getCost() + net.findAsset(v)->cumulativeRisk();
            
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                viaConn[v] = idx;
                pq.push(pdi(dist[v], v));
            }
        }
    }

    if (dist[targetId] == numeric_limits<double>::infinity()) return PathResult{};
    return reconstructPath(startId, targetId, parent, viaConn, dist[targetId]);
}

} 