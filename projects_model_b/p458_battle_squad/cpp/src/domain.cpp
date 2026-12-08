#include "common.hpp"

using namespace std;
using namespace engine;

Role engine::dom_role_from_text(const string& text) {
    string role = text;
    transform(role.begin(), role.end(), role.begin(), ::tolower);
    if (role == "vanguard") {
        return Role::Vanguard;
    }
    if (role == "ranger") {
        return Role::Ranger;
    }
    if (role == "medic") {
        return Role::Medic;
    }
    lex_fail(Status::Value);
}

string engine::dom_role_name(Role role) {
    if (role == Role::Vanguard) {
        return "vanguard";
    }
    if (role == Role::Ranger) {
        return "ranger";
    }
    return "medic";
}

Unit engine::dom_build(const string& id, const string& name, Role role,
                       i64 power, i64 stamina, i64 cost) {
    Unit unit;
    unit.id = id;
    unit.name = name;
    unit.role = role;
    unit.power = power;
    unit.stamina = stamina;
    unit.cost = cost;
    unit.active = 1;
    return unit;
}

i64 engine::dom_adjusted_power(const Unit& unit) {
    if (unit.role == Role::Vanguard) {
        return unit.power * 11 / 10;
    }
    if (unit.role == Role::Ranger) {
        return unit.power * 12 / 10;
    }
    return unit.power * 9 / 10;
}

Unit engine::dom_with_stats(const Unit& unit, optional<i64> power,
                            optional<i64> stamina, optional<i64> cost) {
    Unit changed = unit;
    if (power.has_value()) {
        changed.power = power.value();
    }
    if (stamina.has_value()) {
        changed.stamina = stamina.value();
    }
    if (cost.has_value()) {
        changed.cost = cost.value();
    }
    return changed;
}

string engine::dom_unit_line(const Unit& unit) {
    return "UNIT id=" + unit.id + " name=" + unit.name +
           " role=" + dom_role_name(unit.role) + " power=" + to_string(unit.power) +
           " stamina=" + to_string(unit.stamina) + " cost=" + to_string(unit.cost) +
           " active=" + to_string(unit.active);
}
