#include "common.h"

int dom_role_from_text(const char *text) {
    if (strcmp(text, "vanguard") == 0) {
        return 0;
    }
    if (strcmp(text, "ranger") == 0) {
        return 1;
    }
    if (strcmp(text, "medic") == 0) {
        return 2;
    }
    return -1;
}

const char *dom_role_name(int role) {
    if (role == 0) {
        return "vanguard";
    }
    if (role == 1) {
        return "ranger";
    }
    return "medic";
}

void dom_build(Unit *out, const char *id, const char *name, int role,
               int64_t power, int64_t stamina, int64_t cost) {
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->name, sizeof(out->name), "%s", name);
    out->role = role;
    out->power = power;
    out->stamina = stamina;
    out->cost = cost;
    out->active = 1;
}

int64_t dom_adjusted_power(const Unit *unit) {
    if (unit->role == 0) {
        return unit->power * 11 / 10;
    }
    if (unit->role == 1) {
        return unit->power * 12 / 10;
    }
    return unit->power * 9 / 10;
}

void dom_with_stats(Unit *unit, int has_power, int64_t power,
                    int has_stamina, int64_t stamina, int has_cost, int64_t cost) {
    if (has_power) {
        unit->power = power;
    }
    if (has_stamina) {
        unit->stamina = stamina;
    }
    if (has_cost) {
        unit->cost = cost;
    }
}

void dom_line(const Unit *unit, char *out, size_t capacity) {
    snprintf(out, capacity,
             "UNIT id=%s name=%s role=%s power=%" PRId64 " stamina=%" PRId64
             " cost=%" PRId64 " active=%d",
             unit->id, unit->name, dom_role_name(unit->role), unit->power,
             unit->stamina, unit->cost, unit->active);
}
