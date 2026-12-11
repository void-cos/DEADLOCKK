#pragma once
#include "Asset.hpp"
#include "Connection.hpp"
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

namespace deadlock {

class Network {
public:
    explicit Network(string name);
    
    
    Network(const Network& other);
    Network& operator=(const Network& other);

    const string& getName() const noexcept { return name_; }

    void addAsset(Asset asset);
    void addConnection(Connection conn);

    Asset*       findAsset(const string& id) noexcept;
    const Asset* findAsset(const string& id) const noexcept;

    const vector<unique_ptr<Asset>>& getAssets() const noexcept { return assets_; }

    const vector<size_t>& getOutgoingIndices(const string& id) const;

    const vector<Connection>& getAllConnections() const noexcept { return connections_; }
    vector<Connection>&       getAllConnections()       noexcept { return connections_; }

    const Connection& getConnection(size_t idx) const { return connections_.at(idx); }
    Connection&       getConnection(size_t idx)       { return connections_.at(idx); }

    void resetCompromiseFlags() noexcept;

private:
    string name_;
    vector<unique_ptr<Asset>> assets_;
    unordered_map<string, size_t> assetIndex_;

    vector<Connection> connections_;
    unordered_map<string, vector<size_t>> adjacency_;
};

} 