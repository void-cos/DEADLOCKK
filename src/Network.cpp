#include "Network.hpp"
#include <stdexcept>

using namespace std;

namespace deadlock {

Network::Network(string name) : name_(move(name)) {
    if (name_.empty())
        throw invalid_argument("Network name must be non-empty");
}


Network::Network(const Network& other) : name_(other.name_) {
    for (const auto& a : other.assets_) {
        assets_.push_back(make_unique<Asset>(*a));
    }
    assetIndex_ = other.assetIndex_;
    connections_ = other.connections_;
    adjacency_ = other.adjacency_;
}


Network& Network::operator=(const Network& other) {
    if (this != &other) {
        name_ = other.name_;
        assets_.clear();
        for (const auto& a : other.assets_) {
            assets_.push_back(make_unique<Asset>(*a));
        }
        assetIndex_ = other.assetIndex_;
        connections_ = other.connections_;
        adjacency_ = other.adjacency_;
    }
    return *this;
}

void Network::addAsset(Asset asset) {
    if (assetIndex_.count(asset.getId()))
        throw invalid_argument("Duplicate asset id: " + asset.getId());
    adjacency_[asset.getId()] = {}; 
    assetIndex_[asset.getId()] = assets_.size();
    assets_.push_back(make_unique<Asset>(move(asset)));
}

void Network::addConnection(Connection conn) {
    const string from = conn.getFrom();
    if (!findAsset(from))
        throw invalid_argument("Connection source asset not found: " + from);
    if (!findAsset(conn.getTo()))
        throw invalid_argument("Connection target asset not found: " + conn.getTo());

    const size_t idx = connections_.size();
    connections_.push_back(move(conn));
    adjacency_[from].push_back(idx);
}

Asset* Network::findAsset(const string& id) noexcept {
    auto it = assetIndex_.find(id);
    return it == assetIndex_.end() ? nullptr : assets_[it->second].get();
}

const Asset* Network::findAsset(const string& id) const noexcept {
    auto it = assetIndex_.find(id);
    return it == assetIndex_.end() ? nullptr : assets_[it->second].get();
}

const vector<size_t>& Network::getOutgoingIndices(const string& id) const {
    if (!findAsset(id))
        throw invalid_argument("Asset not found: " + id);
    return adjacency_.at(id);
}

void Network::resetCompromiseFlags() noexcept {
    for (auto& a : assets_) a->resetCompromise();
}

} 