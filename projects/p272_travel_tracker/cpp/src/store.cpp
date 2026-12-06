#include "app.hpp"

static bool tripBefore(const Trip &left, const Trip &right) {
    if (left.year != right.year) {
        return left.year < right.year;
    }
    return left.id < right.id;
}

int Store::size() const {
    return static_cast<int>(trips.size());
}

bool Store::has(const string &id) const {
    return trips.find(id) != trips.end();
}

Trip *Store::get(const string &id) {
    map<string, Trip>::iterator it = trips.find(id);
    if (it == trips.end()) {
        return nullptr;
    }
    return &(it->second);
}

void Store::add(const Trip &trip) {
    trips[trip.id] = trip;
}

void Store::put(const Trip &trip) {
    trips[trip.id] = trip;
}

bool Store::remove(const string &id) {
    map<string, Trip>::iterator it = trips.find(id);
    if (it == trips.end()) {
        return false;
    }
    trips.erase(it);
    return true;
}

vector<string> Store::ids() const {
    vector<string> keys;
    map<string, Trip>::const_iterator it = trips.begin();
    while (it != trips.end()) {
        keys.push_back(it->first);
        it++;
    }
    return keys;
}

vector<Trip> Store::ordered() const {
    vector<Trip> result;
    map<string, Trip>::const_iterator it = trips.begin();
    while (it != trips.end()) {
        result.push_back(it->second);
        it++;
    }
    for (size_t i = 1; i < result.size(); i += 1) {
        Trip probe = result[i];
        size_t j = i;
        while (j > 0 && tripBefore(probe, result[j - 1])) {
            result[j] = result[j - 1];
            j -= 1;
        }
        result[j] = probe;
    }
    return result;
}
