#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::put(const Asset& asset) {
    bool existed = items_.count(asset.asset_id) > 0;
    items_[asset.asset_id] = asset;
    return !existed;
}

const Asset* Registry::get(const string& asset_id) const {
    auto found = items_.find(asset_id);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& asset_id) const {
    return items_.count(asset_id) > 0;
}

bool Registry::remove(const string& asset_id) {
    return items_.erase(asset_id) > 0;
}

vector<Asset> Registry::allAssets() const {
    vector<Asset> result;
    result.reserve(items_.size());
    for (const auto& item : items_) {
        result.push_back(item.second);
    }
    return result;
}

size_t Registry::size() const {
    return items_.size();
}

int Registry::alertCount() const {
    int total = 0;
    for (const auto& item : items_) {
        if (statusOf(item.second) == "ALERT") {
            total += 1;
        }
    }
    return total;
}

void Registry::stateCounts(int& safe, int& watch, int& alert) const {
    safe = 0;
    watch = 0;
    alert = 0;
    for (const auto& item : items_) {
        string status = statusOf(item.second);
        if (status == "SAFE") {
            safe += 1;
        } else if (status == "WATCH") {
            watch += 1;
        } else {
            alert += 1;
        }
    }
}
