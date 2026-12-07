#include "common.hpp"
using namespace std;
using namespace engine;

const Trip *Registry::get(const string &tripId) const {
    auto found = items_.find(tripId);
    return found == items_.end() ? nullptr : &found->second;
}

Status Registry::add(const Trip &trip) {
    if (items_.find(trip.id) != items_.end()) return Status::Exists;
    items_.emplace(trip.id, trip);
    return Status::Ok;
}

optional<Trip> Registry::remove(const string &tripId) {
    auto found = items_.find(tripId);
    if (found == items_.end()) return nullopt;
    optional<Trip> removed = found->second;
    items_.erase(found);
    return removed;
}

void Registry::replace(const Trip &trip) {
    items_[trip.id] = trip;
}

void Registry::restore(const string &tripId, const optional<Trip> &snapshot) {
    if (snapshot.has_value()) items_[tripId] = *snapshot;
    else items_.erase(tripId);
}

vector<Trip> Registry::all() const {
    vector<string> ids;
    for (const auto &entry : items_) ids.push_back(entry.first);
    sort(ids.begin(), ids.end());
    vector<Trip> result;
    for (const string &id : ids) result.push_back(items_.at(id));
    return result;
}

size_t Registry::count() const {
    return items_.size();
}

Counters Registry::counters() const {
    Counters totals;
    totals.count = static_cast<i64>(items_.size());
    for (const auto &entry : items_) {
        totals.totalDays += entry.second.days;
        totals.totalCost += entry.second.cost;
    }
    return totals;
}
