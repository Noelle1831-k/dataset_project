#include "app.hpp"

// In-memory trip container, lookup index and derived status predicates.

void store_init(Store &store) {
    store.trips.clear();
    store.stack.clear();
}

int find_index(const Store &store, const std::string &tid) {
    int idx = 0;
    while (idx < static_cast<int>(store.trips.size())) {
        if (store.trips[idx].id == tid) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

Trip *get_trip(Store &store, const std::string &tid) {
    int idx = find_index(store, tid);
    if (idx < 0) {
        return NULL;
    }
    return &store.trips[idx];
}

void clone_trip(const Trip &src, Trip &dst) {
    dst = src;
}

bool add_trip(Store &store, const Trip &trip) {
    if (static_cast<int>(store.trips.size()) >= MAX_TRIPS) {
        return false;
    }
    store.trips.push_back(trip);
    return true;
}

bool remove_at(Store &store, int idx) {
    if (idx < 0 || idx >= static_cast<int>(store.trips.size())) {
        return false;
    }
    store.trips.erase(store.trips.begin() + idx);
    return true;
}

std::string status_of(const Trip &trip) {
    if (trip.end < TODAY) {
        return "PAST";
    }
    if (trip.start > TODAY) {
        return "FUTURE";
    }
    return "ACTIVE";
}

int duration_of(const Trip &trip) {
    return trip.end - trip.start + 1;
}

bool is_flagged(const Trip &trip) {
    if (trip.budget > FLAG_BUDGET) {
        return true;
    }
    if (trip.score < FLAG_SCORE) {
        return true;
    }
    if (trip.start > TODAY && trip.start - TODAY <= FLAG_HORIZON) {
        return true;
    }
    return false;
}
