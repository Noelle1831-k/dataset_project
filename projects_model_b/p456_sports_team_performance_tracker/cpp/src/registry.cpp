#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {

bool pointer_name_less(const Team* left, const Team* right) {
    return left->name < right->name;
}

}  // namespace

namespace engine {

void Registry::add(const Team& team) {
    teams_[team.name] = team;
}

bool Registry::remove(const string& name) {
    return teams_.erase(name) > 0;
}

Team* Registry::get(const string& name) {
    const auto found = teams_.find(name);
    return found == teams_.end() ? nullptr : &found->second;
}

const Team* Registry::get(const string& name) const {
    const auto found = teams_.find(name);
    return found == teams_.end() ? nullptr : &found->second;
}

bool Registry::has(const string& name) const {
    return teams_.find(name) != teams_.end();
}

size_t Registry::size() const {
    return teams_.size();
}

vector<Team*> Registry::all() {
    vector<Team*> result;
    result.reserve(teams_.size());
    for (auto& item : teams_) {
        result.push_back(&item.second);
    }
    sort(result.begin(), result.end(), pointer_name_less);
    return result;
}

vector<const Team*> Registry::all() const {
    vector<const Team*> result;
    result.reserve(teams_.size());
    for (const auto& item : teams_) {
        result.push_back(&item.second);
    }
    sort(result.begin(), result.end(), pointer_name_less);
    return result;
}

i64 Registry::point_total() const {
    i64 total = 0;
    for (const auto& item : teams_) {
        total += item.second.points;
    }
    return total;
}

}  // namespace engine
