#include "test_framework.hpp"
#include "Vulnerability.hpp"
#include "Asset.hpp"
#include "Connection.hpp"
#include "Network.hpp"
#include "SampleNetworks.hpp"
#include <stdexcept>
#include <string>

using namespace std;
using namespace deadlock;



TEST(vulnerability_risk_score_is_severity_times_exploitability) {
    Vulnerability v("V1", "test", 8.0, 0.5, 1.0);
    EXPECT_NEAR(v.riskScore(), 4.0, 1e-9);
}

TEST(vulnerability_patch_toggles_state) {
    Vulnerability v("V1", "test", 5.0, 0.5, 1.0);
    EXPECT_FALSE(v.isPatched());
    v.patch();
    EXPECT_TRUE(v.isPatched());
    v.unpatch();
    EXPECT_FALSE(v.isPatched());
}

TEST(vulnerability_rejects_out_of_range_severity) {
    EXPECT_THROW(Vulnerability("V1", "x", 11.0, 0.5, 1.0), invalid_argument);
    EXPECT_THROW(Vulnerability("V1", "x", -0.5, 0.5, 1.0), invalid_argument);
}

TEST(vulnerability_rejects_out_of_range_exploitability) {
    EXPECT_THROW(Vulnerability("V1", "x", 5.0, 1.5, 1.0), invalid_argument);
    EXPECT_THROW(Vulnerability("V1", "x", 5.0, -0.1, 1.0), invalid_argument);
}



TEST(asset_add_and_find_vulnerability) {
    Asset a("web", "Web", AssetType::Server, 0.5, 5);
    a.addVulnerability(Vulnerability("V1", "first",  7.0, 0.5, 1.0));
    a.addVulnerability(Vulnerability("V2", "second", 9.0, 0.5, 1.0));

    EXPECT_EQ(a.getVulnerabilities().size(), size_t{2});
    EXPECT_TRUE(a.findVulnerability("V1") != nullptr);
    EXPECT_TRUE(a.findVulnerability("V2") != nullptr);
    EXPECT_TRUE(a.findVulnerability("V3") == nullptr);
}

TEST(asset_duplicate_vulnerability_id_throws) {
    Asset a("web", "Web", AssetType::Server, 0.5, 5);
    a.addVulnerability(Vulnerability("V1", "first", 7.0, 0.5, 1.0));
    EXPECT_THROW(a.addVulnerability(Vulnerability("V1", "dup", 5.0, 0.5, 1.0)),
                 invalid_argument);
}

TEST(asset_cumulative_risk_skips_patched) {
    Asset a("web", "Web", AssetType::Server, 0.5, 5);
    a.addVulnerability(Vulnerability("V1", "x", 8.0, 0.5, 1.0)); 
    a.addVulnerability(Vulnerability("V2", "y", 6.0, 0.5, 1.0)); 
    EXPECT_NEAR(a.cumulativeRisk(), 7.0, 1e-9);

    a.findVulnerability("V1")->patch();
    EXPECT_NEAR(a.cumulativeRisk(), 3.0, 1e-9);
    EXPECT_TRUE(a.hasUnpatchedVulnerability());

    a.findVulnerability("V2")->patch();
    EXPECT_NEAR(a.cumulativeRisk(), 0.0, 1e-9);
    EXPECT_FALSE(a.hasUnpatchedVulnerability());
}

TEST(asset_rejects_invalid_importance_and_security) {
    EXPECT_THROW(Asset("a","n", AssetType::Server, 1.5, 5), invalid_argument);
    EXPECT_THROW(Asset("a","n", AssetType::Server, 0.5, 11), invalid_argument);
}



TEST(network_add_and_find_asset) {
    Network n("test");
    n.addAsset(Asset("a", "A", AssetType::Server, 0.5, 5));
    n.addAsset(Asset("b", "B", AssetType::Server, 0.5, 5));

    EXPECT_TRUE(n.findAsset("a") != nullptr);
    EXPECT_TRUE(n.findAsset("b") != nullptr);
    EXPECT_TRUE(n.findAsset("c") == nullptr);
    EXPECT_EQ(n.getAssets().size(), size_t{2});
}

