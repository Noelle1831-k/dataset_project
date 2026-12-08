#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string &id) const {
    return items_.count(id) != 0;
}

void Registry::add(const Trip &trip) {
    if (items_.count(trip.id)) {
        fail("ERR DUP_ID");
    }
    items_[trip.id] = trip;
}

Trip Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) {
        fail("ERR NOT_FOUND");
    }
    return found->second;
}

void Registry::replace(const Trip &trip) {
    if (!items_.count(trip.id)) {
        fail("ERR NOT_FOUND");
    }
    items_[trip.id] = trip;
}

void Registry::remove(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        fail("ERR NOT_FOUND");
    }
    items_.erase(found);
}

vector<Trip> Registry::all_trips() const {
    vector<Trip> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

size_t Registry::size() const {
    return items_.size();
}

vector<Trip> Registry::snapshot() const {
    return all_trips();
}

void Registry::restore(const vector<Trip> &trips) {
    items_.clear();
    for (const Trip &trip : trips) {
        items_[trip.id] = trip;
    }
}

map<string, i64> Registry::mode_counts() const {
    map<string, i64> counts;
    for (const string &mode : modes()) {
        counts[mode] = 0;
    }
    for (const auto &entry : items_) {
        counts[entry.second.mode] += 1;
    }
    return counts;
}
