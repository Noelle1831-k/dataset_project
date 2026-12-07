#include "common.hpp"
using namespace std;
using namespace engine;

const Threat *Registry::get(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::add(const Threat &threat) {
    if (items_.count(threat.id)) fail("exists");
    items_[threat.id] = threat;
}

void Registry::put(const Threat &threat) { items_[threat.id] = threat; }

void Registry::remove(const string &id) {
    if (!items_.count(id)) fail("not_found");
    items_.erase(id);
}

vector<Threat> Registry::all() const {
    vector<Threat> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) rows.push_back(entry.second);
    return rows;
}

size_t Registry::count() const { return items_.size(); }
