#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::contains(const string& id) const {
    return items_.find(id) != items_.end();
}

const Route* Registry::find(const string& id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::put(const Route& route) {
    items_[route.id] = route;
}

bool Registry::remove(const string& id) {
    auto found = items_.find(id);
    if (found == items_.end()) return false;
    items_.erase(found);
    return true;
}

vector<Route> Registry::values() const {
    vector<Route> routes;
    for (const auto& entry : items_) routes.push_back(entry.second);
    return routes;
}

size_t Registry::count() const {
    return items_.size();
}

i64 Registry::total_cost() const {
    i64 total = 0;
    for (const auto& entry : items_) total += entry.second.cost;
    return total;
}

i64 Registry::total_duration() const {
    i64 total = 0;
    for (const auto& entry : items_) total += entry.second.duration;
    return total;
}

i64 Registry::max_distance() const {
    i64 largest = 0;
    for (const auto& entry : items_) {
        if (entry.second.distance > largest) largest = entry.second.distance;
    }
    return largest;
}
