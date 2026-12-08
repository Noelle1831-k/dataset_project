#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Gradient &gradient) {
    if (items_.count(gradient.id) > 0) {
        return false;
    }
    items_.insert(std::make_pair(gradient.id, gradient));
    return true;
}

Gradient *Registry::get(const string &gid) {
    unordered_map<string, Gradient>::iterator it = items_.find(gid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Gradient *Registry::get(const string &gid) const {
    unordered_map<string, Gradient>::const_iterator it = items_.find(gid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::remove(const string &gid) {
    return items_.erase(gid) > 0;
}

vector<Gradient> Registry::all() const {
    vector<Gradient> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Gradient &left, const Gradient &right) {
        return left.id < right.id;
    });
    return rows;
}

size_t Registry::count() const {
    return items_.size();
}

i64 Registry::stopTotal() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += static_cast<i64>(entry.second.stops.size());
    }
    return total;
}

}  // namespace engine
