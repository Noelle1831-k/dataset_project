#include "common.hpp"

using namespace std;
using namespace engine;

const Activity *Registry::find(const string &ident) const {
    auto position = items_.find(ident);
    if (position == items_.end()) {
        return nullptr;
    }
    return &position->second;
}

void Registry::insert(const Activity &activity) {
    items_[activity.ident] = activity;
}

Activity Registry::replaceMinutes(const string &ident, i64 minutes) {
    Activity updated = items_.at(ident);
    updated.minutes = minutes;
    items_[ident] = updated;
    return updated;
}

Activity Registry::remove(const string &ident) {
    Activity removed = items_.at(ident);
    items_.erase(ident);
    return removed;
}

vector<Activity> Registry::entries() const {
    vector<Activity> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

size_t Registry::activeCount() const {
    return items_.size();
}

i64 Registry::totalMinutes() const {
    i64 total = 0;
    for (const auto &entry : items_) {
        total += entry.second.minutes;
    }
    return total;
}

Registry::Snapshot Registry::snapshot() const {
    return entries();
}

void Registry::restore(const Snapshot &snapshot) {
    items_.clear();
    for (const Activity &activity : snapshot) {
        items_[activity.ident] = activity;
    }
}
