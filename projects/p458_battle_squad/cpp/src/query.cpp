#include "app.hpp"

void filtered_units(State &state, const std::string &role, bool use_role, int min_power,
                    std::vector<Unit *> &result) {
    result.clear();
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        Unit &unit = state.units[i];
        if (use_role && unit.role != role) {
            continue;
        }
        if (unit.power < min_power) {
            continue;
        }
        result.push_back(&unit);
    }
}

std::vector<Unit *> deployed_units(State &state) {
    std::vector<Unit *> result;
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        if (state.units[i].deployed) {
            result.push_back(&state.units[i]);
        }
    }
    return result;
}

int count_role(State &state, const std::string &role) {
    int total = 0;
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        if (state.units[i].role == role) {
            total += 1;
        }
    }
    return total;
}
