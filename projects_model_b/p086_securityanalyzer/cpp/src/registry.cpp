#include "common.hpp"

namespace engine {

Asset *Registry::find(const string &id) {
    auto it = assets.find(id);
    if (it == assets.end()) {
        return nullptr;
    }
    return &it->second;
}

const Asset *Registry::find(const string &id) const {
    auto it = assets.find(id);
    if (it == assets.end()) {
        return nullptr;
    }
    return &it->second;
}

void Registry::add(const Asset &asset) {
    assets[asset.id] = asset;
}

void Registry::remove(const string &id) {
    assets.erase(id);
}

i64 Registry::count_assets() const {
    return static_cast<i64>(assets.size());
}

i64 Registry::count_findings() const {
    i64 total = 0;
    for (const auto &pair : assets) {
        total += static_cast<i64>(pair.second.findings.size());
    }
    return total;
}

i64 Registry::count_open() const {
    i64 total = 0;
    for (const auto &pair : assets) {
        total += static_cast<i64>(pair.second.open_rows().size());
    }
    return total;
}

i64 Registry::count_closed() const {
    return count_findings() - count_open();
}

i64 Registry::total_risk() const {
    i64 total = 0;
    for (const auto &pair : assets) {
        total += pair.second.risk();
    }
    return total;
}

}  // namespace engine
