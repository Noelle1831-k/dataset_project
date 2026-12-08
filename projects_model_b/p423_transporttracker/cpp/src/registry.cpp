#include "common.hpp"

using namespace std;

namespace engine {

namespace {

void bump(Registry &reg, const string &mode, i64 delta) {
    auto it = reg.mode_counts.find(mode);
    if (it == reg.mode_counts.end()) {
        reg.mode_counts[mode] = delta;
    } else {
        it->second += delta;
    }
}

}  // namespace

bool registry_add(Registry &reg, const Vehicle &vehicle) {
    if (reg.items.count(vehicle.vid) > 0) {
        return false;
    }
    reg.items[vehicle.vid] = vehicle;
    bump(reg, vehicle.mode, 1);
    return true;
}

bool registry_replace(Registry &reg, const Vehicle &vehicle) {
    auto it = reg.items.find(vehicle.vid);
    if (it == reg.items.end()) {
        return registry_add(reg, vehicle);
    }
    if (it->second.mode != vehicle.mode) {
        bump(reg, it->second.mode, -1);
        bump(reg, vehicle.mode, 1);
    }
    it->second = vehicle;
    return true;
}

bool registry_drop(Registry &reg, const string &vid) {
    auto it = reg.items.find(vid);
    if (it == reg.items.end()) {
        return false;
    }
    bump(reg, it->second.mode, -1);
    reg.items.erase(it);
    return true;
}

Vehicle *registry_find(Registry &reg, const string &vid) {
    auto it = reg.items.find(vid);
    return it == reg.items.end() ? nullptr : &it->second;
}

const Vehicle *registry_find(const Registry &reg, const string &vid) {
    auto it = reg.items.find(vid);
    return it == reg.items.end() ? nullptr : &it->second;
}

bool registry_has(const Registry &reg, const string &vid) {
    return reg.items.count(vid) > 0;
}

vector<string> registry_ids(const Registry &reg) {
    vector<string> ids;
    ids.reserve(reg.items.size());
    for (const auto &pair : reg.items) {
        ids.push_back(pair.first);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

i64 registry_mode_count(const Registry &reg, const string &mode) {
    auto it = reg.mode_counts.find(mode);
    return it == reg.mode_counts.end() ? 0 : it->second;
}

i64 registry_total_passengers(const Registry &reg) {
    i64 total = 0;
    for (const auto &pair : reg.items) {
        total += pair.second.passengers;
    }
    return total;
}

}  // namespace engine
