#pragma once
#include "Vulnerability.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace deadlock {

enum class AssetType {
    Workstation,
    Server,
    Database,
    Router,
    Firewall,
    CriticalTarget
};

const char* toString(AssetType t) noexcept;

class Asset {
public:
    Asset(string id, string name, AssetType type,
          double importance, int securityLevel);

    const string& getId() const noexcept { return id_; }
    const string& getName() const noexcept { return name_; }
    AssetType getType() const noexcept { return type_; }
    double getImportance() const noexcept { return importance_; }
    int    getSecurityLevel() const noexcept { return securityLevel_; }

    bool isCompromised() const noexcept { return compromised_; }
    void compromise() noexcept       { compromised_ = true;  }
    void resetCompromise() noexcept  { compromised_ = false; }

    void addVulnerability(Vulnerability v);
    const vector<Vulnerability>& getVulnerabilities() const noexcept { return vulns_; }

    Vulnerability*       findVulnerability(const string& id) noexcept;
    const Vulnerability* findVulnerability(const string& id) const noexcept;

    double cumulativeRisk() const noexcept;
    bool   hasUnpatchedVulnerability() const noexcept;

private:
    string id_;
    string name_;
    AssetType type_;
    double    importance_;
    int       securityLevel_;
    bool      compromised_ = false;
    vector<Vulnerability> vulns_;
};

} 