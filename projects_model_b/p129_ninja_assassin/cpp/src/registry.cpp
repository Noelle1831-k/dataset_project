#include "common.hpp"
using namespace std;
using namespace engine;

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

bool Registry::has(const string& id) const {
    return items_.count(id) != 0;
}

const Target* Registry::get(const string& id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::put(const Target& target) {
    items_[target.id] = target;
}

void Registry::add(const Target& target) {
    items_[target.id] = target;
    registered_total_ += 1;
}

Target Registry::remove(const string& id, bool& found) {
    auto item = items_.find(id);
    if (item == items_.end()) {
        found = false;
        return Target{};
    }
    found = true;
    Target removed = item->second;
    items_.erase(item);
    return removed;
}

vector<Target> Registry::all() const {
    vector<Target> rows;
    rows.reserve(items_.size());
    for (const auto& item : items_) rows.push_back(item.second);
    return rows;
}

unordered_map<string, Target> Registry::snapshot() const {
    return items_;
}
