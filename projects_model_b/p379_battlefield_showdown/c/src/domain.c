#include "common.h"

const char *dom_team_name(Team team) {
    if (team == TEAM_ALPHA) {
        return "ALPHA";
    }
    if (team == TEAM_BETA) {
        return "BETA";
    }
    return "NONE";
}

const char *dom_weapon_name(Weapon weapon) {
    switch (weapon) {
        case WEAPON_RIFLE: return "RIFLE";
        case WEAPON_SMG: return "SMG";
        case WEAPON_SNIPER: return "SNIPER";
        case WEAPON_SHOTGUN: return "SHOTGUN";
        default: return "-";
    }
}

const char *dom_tactic_name(Tactic tactic) {
    switch (tactic) {
        case TACTIC_ASSAULT: return "ASSAULT";
        case TACTIC_COVER: return "COVER";
        case TACTIC_FLANK: return "FLANK";
        default: return "-";
    }
}

const char *dom_status_name(UnitStatus status) {
    return status == UNIT_ACTIVE ? "ACTIVE" : "DOWN";
}

bool dom_team_from(const char *text, Team *team) {
    if (strcmp(text, "ALPHA") == 0) {
        *team = TEAM_ALPHA;
    } else if (strcmp(text, "BETA") == 0) {
        *team = TEAM_BETA;
    } else {
        return false;
    }
    return true;
}

bool dom_weapon_from(const char *text, Weapon *weapon) {
    if (strcmp(text, "RIFLE") == 0) {
        *weapon = WEAPON_RIFLE;
    } else if (strcmp(text, "SMG") == 0) {
        *weapon = WEAPON_SMG;
    } else if (strcmp(text, "SNIPER") == 0) {
        *weapon = WEAPON_SNIPER;
    } else if (strcmp(text, "SHOTGUN") == 0) {
        *weapon = WEAPON_SHOTGUN;
    } else {
        return false;
    }
    return true;
}

bool dom_tactic_from(const char *text, Tactic *tactic) {
    if (strcmp(text, "ASSAULT") == 0) {
        *tactic = TACTIC_ASSAULT;
    } else if (strcmp(text, "COVER") == 0) {
        *tactic = TACTIC_COVER;
    } else if (strcmp(text, "FLANK") == 0) {
        *tactic = TACTIC_FLANK;
    } else {
        return false;
    }
    return true;
}

bool dom_status_from(const char *text, UnitStatus *status) {
    if (strcmp(text, "ACTIVE") == 0) {
        *status = UNIT_ACTIVE;
    } else if (strcmp(text, "DOWN") == 0) {
        *status = UNIT_DOWN;
    } else {
        return false;
    }
    return true;
}

int64_t dom_weapon_base(Weapon weapon) {
    switch (weapon) {
        case WEAPON_RIFLE: return 240;
        case WEAPON_SMG: return 180;
        case WEAPON_SNIPER: return 320;
        case WEAPON_SHOTGUN: return 280;
        default: return 0;
    }
}

int64_t dom_weapon_rate(Weapon weapon) {
    switch (weapon) {
        case WEAPON_RIFLE: return 15;
        case WEAPON_SMG: return 18;
        case WEAPON_SNIPER: return 10;
        case WEAPON_SHOTGUN: return 13;
        default: return 0;
    }
}

int64_t dom_tactic_bps(Tactic tactic) {
    switch (tactic) {
        case TACTIC_ASSAULT: return 10000;
        case TACTIC_COVER: return 7500;
        case TACTIC_FLANK: return 11500;
        default: return 10000;
    }
}

Unit dom_create_unit(const char *callsign, Team team, Weapon weapon,
                     int64_t hp, int64_t armor) {
    Unit unit;
    memset(&unit, 0, sizeof(unit));
    strncpy(unit.callsign, callsign, sizeof(unit.callsign) - 1);
    unit.team = team;
    unit.weapon = weapon;
    unit.hp = hp;
    unit.max_hp = hp;
    unit.armor = armor;
    unit.status = UNIT_ACTIVE;
    strcpy(unit.last_zone, "-");
    return unit;
}

int64_t dom_unit_score(const Unit *unit) {
    int64_t bonus = unit->status == UNIT_ACTIVE ? 100 : 0;
    return unit->damage + unit->kills * 100 + bonus;
}

Zone dom_zone_initial(void) {
    Zone zone;
    zone.pressure = 0;
    strcpy(zone.holder, "NONE");
    return zone;
}

const char *dom_zone_holder(int64_t pressure) {
    if (pressure >= 60) {
        return "ALPHA";
    }
    if (pressure <= -60) {
        return "BETA";
    }
    return "NONE";
}
