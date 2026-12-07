#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Registry::add(const Element &element) {
    items_[element.eid] = element;
}

const Element *Registry::get(const string &eid) const {
    auto it = items_.find(eid);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::contains(const string &eid) const {
    return items_.count(eid) != 0;
}

void Registry::remove(const string &eid) {
    items_.erase(eid);
}

size_t Registry::count() const {
    return items_.size();
}

vector<Element> Registry::all() const {
    vector<Element> result;
    for (const auto &entry : items_) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Element &left, const Element &right) {
        return left.eid < right.eid;
    });
    return result;
}

State Registry::state() const {
    return State(items_.begin(), items_.end());
}

void Registry::restore(const State &state) {
    items_ = state;
}

i64 Registry::total_area() const {
    i64 total = 0;
    for (const auto &entry : items_) total += entry.second.area();
    return total;
}

pair<i64, i64> Registry::bounds() const {
    if (items_.empty()) return {0, 0};
    i64 min_x = 1000;
    i64 min_y = 1000;
    i64 max_x = 0;
    i64 max_y = 0;
    for (const auto &entry : items_) {
        min_x = min(min_x, entry.second.x);
        min_y = min(min_y, entry.second.y);
        max_x = max(max_x, entry.second.right());
        max_y = max(max_y, entry.second.bottom());
    }
    return {max_x - min_x, max_y - min_y};
}

} // namespace engine
