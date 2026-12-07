#include "common.h"

int64_t dom_role_bonus(const char *role) {
    if (strcmp(role, "ASSAULT") == 0) {
        return 25;
    }
    if (strcmp(role, "RECON") == 0) {
        return 20;
    }
    return 30;
}

bool dom_make_unit(Unit *unit, const char *eid, const char *role,
                   int64_t hp, int64_t atk) {
    if (strcmp(role, "ASSAULT") != 0 && strcmp(role, "RECON") != 0 &&
        strcmp(role, "SUPPORT") != 0) {
        return false;
    }
    if (hp < 1 || hp > 1000 || atk < 1 || atk > 500) {
        return false;
    }
    memset(unit, 0, sizeof(*unit));
    strncpy(unit->eid, eid, ID_MAX);
    unit->eid[ID_MAX] = '\0';
    strncpy(unit->role, role, sizeof(unit->role) - 1);
    unit->hp = hp;
    unit->atk = atk;
    unit->kills = 0;
    unit->status = 0;
    return true;
}

int64_t dom_score(const Unit *unit) {
    return unit->hp * 2 + unit->atk * 3 + dom_role_bonus(unit->role) +
           unit->kills * 10;
}

void dom_apply_damage(Unit *unit, int64_t damage) {
    unit->hp = unit->hp > damage ? unit->hp - damage : 0;
    if (unit->hp == 0) {
        unit->status = 1;
    }
}

const char *dom_status_name(const Unit *unit) {
    return unit->status == 0 ? "ACTIVE" : "KIA";
}
