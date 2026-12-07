#include "common.hpp"

using namespace std;
using namespace engine;

bool RouteRegistry::has(const string &rid) const {
    return items_.find(rid) != items_.end();
}

const Route *RouteRegistry::get(const string &rid) const {
    auto found = items_.find(rid);
    return found == items_.end() ? nullptr : &found->second;
}

void RouteRegistry::put(const Route &route) {
    if (items_.find(route.rid) == items_.end()) {
        order_.push_back(route.rid);
    }
    items_[route.rid] = route;
}

bool RouteRegistry::remove(const string &rid) {
    auto found = items_.find(rid);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    auto position = find(order_.begin(), order_.end(), rid);
    if (position != order_.end()) {
        order_.erase(position);
    }
    return true;
}

vector<Route> RouteRegistry::routes() const {
    vector<Route> live;
    for (const string &rid : order_) {
        auto found = items_.find(rid);
        if (found != items_.end()) {
            live.push_back(found->second);
        }
    }
    return live;
}

size_t RouteRegistry::count() const {
    return items_.size();
}

map<string, i64> RouteRegistry::mode_counts() const {
    map<string, i64> counts{{"WALK", 0}, {"BUS", 0}, {"CAR", 0}};
    for (const auto &entry : items_) {
        counts[entry.second.mode] += 1;
    }
    return counts;
}
