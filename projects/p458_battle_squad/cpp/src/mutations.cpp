#include "app.hpp"

bool recruit_unit(State &state, int uid, const std::string &role, int power, int armor, int hp,
                  Unit &created, std::string &error) {
    if (find_unit(state, uid) != nullptr) {
        error = "DUPLICATE";
        return false;
    }
    Unit unit(uid, role, power, armor, hp);
    if (!add_unit(state, unit)) {
        error = "CAPACITY";
        return false;
    }
    created = unit;
    return true;
}

bool dismiss_unit(State &state, int uid, Unit &snapshot, std::string &error) {
    Unit *unit = find_unit(state, uid);
    if (unit == nullptr) {
        error = "NO_UNIT";
        return false;
    }
    snapshot = *unit;
    remove_unit(state, uid, snapshot);
    return true;
}

bool deploy_unit(State &state, int uid, int &active, std::string &error) {
    Unit *unit = find_unit(state, uid);
    if (unit == nullptr) {
        error = "NO_UNIT";
        return false;
    }
    if (unit->deployed) {
        error = "ALREADY_DEPLOYED";
        return false;
    }
    if (deployed_count(state) >= SQUAD_CAP) {
        error = "SQUAD_FULL";
        return false;
    }
    unit->deployed = true;
    active = deployed_count(state);
    return true;
}
