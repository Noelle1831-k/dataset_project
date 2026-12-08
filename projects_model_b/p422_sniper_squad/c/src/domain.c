#include "common.h"

int64_t dom_sniper_cost(int skill, int stealth, Weapon weapon) {
    int64_t gear = weapon == WEAPON_HEAVY ? 20 : 0;
    return 30 + 2 * (int64_t)skill + stealth + gear;
}

int dom_shot_power(int skill, int stealth, Weapon weapon) {
    int gear = weapon == WEAPON_HEAVY ? 18 : 10;
    return 2 * skill + stealth + gear;
}

int dom_mission_target(int threat, int difficulty) {
    return threat + 8 * difficulty;
}

StatusCode dom_build_sniper(const char *id, int skill, int stealth,
                            const char *weapon, Sniper *out) {
    if (skill < 0 || skill > 100 || stealth < 0 || stealth > 100) return ST_RANGE;
    memset(out, 0, sizeof(*out));
    if (strcmp(weapon, "light") == 0) out->weapon = WEAPON_LIGHT;
    else if (strcmp(weapon, "heavy") == 0) out->weapon = WEAPON_HEAVY;
    else return ST_RANGE;
    strcpy(out->id, id);
    out->skill = skill;
    out->stealth = stealth;
    out->status = SNIPER_READY;
    out->cleared = 0;
    return ST_OK;
}

StatusCode dom_build_mission(const char *id, int threat, int difficulty,
                             int reward, Mission *out) {
    if (threat < 10 || threat > 240 || difficulty < 1 || difficulty > 5) return ST_RANGE;
    if (reward < 0 || reward > 1000) return ST_RANGE;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    out->threat = threat;
    out->difficulty = difficulty;
    out->reward = reward;
    out->status = MISSION_OPEN;
    out->paired = false;
    return ST_OK;
}

int dom_power(const Sniper *sniper) {
    return dom_shot_power(sniper->skill, sniper->stealth, sniper->weapon);
}

int dom_target(const Mission *mission) {
    return dom_mission_target(mission->threat, mission->difficulty);
}

const char *dom_sniper_status(SniperStatus status) {
    return status == SNIPER_READY ? "READY" : "ASSIGNED";
}

const char *dom_mission_status(MissionStatus status) {
    if (status == MISSION_OPEN) return "OPEN";
    if (status == MISSION_ASSIGNED) return "ASSIGNED";
    if (status == MISSION_CLEARED) return "CLEARED";
    return "FAILED";
}
