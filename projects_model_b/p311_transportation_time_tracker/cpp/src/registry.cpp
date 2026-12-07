#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::put(const Trip &trip) {
    trips_[trip.tid] = trip;
}

Trip *Registry::find(const string &tid) {
    auto it = trips_.find(tid);
    return it == trips_.end() ? nullptr : &it->second;
}

const Trip *Registry::find(const string &tid) const {
    auto it = trips_.find(tid);
    return it == trips_.end() ? nullptr : &it->second;
}

bool Registry::erase(const string &tid) {
    return trips_.erase(tid) > 0;
}

vector<Trip> Registry::allTrips() const {
    vector<Trip> rows;
    rows.reserve(trips_.size());
    for (const auto &entry : trips_) {
        rows.push_back(entry.second);
    }
    return rows;
}

size_t Registry::size() const {
    return trips_.size();
}

size_t Registry::countStatus(int status) const {
    size_t total = 0;
    for (const auto &entry : trips_) {
        if (entry.second.status == status) {
            ++total;
        }
    }
    return total;
}

vector<size_t> Registry::statusCounts() const {
    return {countStatus(0), countStatus(1), countStatus(2)};
}

map<string, size_t> Registry::modeCounts() const {
    map<string, size_t> histogram;
    for (const auto &entry : trips_) {
        ++histogram[entry.second.mode];
    }
    return histogram;
}
