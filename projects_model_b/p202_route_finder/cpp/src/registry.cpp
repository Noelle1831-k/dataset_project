#include "common.hpp"
using namespace std;
using namespace engine;

const Road* Repository::find(const string& id) const {
    const auto found = roads_.find(id);
    return found == roads_.end() ? nullptr : &found->second;
}

bool Repository::insert(const Road& road) {
    if (roads_.count(road.id) != 0) return false;
    roads_[road.id] = road;
    reindex();
    return true;
}

bool Repository::remove(const string& id) {
    const auto found = roads_.find(id);
    if (found == roads_.end()) return false;
    roads_.erase(found);
    reindex();
    return true;
}

bool Repository::replace(const Road& road) {
    if (roads_.count(road.id) == 0) return false;
    roads_[road.id] = road;
    reindex();
    return true;
}

vector<Road> Repository::outgoing(const string& node) const {
    const auto found = outgoing_.find(node);
    return found == outgoing_.end() ? vector<Road>() : found->second;
}

vector<Road> Repository::all_roads() const {
    vector<Road> roads;
    for (const auto& entry : roads_) roads.push_back(entry.second);
    return roads;
}

i64 Repository::node_count() const {
    set<string> names;
    for (const auto& entry : roads_) {
        names.insert(entry.second.from);
        names.insert(entry.second.to);
    }
    return static_cast<i64>(names.size());
}

i64 Repository::size() const {
    return static_cast<i64>(roads_.size());
}

void Repository::reindex() {
    outgoing_.clear();
    for (const auto& entry : roads_) {
        outgoing_[entry.second.from].push_back(entry.second);
    }
    for (auto& entry : outgoing_) {
        sort(entry.second.begin(), entry.second.end(),
             [](const Road& a, const Road& b) { return a.id < b.id; });
    }
}
