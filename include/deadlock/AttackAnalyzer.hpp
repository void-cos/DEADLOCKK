#pragma once
#include "Network.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace deadlock {

struct PathResult {
    vector<string> assetIds;           
    vector<size_t> connectionIndices;  
    double totalCost = 0.0;            
    bool reachable = false;            
};

class AttackAnalyzer {
public:
    
    static PathResult findFewestConnections(const Network& net, 
                                            const string& startId, 
                                            const string& targetId);

    
    static PathResult findLowestCost(const Network& net, 
                                     const string& startId, 
                                     const string& targetId);
};

} 