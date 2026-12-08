#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Threat &item) {
    return items_.emplace(item.id, item).second;
}

void Registry::replace(const Threat &item) {
    items_[item.id] = item;
}

bool Registry::remove(const string &id) {
    return items_.erase(id) > 0;
}

Threat *Registry::find(const string &id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

const Threat *Registry::find(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

vector<Threat> Registry::all() const {
    vector<Threat> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) result.push_back(entry.second);
    sort(result.begin(), result.end(),
         [](const Threat &left, const Threat &right) {
             return left.id < right.id;
         });
    return result;
}

size_t Registry::size() const {
    return items_.size();
}

void Registry::counts(size_t &total, size_t &active,
                      size_t &quarantined) const {
    total = items_.size();
    active = 0;
    for (const auto &entry : items_) {
        if (!entry.second.quarantined) ++active;
    }
    quarantined = total - active;
}
