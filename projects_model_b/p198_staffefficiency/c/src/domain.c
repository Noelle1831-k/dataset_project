#include "common.h"

static const char *ROLES[] = {"eng", "sales", "support", "design"};

bool dom_valid_role(const char *role) {
    size_t index;
    for (index = 0; index < sizeof(ROLES) / sizeof(ROLES[0]); ++index) {
        if (strcmp(role, ROLES[index]) == 0) {
            return true;
        }
    }
    return false;
}

int dom_clamp(int64_t value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return (int)value;
}

void dom_make_employee(Employee *employee, const char *ident,
                       const char *role, int skill) {
    snprintf(employee->ident, sizeof(employee->ident), "%s", ident);
    snprintf(employee->role, sizeof(employee->role), "%s", role);
    employee->skill = skill;
    employee->morale = 70;
    employee->load = 0;
}

int64_t dom_efficiency(const Employee *employee) {
    int64_t raw = (int64_t)employee->skill * 60 +
                  (int64_t)employee->morale * 40 -
                  (int64_t)employee->load * 25;
    return dom_clamp(raw, 0, 10000);
}

const char *dom_load_status(const Employee *employee) {
    if (employee->load >= 100) {
        return "OVERLOADED";
    }
    if (employee->load >= 80) {
        return "HIGH_LOAD";
    }
    return "ACTIVE";
}

const char *dom_band_for(int64_t efficiency) {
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
