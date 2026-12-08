#include "common.h"

const char *const DOM_RESERVE = "RESERVE";
const char *const DOM_DEPLOYED = "DEPLOYED";
const char *const DOM_DESTROYED = "DESTROYED";
const char *const DOM_NO_FRONT = "-";

static const char *const KIND_NAMES[4] = {
    "INFANTRY", "ARMOR", "ARTILLERY", "RECON"
};

static const int64_t KIND_BONUS[4] = {100, 160, 140, 80};
static const int64_t KIND_COST[4] = {5, 12, 9, 4};

static int kind_index(const char *kind) {
    for (int i = 0; i < 4; i++) {
        if (strcmp(KIND_NAMES[i], kind) == 0) {
            return i;
        }
    }
    return -1;
}

bool dom_valid_kind(const char *kind) {
    return kind_index(kind) >= 0;
}

bool dom_valid_status(const char *status) {
    return strcmp(status, DOM_RESERVE) == 0 ||
           strcmp(status, DOM_DEPLOYED) == 0 ||
           strcmp(status, DOM_DESTROYED) == 0;
}

int64_t dom_kind_bonus(const char *kind) {
    int idx = kind_index(kind);
    return idx < 0 ? 0 : KIND_BONUS[idx];
}

int64_t dom_move_cost(const char *kind) {
    int idx = kind_index(kind);
    return idx < 0 ? 0 : KIND_COST[idx];
}

int64_t dom_power(const Unit *unit) {
    return (unit->strength * 3 + unit->supply * 2 +
            dom_kind_bonus(unit->kind)) / 5;
}

Unit dom_build(const char *uid, const char *kind, int64_t strength,
               int64_t supply) {
    Unit unit;
    memset(&unit, 0, sizeof unit);
    snprintf(unit.uid, sizeof unit.uid, "%s", uid);
    snprintf(unit.kind, sizeof unit.kind, "%s", kind);
    snprintf(unit.front, sizeof unit.front, "%s", DOM_NO_FRONT);
    snprintf(unit.status, sizeof unit.status, "%s", DOM_RESERVE);
    if (strength < 0) {
        strength = 0;
    }
    if (strength > WF_MAX_STAT) {
        strength = WF_MAX_STAT;
    }
    if (supply < 0) {
        supply = 0;
    }
    if (supply > WF_MAX_STAT) {
        supply = WF_MAX_STAT;
    }
    unit.strength = strength;
    unit.supply = supply;
    return unit;
}

bool dom_is_live(const Unit *unit) {
    return strcmp(unit->status, DOM_DESTROYED) != 0;
}

void dom_damage(Unit *unit, int64_t damage, int64_t drain) {
    unit->strength = damage > unit->strength ? 0 : unit->strength - damage;
    unit->supply = drain > unit->supply ? 0 : unit->supply - drain;
    if (unit->strength == 0) {
        snprintf(unit->status, sizeof unit->status, "%s", DOM_DESTROYED);
        snprintf(unit->front, sizeof unit->front, "%s", DOM_NO_FRONT);
        unit->supply = 0;
    }
}
