#include "test_framework.hpp"
#include "AttackAnalyzer.hpp"
#include "Network.hpp"
#include "SampleNetworks.hpp"
#include <stdexcept>

using namespace std;
using namespace deadlock;

Network makeDivergingNetwork() {
    Network n("Diverging");
    n.addAsset(Asset("A", "Start", AssetType::Workstation, 0.5, 5));
    n.addAsset(Asset("B", "Target", AssetType::CriticalTarget, 1.0, 5));
    n.addAsset(Asset("C", "Hop 1", AssetType::Server, 0.5, 5));
    n.addAsset(Asset("D", "Hop 2", AssetType::Server, 0.5, 5));

    
    
    n.addConnection(Connection("A", "B", 10.0)); 
    n.addConnection(Connection("A", "C", 1.0));  
    n.addConnection(Connection("C", "D", 1.0));
    n.addConnection(Connection("D", "B", 1.0));  

    return n;
}

TEST(bfs_finds_fewest_hops) {
    Network net = makeDivergingNetwork();
    auto res = AttackAnalyzer::findFewestConnections(net, "A", "B");
    
    EXPECT_TRUE(res.reachable);
    EXPECT_EQ(res.assetIds.size(), size_t{2});
    EXPECT_EQ(res.assetIds[0], string("A"));
    EXPECT_EQ(res.assetIds[1], string("B"));
    EXPECT_EQ(res.connectionIndices.size(), size_t{1});
}

TEST(dijkstra_finds_lowest_cost) {
    Network net = makeDivergingNetwork();
    auto res = AttackAnalyzer::findLowestCost(net, "A", "B");
    
    EXPECT_TRUE(res.reachable);
    EXPECT_EQ(res.assetIds.size(), size_t{4});
    EXPECT_EQ(res.assetIds[0], string("A"));
    EXPECT_EQ(res.assetIds[1], string("C"));
    EXPECT_EQ(res.assetIds[2], string("D"));
    EXPECT_EQ(res.assetIds[3], string("B"));
    EXPECT_NEAR(res.totalCost, 3.0, 1e-9);
}

TEST(bfs_unreachable_target) {
    Network net = makeDivergingNetwork();
    auto res = AttackAnalyzer::findFewestConnections(net, "A", "B");
    
    net.getConnection(res.connectionIndices[0]).disable();
    
    
    auto res2 = AttackAnalyzer::findFewestConnections(net, "A", "B");
    EXPECT_TRUE(res2.reachable);
    EXPECT_EQ(res2.assetIds.size(), size_t{4});
}

TEST(dijkstra_skips_disabled_connections) {
    Network net = makeDivergingNetwork();
    
    for (auto& c : net.getAllConnections()) {
        if (c.getFrom() == "A" && c.getTo() == "C") c.disable();
        if (c.getFrom() == "C" && c.getTo() == "D") c.disable();
        if (c.getFrom() == "D" && c.getTo() == "B") c.disable();
    }

    auto res = AttackAnalyzer::findLowestCost(net, "A", "B");
    EXPECT_TRUE(res.reachable);
    EXPECT_EQ(res.assetIds.size(), size_t{2});
    EXPECT_NEAR(res.totalCost, 10.0, 1e-9);
}

TEST(analysis_missing_assets_throws) {
    Network net = makeDivergingNetwork();
    EXPECT_THROW(AttackAnalyzer::findFewestConnections(net, "A", "Missing"), invalid_argument);
    EXPECT_THROW(AttackAnalyzer::findLowestCost(net, "Missing", "B"), invalid_argument);
}

TEST(analysis_unreachable_target) {
    Network net = makeDivergingNetwork();
    
    for (auto& c : net.getAllConnections()) {
        if (c.getTo() == "B") c.disable();
    }

    auto res1 = AttackAnalyzer::findFewestConnections(net, "A", "B");
    EXPECT_FALSE(res1.reachable);
    EXPECT_TRUE(res1.assetIds.empty());

    auto res2 = AttackAnalyzer::findLowestCost(net, "A", "B");
    EXPECT_FALSE(res2.reachable);
    EXPECT_TRUE(res2.assetIds.empty());
}

TEST(analysis_same_start_and_target) {
    Network net = makeCorporateHQ();
    auto res = AttackAnalyzer::findLowestCost(net, "web", "web");
    EXPECT_TRUE(res.reachable);
    EXPECT_EQ(res.assetIds.size(), size_t{1});
    EXPECT_EQ(res.assetIds[0], string("web"));
}

TEST(analysis_sample_network_path) {
    Network net = makeCorporateHQ();
    
    auto res = AttackAnalyzer::findLowestCost(net, "internet", "crown");
    EXPECT_TRUE(res.reachable);
    
    
    for (size_t i = 0; i < res.connectionIndices.size(); ++i) {
        const Connection& c = net.getConnection(res.connectionIndices[i]);
        EXPECT_EQ(c.getFrom(), res.assetIds[i]);
        EXPECT_EQ(c.getTo(), res.assetIds[i+1]);
    }
}