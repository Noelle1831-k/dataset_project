#include "common.hpp"
using namespace std;
using namespace engine;
void Registry::add(const Route &route) {
    if (routes_.count(route.id) != 0) throw Error("ERR_EXISTS");
    routes_[route.id] = route;
    ++added_;
}
Route Registry::get(const string &id) const {
    auto found = routes_.find(id);
    if (found == routes_.end()) throw Error("ERR_NOT_FOUND");
    return found->second;
}
void Registry::replace(const Route &route) {
    auto found = routes_.find(route.id);
    if (found == routes_.end()) throw Error("ERR_NOT_FOUND");
    found->second = route;
}
void Registry::remove(const string &id) {
    auto found = routes_.find(id);
    if (found == routes_.end()) throw Error("ERR_NOT_FOUND");
    routes_.erase(found);
    ++removed_;
}
int Registry::count() const { return static_cast<int>(routes_.size()); }
vector<Route> Registry::all() const {
    vector<Route> values;
    for (const auto &entry : routes_) values.push_back(entry.second);
    sort(values.begin(), values.end(), [](const Route &left, const Route &right) {
        return left.id < right.id;
    });
    return values;
}
unordered_map<string, Route> Registry::snapshot() const { return routes_; }
void Registry::restore(const unordered_map<string, Route> &snapshot) { routes_ = snapshot; }
map<string, int> Registry::modeCounts() const {
    map<string, int> counts;
    for (const string &mode : MODES) counts[mode] = 0;
    for (const auto &entry : routes_) counts[entry.second.mode] += 1;
    return counts;
}
