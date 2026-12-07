#include "common.hpp"

namespace engine {

using namespace std;

Experience *Registry::add(const Experience &exp) {
    auto found = items_.find(exp.ident);
    if (found != items_.end()) {
        found->second = exp;
        return &found->second;
    }
    auto result = items_.emplace(exp.ident, exp);
    return &result.first->second;
}

Experience *Registry::get(const string &ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::has(const string &ident) const {
    return items_.find(ident) != items_.end();
}

bool Registry::remove(const string &ident) {
    return items_.erase(ident) > 0;
}

vector<Experience> Registry::entries() const {
    vector<Experience> out;
    out.reserve(items_.size());
    for (const auto &item : items_) {
        out.push_back(item.second);
    }
    return out;
}

size_t Registry::size() const {
    return items_.size();
}

i64 Registry::total_slots() const {
    i64 total = 0;
    for (const auto &item : items_) {
        total += item.second.slots;
    }
    return total;
}

i64 Registry::total_cost() const {
    i64 total = 0;
    for (const auto &item : items_) {
        total += item.second.cost;
    }
    return total;
}

i64 Registry::total_revenue() const {
    i64 total = 0;
    for (const auto &item : items_) {
        total += item.second.revenue;
    }
    return total;
}

}  // namespace engine
