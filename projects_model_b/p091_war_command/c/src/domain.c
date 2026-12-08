/* Domain entities, posture constants, and deterministic battle arithmetic. */
#include "common.h"

const char *dom_posture_name(Posture status) {
    if (status == POST_GARRISON) {
        return POST_GARRISON_NAME;
    }
    if (status == POST_MARCHING) {
        return POST_MARCHING_NAME;
    }
    if (status == POST_FORTIFIED) {
        return POST_FORTIFIED_NAME;
    }
    return POST_ENGAGED_NAME;
}

int dom_posture_valid(const char *text) {
    return strcmp(text, POST_GARRISON_NAME) == 0 ||
           strcmp(text, POST_MARCHING_NAME) == 0 ||
           strcmp(text, POST_FORTIFIED_NAME) == 0 ||
           strcmp(text, POST_ENGAGED_NAME) == 0;
}

int dom_type_valid(const char *text) {
    return strcmp(text, TYPE_INFANTRY) == 0 ||
           strcmp(text, TYPE_CAVALRY) == 0 ||
           strcmp(text, TYPE_ARTILLERY) == 0;
}

Unit dom_build_unit(const char *uid, const char *kind, long long power,
                    long long upkeep, const char *sector) {
    Unit unit;
    memset(&unit, 0, sizeof unit);
    snprintf(unit.uid, sizeof unit.uid, "%s", uid);
    snprintf(unit.kind, sizeof unit.kind, "%s", kind);
    snprintf(unit.sector, sizeof unit.sector, "%s", sector);
    unit.power = power;
    unit.upkeep = upkeep;
    unit.status = POST_GARRISON;
    return unit;
}

long long dom_battle_score(const Unit *unit, int attacking) {
    long long score = unit->power * 10000;
    if (!attacking) {
        score += 500;
        if (unit->status == POST_FORTIFIED) {
            score += 2000;
        }
    }
    return score;
}

void dom_after_battle(Unit *winner, const Unit *loser) {
    long long attrition = loser->power / 2;
    winner->power = winner->power - attrition;
    if (winner->power < 1) {
        winner->power = 1;
    }
    winner->status = POST_ENGAGED;
}

void dom_render_unit(const Unit *unit, char *out, size_t cap) {
    snprintf(out, cap, "UNIT id=%s type=%s power=%lld upkeep=%lld sector=%s status=%s",
             unit->uid, unit->kind, unit->power, unit->upkeep, unit->sector,
             dom_posture_name(unit->status));
}
