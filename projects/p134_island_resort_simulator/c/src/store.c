#include "app.h"

void state_reset(State *state, long long capital) {
    memset(state, 0, sizeof(*state));
    state->initialized = true;
    state->capital = capital;
}

int find_facility(const State *state, long long fid) {
    for (int i = 0; i < state->nfac; i += 1) {
        if (state->facilities[i].fid == fid) {
            return i;
        }
    }
    return -1;
}

int find_guest(const State *state, long long gid) {
    for (int i = 0; i < state->nguest; i += 1) {
        if (state->guests[i].gid == gid) {
            return i;
        }
    }
    return -1;
}

long long total_capacity(const State *state) {
    long long total = 0;
    for (int i = 0; i < state->nfac; i += 1) {
        total += state->facilities[i].capacity;
    }
    return total;
}

long long total_appeal(const State *state) {
    long long total = 0;
    for (int i = 0; i < state->nfac; i += 1) {
        total += state->facilities[i].appeal;
    }
    return total;
}

long long total_upkeep(const State *state) {
    long long total = 0;
    for (int i = 0; i < state->nfac; i += 1) {
        total += state->facilities[i].upkeep;
    }
    return total;
}

int active_count(const State *state) {
    int count = 0;
    for (int i = 0; i < state->nguest; i += 1) {
        if (state->guests[i].active) {
            count += 1;
        }
    }
    return count;
}

long long occupied_party(const State *state) {
    long long total = 0;
    for (int i = 0; i < state->nguest; i += 1) {
        if (state->guests[i].active) {
            total += state->guests[i].party;
        }
    }
    return total;
}

bool type_exists(const State *state, int kind) {
    for (int i = 0; i < state->nfac; i += 1) {
        if (state->facilities[i].kind == kind) {
            return true;
        }
    }
    return false;
}

void store_facility(State *state, const Facility *item) {
    state->facilities[state->nfac] = *item;
    state->nfac += 1;
}

void store_guest(State *state, const Guest *item) {
    state->guests[state->nguest] = *item;
    state->nguest += 1;
}
