#include "SampleNetworks.hpp"

using namespace std;

namespace deadlock {

Network makeCorporateHQ() {
    Network net("Corporate HQ");

    
    net.addAsset(Asset("internet", "Internet Gateway",    AssetType::Router,         0.20, 8));
    net.addAsset(Asset("fw",       "Edge Firewall / DMZ", AssetType::Firewall,       0.50, 9));
    net.addAsset(Asset("web",      "Public Web Server",   AssetType::Server,         0.60, 6));
    net.addAsset(Asset("app",      "Application Server",  AssetType::Server,         0.70, 7));
    net.addAsset(Asset("db",       "Customer Database",   AssetType::Database,       0.85, 8));
    net.addAsset(Asset("ws",       "Admin Workstation",   AssetType::Workstation,    0.75, 7));
    net.addAsset(Asset("backup",   "Backup Server",       AssetType::Server,         0.65, 5));
    net.addAsset(Asset("crown",    "Crown Jewel (Vault)", AssetType::CriticalTarget, 1.00, 9));

    
    net.findAsset("web")->addVulnerability(
        Vulnerability("V-WEB-1", "Outdated TLS library with known CVEs", 7.0, 0.6, 3.0));
    net.findAsset("web")->addVulnerability(
        Vulnerability("V-WEB-2", "SQL injection in public login form",   9.0, 0.8, 5.0));
    net.findAsset("app")->addVulnerability(
        Vulnerability("V-APP-1", "Default admin credentials on mgmt port", 8.0, 0.7, 2.0));
    net.findAsset("db")->addVulnerability(
        Vulnerability("V-DB-1",  "Unpatched database engine CVE",        9.0, 0.5, 6.0));
    net.findAsset("ws")->addVulnerability(
        Vulnerability("V-WS-1",  "Phishing-susceptible email client",    6.0, 0.9, 1.0));
    net.findAsset("backup")->addVulnerability(
        Vulnerability("V-BK-1",  "Weak service credentials",             7.0, 0.8, 2.0));
    net.findAsset("crown")->addVulnerability(
        Vulnerability("V-CJ-1",  "Zero-day in custom vault software",   10.0, 0.3, 10.0));

    
    net.addConnection(Connection("internet", "fw",     1.0));
    net.addConnection(Connection("fw",       "web",    1.5));
    net.addConnection(Connection("fw",       "ws",     4.0, true, "rare-route"));
    net.addConnection(Connection("web",      "app",    2.0));
    net.addConnection(Connection("web",      "db",     3.0, true, "admin-only"));
    net.addConnection(Connection("web",      "backup", 3.0));
    net.addConnection(Connection("app",      "db",     1.0));
    net.addConnection(Connection("app",      "ws",     2.0));
    net.addConnection(Connection("ws",       "crown",  1.0));
    net.addConnection(Connection("db",       "crown",  2.0));
    net.addConnection(Connection("backup",   "crown",  3.0));

    return net;
}

} 