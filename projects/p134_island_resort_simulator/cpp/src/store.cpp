#include "app.hpp"

State make_state(long long capital) {
    State state;
    state.initialized = true;
    state.capital = capital;
    state.day = 0;
    state.revenue_total = 0;
    state.upkeep_total = 0;
    state.happy_total = 0;
    state.stayed_total = 0;
    return state;
}

int find_facility(const State &state, long long fid) {
    for (std::size_t i = 0; i < state.facilities.size(); ++i) {
        if (state.facilities[i].fid == fid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int find_guest(const State &state, long long gid) {
    for (std::size_t i = 0; i < state.guests.size(); ++i) {
        if (state.guests[i].gid == gid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

long long total_capacity(const State &state) {
    long long total = 0;
    for (const Facility &item : state.facilities) {
        total += item.capacity;
    }
    return total;
}

long long total_appeal(const State &state) {
    long long total = 0;
    for (const Facility &item : state.facilities) {
        total += item.appeal;
    }
    return total;
}

long long total_upkeep(const State &state) {
    long long total = 0;
    for (const Facility &item : state.facilities) {
        total += item.upkeep;
    }
    return total;
}

int active_count(const State &state) {
    int count = 0;
    for (const Guest &guest : state.guests) {
        if (guest.active) {
            ++count;
        }
    }
    return count;
}

long long occupied_party(const State &state) {
    long long total = 0;
    for (const Guest &guest : state.guests) {
        if (guest.active) {
            total += guest.party;
        }
    }
    return total;
}

bool type_exists(const State &state, const std::string &kind) {
    for (const Facility &item : state.facilities) {
        if (item.kind == kind) {
            return true;
        }
    }
    return false;
}
