#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::ROLES = {"eng", "sales", "support", "design"};

bool engine::dom_valid_role(const string &role) {
    return find(ROLES.begin(), ROLES.end(), role) != ROLES.end();
}

int engine::dom_clamp(i64 value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return static_cast<int>(value);
}

Employee engine::dom_make_employee(const string &ident,
                                   const string &role, int skill) {
    Employee employee;
    employee.ident = ident;
    employee.role = role;
    employee.skill = skill;
    employee.morale = 70;
    employee.load = 0;
    return employee;
}

i64 engine::dom_efficiency(const Employee &employee) {
    i64 raw = static_cast<i64>(employee.skill) * 60 +
              static_cast<i64>(employee.morale) * 40 -
              static_cast<i64>(employee.load) * 25;
    return dom_clamp(raw, 0, 10000);
}

string engine::dom_load_status(const Employee &employee) {
    if (employee.load >= 100) {
        return "OVERLOADED";
    }
    if (employee.load >= 80) {
        return "HIGH_LOAD";
    }
    return "ACTIVE";
}

string engine::dom_band_for(i64 efficiency) {
    if (efficiency >= 8000) {
        return "ELITE";
    }
    if (efficiency >= 6000) {
        return "STRONG";
    }
    if (efficiency >= 4000) {
        return "STEADY";
    }
    return "RISK";
}