TEST(network_duplicate_asset_id_throws) {
    Network n("test");
    n.addAsset(Asset("a", "A", AssetType::Server, 0.5, 5));
    EXPECT_THROW(n.addAsset(Asset("a", "A2", AssetType::Server, 0.5, 5)),
                 invalid_argument);
}

TEST(network_connection_requires_known_endpoints) {
    Network n("test");
    n.addAsset(Asset("a", "A", AssetType::Server, 0.5, 5));
    EXPECT_THROW(n.addConnection(Connection("a", "missing", 1.0)), invalid_argument);
    EXPECT_THROW(n.addConnection(Connection("missing", "a", 1.0)), invalid_argument);
}

TEST(network_adjacency_tracks_outgoing_connections) {
    Network n("test");
    n.addAsset(Asset("a", "A", AssetType::Server, 0.5, 5));
    n.addAsset(Asset("b", "B", AssetType::Server, 0.5, 5));
    n.addAsset(Asset("c", "C", AssetType::Server, 0.5, 5));
    n.addConnection(Connection("a", "b", 1.0));
    n.addConnection(Connection("a", "c", 2.0));
    n.addConnection(Connection("b", "c", 1.0));

    const auto& outA = n.getOutgoingIndices("a");
    EXPECT_EQ(outA.size(), size_t{2});
    EXPECT_EQ(n.getConnection(outA[0]).getTo(), string("b"));
    EXPECT_EQ(n.getConnection(outA[1]).getTo(), string("c"));

    const auto& outB = n.getOutgoingIndices("b");
    EXPECT_EQ(outB.size(), size_t{1});
    EXPECT_EQ(n.getConnection(outB[0]).getTo(), string("c"));

    EXPECT_EQ(n.getOutgoingIndices("c").size(), size_t{0});
}

TEST(network_unknown_outgoing_id_throws) {
    Network n("test");
    n.addAsset(Asset("a", "A", AssetType::Server, 0.5, 5));
    EXPECT_THROW(n.getOutgoingIndices("missing"), invalid_argument);
}



TEST(sample_network_has_expected_assets) {
    Network net = makeCorporateHQ();
    EXPECT_TRUE(net.findAsset("internet") != nullptr);
    EXPECT_TRUE(net.findAsset("fw")       != nullptr);
    EXPECT_TRUE(net.findAsset("web")      != nullptr);
    EXPECT_TRUE(net.findAsset("app")      != nullptr);
    EXPECT_TRUE(net.findAsset("db")       != nullptr);
    EXPECT_TRUE(net.findAsset("ws")       != nullptr);
    EXPECT_TRUE(net.findAsset("backup")   != nullptr);
    EXPECT_TRUE(net.findAsset("crown")    != nullptr);
    EXPECT_EQ(net.getAssets().size(), size_t{8});
    EXPECT_EQ(net.findAsset("crown")->getType(), AssetType::CriticalTarget);
}

TEST(sample_network_has_expected_connections) {
    Network net = makeCorporateHQ();
    EXPECT_EQ(net.getAllConnections().size(), size_t{11});
    EXPECT_EQ(net.getOutgoingIndices("internet").size(), size_t{1});
    EXPECT_EQ(net.getOutgoingIndices("fw").size(),       size_t{2});
    EXPECT_EQ(net.getOutgoingIndices("web").size(),      size_t{3});
}

TEST(sample_network_vulnerabilities_are_on_expected_assets) {
    Network net = makeCorporateHQ();
    EXPECT_EQ(net.findAsset("web")->getVulnerabilities().size(),    size_t{2});
    EXPECT_EQ(net.findAsset("app")->getVulnerabilities().size(),    size_t{1});
    EXPECT_EQ(net.findAsset("crown")->getVulnerabilities().size(),  size_t{1});
    EXPECT_EQ(net.findAsset("fw")->getVulnerabilities().size(),     size_t{0});
}