#include "app.hpp"
#include <algorithm>

Metrics metrics_for(const std::string &kind, int size) {
    if (kind == "HOTEL") {
        return {700 + 200LL * size, 40 + 10LL * size, 4LL * size, 5LL * size};
    }
    if (kind == "RESTAURANT") {
        return {500 + 150LL * size, 30 + 8LL * size, 3LL * size, 4LL * size};
    }
    if (kind == "WATER") {
        return {600 + 180LL * size, 35 + 9LL * size, 2LL * size, 6LL * size};
    }
    return {650 + 220LL * size, 45 + 11LL * size, 2LL * size, 7LL * size};
}

long long satisfaction(const State &state, const Guest &guest, long long cap, long long appeal, long long occupied) {
    long long value = 40 + std::min(30LL, appeal / 10);
    if (guest.pref == "ANY") {
        value += 10;
    } else if (type_exists(state, guest.pref)) {
        value += 20;
    } else {
        value -= 15;
    }
    if (occupied > cap) {
        value -= (occupied - cap) * 3;
    }
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}

void distribute(State &state, const Guest &guest, long long amount) {
    std::vector<Facility *> candidates;
    for (Facility &facility : state.facilities) {
        if (guest.pref == "ANY" || facility.kind == guest.pref) {
            candidates.push_back(&facility);
        }
    }
    if (candidates.empty()) {
        return;
    }
    long long denom = 0;
    for (Facility *facility : candidates) {
        denom += facility->appeal;
    }
    if (denom <= 0) {
        return;
    }
    long long left = amount;
    Facility *target = candidates[0];
    for (Facility *facility : candidates) {
        long long share = amount * facility->appeal / denom;
        facility->income += share;
        left -= share;
        if (facility->fid < target->fid) {
            target = facility;
        }
    }
    target->income += left;
}

long long average(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

long long fac_score(const Facility &facility) {
    return facility.income * 100 + facility.appeal * 10 + facility.capacity;
}
