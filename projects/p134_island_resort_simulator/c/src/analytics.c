#include "app.h"

Metrics metrics_for(int kind, int size) {
    Metrics metric;
    if (kind == KIND_HOTEL) {
        metric.cost = 700 + 200LL * size;
        metric.upkeep = 40 + 10LL * size;
        metric.capacity = 4LL * size;
        metric.appeal = 5LL * size;
    } else if (kind == KIND_RESTAURANT) {
        metric.cost = 500 + 150LL * size;
        metric.upkeep = 30 + 8LL * size;
        metric.capacity = 3LL * size;
        metric.appeal = 4LL * size;
    } else if (kind == KIND_WATER) {
        metric.cost = 600 + 180LL * size;
        metric.upkeep = 35 + 9LL * size;
        metric.capacity = 2LL * size;
        metric.appeal = 6LL * size;
    } else {
        metric.cost = 650 + 220LL * size;
        metric.upkeep = 45 + 11LL * size;
        metric.capacity = 2LL * size;
        metric.appeal = 7LL * size;
    }
    return metric;
}

long long satisfaction(const State *state, const Guest *guest, long long cap, long long appeal, long long occupied) {
    long long value = 40 + (appeal / 10 < 30 ? appeal / 10 : 30);
    if (guest->pref == PREF_ANY) {
        value += 10;
    } else if (type_exists(state, guest->pref)) {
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

void distribute(State *state, const Guest *guest, long long amount) {
    int candidates[MAX_FACILITIES];
    int candidate_count = 0;
    long long denom = 0;
    for (int i = 0; i < state->nfac; i += 1) {
        if (guest->pref == PREF_ANY || state->facilities[i].kind == guest->pref) {
            candidates[candidate_count] = i;
            candidate_count += 1;
            denom += state->facilities[i].appeal;
        }
    }
    if (candidate_count == 0 || denom <= 0) {
        return;
    }
    int target = candidates[0];
    long long left = amount;
    for (int j = 0; j < candidate_count; j += 1) {
        int idx = candidates[j];
        Facility *facility = &state->facilities[idx];
        long long share = amount * facility->appeal / denom;
        facility->income += share;
        left -= share;
        if (facility->fid < state->facilities[target].fid) {
            target = idx;
        }
    }
    state->facilities[target].income += left;
}

long long average(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

long long fac_score(const Facility *facility) {
    return facility->income * 100 + facility->appeal * 10 + facility->capacity;
}
