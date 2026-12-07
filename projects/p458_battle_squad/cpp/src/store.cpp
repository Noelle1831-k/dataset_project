#include "app.hpp"

Unit::Unit() : uid(0), role(""), power(0), armor(0), hp(0), deployed(false) {
}

Unit::Unit(int id, const std::string &kind, int atk, int def, int life)
    : uid(id), role(kind), power(atk), armor(def), hp(life), deployed(false) {
}

State create_state() {
    State state;
    return state;
}

void clear_state(State &state) {
    state.units.clear();
}

Unit *find_unit(State &state, int uid) {
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        if (state.units[i].uid == uid) {
            return &state.units[i];
        }
    }
    return nullptr;
}

bool add_unit(State &state, const Unit &unit) {
    if ((int)state.units.size() >= ROSTER_CAP) {
        return false;
    }
    state.units.push_back(unit);
    return true;
}

bool remove_unit(State &state, int uid, Unit &removed) {
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        if (state.units[i].uid == uid) {
            removed = state.units[i];
            state.units.erase(state.units.begin() + i);
            return true;
        }
    }
    return false;
}

Unit *restore_unit(State &state, const Unit &unit) {
    state.units.push_back(unit);
    return &state.units.back();
}

int deployed_count(const State &state) {
    int count = 0;
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        if (state.units[i].deployed) {
            count += 1;
        }
    }
    return count;
}
