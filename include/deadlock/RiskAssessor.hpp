#pragma once
#include "Network.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace deadlock {

struct RiskFinding {
    string assetId;
    string vulnId;
    double normalizedRisk;
};

class RiskAssessor {
public:
    static double calculateVulnerabilityRisk(double severity, double exploitability, double assetImportance);
    static vector<RiskFinding> rankVulnerabilities(const Network& net);
    static vector<RiskFinding> getTopRisks(const Network& net, size_t k);

private:
    static void mergeSort(vector<RiskFinding>& arr, size_t left, size_t right);
    static void merge(vector<RiskFinding>& arr, size_t left, size_t mid, size_t right);
    static bool compareRisk(const RiskFinding& a, const RiskFinding& b);
};

} // namespace deadlock