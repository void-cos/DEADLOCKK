#include "test_framework.hpp"
#include "DefenseSimulator.hpp"
#include "SampleNetworks.hpp"
#include <stdexcept>

using namespace std;
using namespace deadlock;

TEST(deep_copy_isolates_scenarios) {
    Network base = makeCorporateHQ();
    Network copy = base;
    
    
    copy.findAsset("crown")->findVulnerability("V-CJ-1")->patch();
    
   
    EXPECT_FALSE(base.findAsset("crown")->findVulnerability("V-CJ-1")->isPatched());
    EXPECT_TRUE(copy.findAsset("crown")->findVulnerability("V-CJ-1")->isPatched());
}

TEST(defense_patch_and_undo) {
    Network base = makeCorporateHQ();
    DefenseSimulator sim(base);
    
    EXPECT_TRUE(sim.applyPatch("crown", "V-CJ-1"));
    EXPECT_TRUE(sim.getCurrentNetwork().findAsset("crown")->findVulnerability("V-CJ-1")->isPatched());
    
    
    EXPECT_FALSE(sim.applyPatch("crown", "V-CJ-1")); 
    EXPECT_FALSE(sim.applyPatch("missing", "V-CJ-1"));
    
    
    EXPECT_TRUE(sim.undo());
    EXPECT_FALSE(sim.getCurrentNetwork().findAsset("crown")->findVulnerability("V-CJ-1")->isPatched());
}

TEST(defense_connection_toggle_and_undo) {
    Network base = makeCorporateHQ();
    DefenseSimulator sim(base);
    
    size_t idx = 0;
    for (size_t i = 0; i < base.getAllConnections().size(); ++i) {
        if (base.getConnection(i).getFrom() == "db" && base.getConnection(i).getTo() == "crown") {
            idx = i; break;
        }
    }

    EXPECT_TRUE(sim.disableConnection(idx));
    EXPECT_FALSE(sim.getCurrentNetwork().getConnection(idx).isEnabled());
    
    EXPECT_TRUE(sim.undo());
    EXPECT_TRUE(sim.getCurrentNetwork().getConnection(idx).isEnabled());
}

TEST(defense_alternative_paths) {
    Network base = makeCorporateHQ();
    DefenseSimulator sim(base);
    
    
    size_t idx = 0;
    for (size_t i = 0; i < base.getAllConnections().size(); ++i) {
        if (base.getConnection(i).getFrom() == "fw" && base.getConnection(i).getTo() == "ws") {
            idx = i; break;
        }
    }
    sim.disableConnection(idx);

    
    string comparison = sim.comparePaths("internet", "crown");
    EXPECT_TRUE(comparison.find("Alternative path found!") != string::npos);
}

TEST(defense_recommendations) {
    Network base = makeCorporateHQ();
    DefenseSimulator sim(base);
    
    auto recs = sim.getRecommendations("internet", "crown");
    EXPECT_FALSE(recs.empty());
    
    
    EXPECT_TRUE(recs[0].score > 0.0);
}