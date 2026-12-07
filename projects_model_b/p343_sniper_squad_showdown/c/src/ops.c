#include "common.h"

StatusCode ops_enlist(Registry *reg, const Operative *operative) {
    if (reg_find(reg, operative->oid) != NULL) {
        return ST_DUP;
    }
    if (!reg_insert(reg, operative)) {
        return ST_FULL;
    }
    return ST_OK;
}

StatusCode ops_reload(Operative *operative, const LoadoutPatch *patch) {
    if (operative == NULL) {
        return ST_NOT_FOUND;
    }
    if (operative->status != OP_READY) {
        return ST_LOCKED;
    }
    if (patch->set_rifle) {
        snprintf(operative->rifle, sizeof(operative->rifle), "%s",
                 patch->rifle);
    }
    if (patch->set_skill) {
        operative->skill = patch->skill;
    }
    if (patch->set_stealth) {
        operative->stealth = patch->stealth;
    }
    if (patch->set_range) {
        operative->range = patch->range;
    }
    return ST_OK;
}

StatusCode ops_engage(Operative *operative, int64_t distance, int64_t *hit,
                      int64_t *points, int64_t *total) {
    bool struck = false;
    if (operative == NULL) {
        return ST_NOT_FOUND;
    }
    if (operative->status == OP_KIA) {
        return ST_KIA;
    }
    struck = dom_engagement_hit(operative->skill, operative->stealth,
                                operative->range, distance);
    *points = 0;
    operative->shots += 1;
    if (struck) {
        *points = dom_points(operative->skill, operative->range,
                             operative->rifle);
        operative->hits += 1;
        operative->score += *points;
    }
    operative->status = OP_DEPLOYED;
    *hit = struck ? 1 : 0;
    *total = operative->score;
    return ST_OK;
}

StatusCode ops_standdown(Operative *operative, int64_t *shots, int64_t *hits) {
    if (operative == NULL) {
        return ST_NOT_FOUND;
    }
    if (operative->status != OP_DEPLOYED) {
        return ST_NOT_DEPLOYED;
    }
    operative->status = OP_READY;
    *shots = operative->shots;
    *hits = operative->hits;
    return ST_OK;
}
