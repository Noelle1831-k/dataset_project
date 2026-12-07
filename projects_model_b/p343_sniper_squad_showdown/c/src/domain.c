#include "common.h"

const char *dom_status_code(StatusCode status) {
    switch (status) {
        case ST_OK:
            return "OK";
        case ST_BAD_ARG:
            return "BAD_ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_DUP:
            return "DUP_ID";
        case ST_LOCKED:
            return "LOCKED";
        case ST_NOT_DEPLOYED:
            return "NOT_DEPLOYED";
        case ST_UNKNOWN_RIFLE:
            return "UNKNOWN_RIFLE";
        case ST_KIA:
            return "KIA";
        case ST_UNKNOWN_CMD:
            return "UNKNOWN_CMD";
        case ST_FULL:
            return "FULL";
    }
    return "BAD_ARG";
}

const char *dom_op_name(OpStatus status) {
    if (status == OP_READY) {
        return "READY";
    }
    if (status == OP_DEPLOYED) {
        return "DEPLOYED";
    }
    return "KIA";
}

int64_t dom_rifle_bonus(const char *rifle) {
    if (strcmp(rifle, "M24") == 0) {
        return 100;
    }
    if (strcmp(rifle, "AWM") == 0) {
        return 250;
    }
    if (strcmp(rifle, "SR25") == 0) {
        return 150;
    }
    if (strcmp(rifle, "TAC50") == 0) {
        return 400;
    }
    return 0;
}

bool dom_rifle_valid(const char *rifle) {
    if (strcmp(rifle, "M24") == 0 || strcmp(rifle, "AWM") == 0 ||
        strcmp(rifle, "SR25") == 0 || strcmp(rifle, "TAC50") == 0) {
        return true;
    }
    return false;
}

bool dom_build_operative(const Fields *fields, const char *oid,
                         Operative *out) {
    const char *rifle = lex_get(fields, "rifle");
    const char *skill_text = lex_get(fields, "skill");
    const char *stealth_text = lex_get(fields, "stealth");
    const char *range_text = lex_get(fields, "range");
    Operative built;

    if (rifle == NULL || !dom_rifle_valid(rifle)) {
        return false;
    }
    if (skill_text == NULL || stealth_text == NULL || range_text == NULL) {
        return false;
    }
    memset(&built, 0, sizeof(built));
    if (!lex_bounded(skill_text, 1, 100, &built.skill)) {
        return false;
    }
    if (!lex_bounded(stealth_text, 0, 100, &built.stealth)) {
        return false;
    }
    if (!lex_bounded(range_text, 100, 2000, &built.range)) {
        return false;
    }
    snprintf(built.oid, sizeof(built.oid), "%s", oid);
    snprintf(built.rifle, sizeof(built.rifle), "%s", rifle);
    built.status = OP_READY;
    built.shots = 0;
    built.hits = 0;
    built.score = 0;
    *out = built;
    return true;
}

int64_t dom_skill_points(int64_t skill) {
    const int64_t scaled = skill * 40;
    if (scaled > 4000) {
        return 4000;
    }
    return scaled;
}

int64_t dom_range_points(int64_t range) {
    return range / 25;
}

int64_t dom_points(int64_t skill, int64_t range, const char *rifle) {
    return dom_skill_points(skill) + dom_range_points(range) +
           dom_rifle_bonus(rifle);
}

bool dom_engagement_hit(int64_t skill, int64_t stealth, int64_t op_range,
                        int64_t distance) {
    const int64_t delta = distance - op_range;
    const int64_t magnitude = delta >= 0 ? delta : -delta;
    const int64_t penalty = magnitude / 8;
    const int64_t effective = skill - penalty;
    if (effective < 35) {
        return false;
    }
    return stealth >= 20;
}
