#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Road &road) {
    if (roads_.count(road.id)) throw runtime_error("EXISTS");
    roads_[road.id] = road;
}

Road &Registry::get(const string &id) {
    auto found = roads_.find(id);
    if (found == roads_.end()) throw runtime_error("NOT_FOUND");
    return found->second;
}

void Registry::remove(const string &id) {
    if (roads_.erase(id) == 0) throw runtime_error("NOT_FOUND");
}

vector<Road> Registry::ordered() const {
    vector<string> keys;
    keys.reserve(roads_.size());
    for (const auto &entry : roads_) keys.push_back(entry.first);
    sort(keys.begin(), keys.end());
    vector<Road> rows;
    rows.reserve(keys.size());
    for (const string &key : keys) rows.push_back(roads_.at(key));
    return rows;
}

map<string, Road> Registry::snapshot() const {
    map<string, Road> state;
    for (const auto &entry : roads_) state[entry.first] = entry.second;
    return state;
}

void Registry::restore(const map<string, Road> &state) {
    roads_.clear();
    for (const auto &entry : state) roads_[entry.first] = entry.second;
}

Counts Registry::counts() const {
    Counts result;
    result.total = static_cast<i64>(roads_.size());
    for (const auto &entry : roads_) {
        if (entry.second.closed) result.closed += 1;
    }
    result.open = result.total - result.closed;
    return result;
}
