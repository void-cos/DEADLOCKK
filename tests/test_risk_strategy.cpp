#include "test_framework.hpp"
#include "RiskAssessor.hpp"
#include "AttackStrategy.hpp"
#include "SampleNetworks.hpp"
#include <stdexcept>
#include <vector>

using namespace std;
using namespace deadlock;

TEST(risk_formula_normalization) {
    EXPECT_NEAR(RiskAssessor::calculateVulnerabilityRisk(10.0, 1.0, 1.0), 100.0, 1e-9);
    EXPECT_NEAR(RiskAssessor::calculateVulnerabilityRisk(5.0, 0.5, 0.0), 12.5, 1e-9);
}

TEST(risk_merge_sort_and_priority_queue_match) {
    Network net = makeCorporateHQ();
    
    vector<RiskFinding> sorted = RiskAssessor::rankVulnerabilities(net);
    EXPECT_EQ(sorted.size(), size_t{7});
    
    vector<RiskFinding> top3 = RiskAssessor::getTopRisks(net, 3);
    EXPECT_EQ(top3.size(), size_t{3});

    for (size_t i = 0; i < 3; ++i) {
        EXPECT_EQ(top3[i].assetId, sorted[i].assetId);
        EXPECT_EQ(top3[i].vulnId, sorted[i].vulnId);
    }
    
    for (size_t i = 1; i < sorted.size(); ++i) {
        EXPECT_TRUE(sorted[i-1].normalizedRisk >= sorted[i].normalizedRisk);
    }
}

TEST(risk_ignores_patched_vulns) {
    Network net = makeCorporateHQ();
    net.findAsset("crown")->findVulnerability("V-CJ-1")->patch();
    
    vector<RiskFinding> sorted = RiskAssessor::rankVulnerabilities(net);
    EXPECT_EQ(sorted.size(), size_t{6});
    EXPECT_TRUE(sorted[0].vulnId != "V-CJ-1");
}

TEST(strategies_diverge_on_divergent_network) {
    Network net("Diverging");
    net.addAsset(Asset("A", "Start", AssetType::Workstation, 0.5, 5));
    net.addAsset(Asset("B", "Target", AssetType::CriticalTarget, 1.0, 5));
    net.addAsset(Asset("C", "Hop 1", AssetType::Server, 0.5, 5));
    net.addAsset(Asset("D", "Hop 2", AssetType::Server, 0.5, 5));

    net.addConnection(Connection("A", "B", 10.0)); 
    net.addConnection(Connection("A", "C", 1.0));  
    net.addConnection(Connection("C", "D", 1.0));
    net.addConnection(Connection("D", "B", 1.0));  
    
    ShortestPathStrategy bfs;
    LowestRiskStrategy dijkstra;
    
    PathResult p1 = bfs.execute(net, "A", "B");
    PathResult p2 = dijkstra.execute(net, "A", "B");
    
    EXPECT_EQ(p1.connectionIndices.size(), size_t{1});
    EXPECT_EQ(p2.connectionIndices.size(), size_t{3});
    EXPECT_TRUE(p1.totalCost != p2.totalCost);
}

TEST(high_value_target_auto_selection) {
    Network net = makeCorporateHQ();
    HighValueTargetStrategy strategy;
    
    PathResult res = strategy.execute(net, "internet", "");
    
    EXPECT_TRUE(res.reachable);
    EXPECT_EQ(res.assetIds.back(), string("crown"));
}

TEST(strategy_respects_disabled_connections) {
    Network net = makeCorporateHQ();
    for (auto& c : net.getAllConnections()) {
        if (c.getFrom() == "db" && c.getTo() == "crown") c.disable();
    }
    
    ShortestPathStrategy bfs;
    PathResult res = bfs.execute(net, "internet", "crown");
    
    EXPECT_TRUE(res.reachable);
    EXPECT_TRUE(res.assetIds[res.assetIds.size() - 2] != "db");
}