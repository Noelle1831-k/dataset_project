#include "common.h"

static int64_t dom_role_base(const char *role) {
    if (strcmp(role, "FIGHTER") == 0) return 100;
    if (strcmp(role, "INTERCEPTOR") == 0) return 90;
    return 70;
}

static int64_t dom_role_defense(const char *role) {
    if (strcmp(role, "FIGHTER") == 0) return 2;
    if (strcmp(role, "INTERCEPTOR") == 0) return 3;
    return 1;
}

StatusCode dom_build_unit(const char *ident, const char *role, int64_t hp,
    int64_t fuel, int64_t ammo, Unit *out) {
    if (hp < 1 || hp > 120 || fuel < 0 || fuel > 100 || ammo < 0 || ammo > 40) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->ident, ident);
    strcpy(out->role, role);
    strcpy(out->status, hp <= 30 ? "DAMAGED" : "ACTIVE");
    out->hp = hp;
    out->fuel = fuel;
    out->ammo = ammo;
    return ST_OK;
}

void dom_refresh(Unit *unit) {
    if (unit->hp <= 0) {
        unit->hp = 0;
        strcpy(unit->status, "DOWN");
    } else if (unit->hp <= 30) {
        strcpy(unit->status, "DAMAGED");
    } else {
        strcpy(unit->status, "ACTIVE");
    }
}

int64_t dom_engage(Unit *unit, int64_t threat) {
    unit->fuel -= threat;
    unit->ammo -= 2;
    int64_t damage = 4 * threat - dom_role_defense(unit->role);
    unit->hp -= damage < 1 ? 1 : damage;
    dom_refresh(unit);
    int64_t gain = dom_role_base(unit->role) + 25 * threat + 2 * (unit->hp / 10);
    unit->score += gain;
    unit->sorties += 1;
    return gain;
}

void dom_supply(Unit *unit, int64_t fuel, int64_t ammo) {
    int64_t next_fuel = unit->fuel + fuel;
    int64_t next_ammo = unit->ammo + ammo;
    unit->fuel = next_fuel > 100 ? 100 : next_fuel;
    unit->ammo = next_ammo > 40 ? 40 : next_ammo;
}
