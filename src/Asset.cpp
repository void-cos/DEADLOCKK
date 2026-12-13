#include "Asset.hpp"
#include <stdexcept>

using namespace std;

namespace deadlock {
//assets to text
const char* toString(AssetType t) noexcept {
    switch (t) {
        case AssetType::Workstation:    return "Workstation";
        case AssetType::Server:         return "Server";
        case AssetType::Database:       return "Database";
        case AssetType::Router:         return "Router";
        case AssetType::Firewall:       return "Firewall";
        case AssetType::CriticalTarget: return "CriticalTarget";
    }
    return "Unknown";
}
//constructor & initialization
Asset::Asset(string id, string name, AssetType type,
             double importance, int securityLevel)
    : id_(move(id)),
      name_(move(name)),
      type_(type),
      importance_(importance),
      securityLevel_(securityLevel)
{
    if (id_.empty())
        throw invalid_argument("Asset id must be non-empty");
    if (importance_ < 0.0 || importance_ > 1.0)
        throw invalid_argument("Asset importance must be in [0,1]");
    if (securityLevel_ < 0 || securityLevel_ > 10)
        throw invalid_argument("Asset security level must be in [0,10]");
}
// find vuln id
void Asset::addVulnerability(Vulnerability v) {
    if (findVulnerability(v.getId()))
        throw invalid_argument(
            "Duplicate vulnerability id on asset '" + id_ + "': " + v.getId());
    vulns_.push_back(move(v));
}
//modification
Vulnerability* Asset::findVulnerability(const string& id) noexcept {
    for (auto& v : vulns_) if (v.getId() == id) return &v;
    return nullptr;
}
//no modification
const Vulnerability* Asset::findVulnerability(const string& id) const noexcept {
    for (const auto& v : vulns_) if (v.getId() == id) return &v;
    return nullptr;
}

double Asset::cumulativeRisk() const noexcept {
    double total = 0.0;
    for (const auto& v : vulns_)
        if (!v.isPatched()) total += v.riskScore();
    return total;
}
//atleast one
bool Asset::hasUnpatchedVulnerability() const noexcept {
    for (const auto& v : vulns_) if (!v.isPatched()) return true;
    return false;
}

} 