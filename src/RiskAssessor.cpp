#include "RiskAssessor.hpp"
#include <algorithm>
#include <queue>
#include <stdexcept>

using namespace std;

namespace deadlock {

double RiskAssessor::calculateVulnerabilityRisk(double severity, double exploitability, double assetImportance) {
    if (severity < 0.0 || severity > 10.0) throw invalid_argument("Severity must be [0,10]");
    if (exploitability < 0.0 || exploitability > 1.0) throw invalid_argument("Exploitability must be [0,1]");
    if (assetImportance < 0.0 || assetImportance > 1.0) throw invalid_argument("Importance must be [0,1]");

    
    double baseRisk = (severity / 10.0) * exploitability * 100.0;
    double importanceMultiplier = 0.5 + (0.5 * assetImportance);
    return baseRisk * importanceMultiplier;
}

bool RiskAssessor::compareRisk(const RiskFinding& a, const RiskFinding& b) {
    if (a.normalizedRisk != b.normalizedRisk) {
        return a.normalizedRisk > b.normalizedRisk; 
    }
    if (a.assetId != b.assetId) {
        return a.assetId < b.assetId; 
    }
    return a.vulnId < b.vulnId;
}

static vector<RiskFinding> collectFindings(const Network& net) {
    vector<RiskFinding> findings;
    for (const auto& asset : net.getAssets()) {
        for (const auto& vuln : asset->getVulnerabilities()) {
            if (!vuln.isPatched()) {
                double risk = RiskAssessor::calculateVulnerabilityRisk(
                    vuln.getSeverity(), vuln.getExploitability(), asset->getImportance());
                
                RiskFinding rf;
                rf.assetId = asset->getId();
                rf.vulnId = vuln.getId();
                rf.normalizedRisk = risk;
                findings.push_back(rf);
            }
        }
    }
    return findings;
}

vector<RiskFinding> RiskAssessor::rankVulnerabilities(const Network& net) {
    vector<RiskFinding> findings = collectFindings(net);
    if (findings.size() > 1) {
        mergeSort(findings, 0, findings.size() - 1);
    }
    return findings;
}

void RiskAssessor::mergeSort(vector<RiskFinding>& arr, size_t left, size_t right) {
    if (left < right) {
        size_t mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void RiskAssessor::merge(vector<RiskFinding>& arr, size_t left, size_t mid, size_t right) {
    size_t n1 = mid - left + 1;
    size_t n2 = right - mid;

    vector<RiskFinding> L(n1), R(n2);
    for (size_t i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (size_t j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    size_t i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (compareRisk(L[i], R[j])) {
            arr[k] = L[i];
            ++i;
        } else {
            arr[k] = R[j];
            ++j;
        }
        ++k;
    }
    while (i < n1) { arr[k] = L[i]; ++i; ++k; }
    while (j < n2) { arr[k] = R[j]; ++j; ++k; }
}

vector<RiskFinding> RiskAssessor::getTopRisks(const Network& net, size_t k) {
    vector<RiskFinding> findings = collectFindings(net);
    
    
    auto cmp = [](const RiskFinding& a, const RiskFinding& b) {
        return RiskAssessor::compareRisk(a, b); 
    };
    priority_queue<RiskFinding, vector<RiskFinding>, decltype(cmp)> pq(cmp);

    for (const auto& f : findings) {
        pq.push(f);
        if (pq.size() > k) {
            pq.pop();
        }
    }

    vector<RiskFinding> result;
    while (!pq.empty()) {
        result.push_back(pq.top());
        pq.pop();
    }
    reverse(result.begin(), result.end());
    return result;
}

} 