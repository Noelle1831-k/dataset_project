#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::bind(const Campaign& campaign) {
    campaign_ = campaign;
    has_campaign_ = true;
    return true;
}

bool Registry::ready() const {
    return has_campaign_ && campaign_.initialized;
}

bool Registry::add(const Vigilante& vig) {
    if (entities_.find(vig.vid) != entities_.end()) {
        return false;
    }
    entities_.emplace(vig.vid, vig);
    order_.push_back(vig.vid);
    return true;
}

bool Registry::has(const string& vid) const {
    return entities_.find(vid) != entities_.end();
}

Vigilante* Registry::get(const string& vid) {
    auto it = entities_.find(vid);
    return it == entities_.end() ? nullptr : &it->second;
}

const Vigilante* Registry::get(const string& vid) const {
    auto it = entities_.find(vid);
    return it == entities_.end() ? nullptr : &it->second;
}

size_t Registry::count() const {
    return order_.size();
}

vector<Vigilante> Registry::all() const {
    vector<Vigilante> roster;
    roster.reserve(order_.size());
    for (const string& vid : order_) {
        auto it = entities_.find(vid);
        if (it != entities_.end()) {
            roster.push_back(it->second);
        }
    }
    return roster;
}

i64 Registry::total_score() const {
    i64 total = 0;
    for (const Vigilante& vig : all()) {
        total += vig.score;
    }
    return total;
}

i64 Registry::total_captures() const {
    i64 total = 0;
    for (const Vigilante& vig : all()) {
        total += vig.captures;
    }
    return total;
}

i64 Registry::total_heat() const {
    i64 total = 0;
    for (const Vigilante& vig : all()) {
        total += vig.heat;
    }
    return total;
}

Campaign& Registry::campaign() {
    return campaign_;
}

const Campaign& Registry::campaign() const {
    return campaign_;
}

RegistrySnapshot Registry::snapshot() const {
    RegistrySnapshot snap;
    snap.has_campaign = has_campaign_;
    snap.campaign = campaign_;
    snap.order = order_;
    for (const string& vid : order_) {
        auto it = entities_.find(vid);
        if (it != entities_.end()) {
            snap.entities.emplace(vid, it->second);
        }
    }
    return snap;
}

void Registry::restore(const RegistrySnapshot& snap) {
    campaign_ = snap.campaign;
    has_campaign_ = snap.has_campaign;
    entities_ = snap.entities;
    order_ = snap.order;
}
