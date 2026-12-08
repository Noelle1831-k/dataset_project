#include "common.h"

const char *const DOM_SIDES[] = {"BLUE", "RED"};
const char *const DOM_CLASSES[] = {"INF", "CAV", "ART"};

const char *err_name(ErrorCode code) {
    switch (code) {
        case ERR_NONE: return "OK";
        case ERR_SYNTAX: return "SYNTAX";
        case ERR_TYPE: return "TYPE";
        case ERR_ARG: return "ARG";
        case ERR_RANGE: return "RANGE";
        case ERR_NOT_FOUND: return "NOT_FOUND";
        case ERR_EXISTS: return "EXISTS";
        case ERR_STATE: return "STATE";
        case ERR_SIDE: return "SIDE";
        case ERR_MORALE: return "MORALE";
        case ERR_LIMIT: return "LIMIT";
        case ERR_EMPTY: return "EMPTY";
        default: return "STATE";
    }
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int dom_side_from_text(const char *text, ErrorCode *err) {
    return lex_enum_index(text, DOM_SIDES, (int)(sizeof(DOM_SIDES) / sizeof(DOM_SIDES[0])), err);
}

int dom_class_from_text(const char *text, ErrorCode *err) {
    return lex_enum_index(text, DOM_CLASSES, (int)(sizeof(DOM_CLASSES) / sizeof(DOM_CLASSES[0])), err);
}

const char *dom_side_name(int side) {
    return side == SIDE_BLUE ? "BLUE" : "RED";
}

const char *dom_class_name(int cls) {
    if (cls == CLS_INF) {
        return "INF";
    }
    if (cls == CLS_CAV) {
        return "CAV";
    }
    return "ART";
}

int64_t dom_matchup(int attacker_cls, int defender_cls) {
    if (attacker_cls == defender_cls) {
        return 100;
    }
    if (attacker_cls == CLS_INF && defender_cls == CLS_ART) {
        return 130;
    }
    if (attacker_cls == CLS_ART && defender_cls == CLS_CAV) {
        return 130;
    }
    if (attacker_cls == CLS_CAV && defender_cls == CLS_INF) {
        return 130;
    }
    return 80;
}

ErrorCode dom_build_unit(int seq, const FieldList *fields, Unit *out) {
    const char *side_text = lex_field(fields, "side");
    const char *cls_text = lex_field(fields, "cls");
    const char *str_text = lex_field(fields, "str");
    const char *morale_text = lex_field(fields, "morale");
    const char *zone_text = lex_field(fields, "zone");
    if (side_text == NULL || cls_text == NULL || str_text == NULL
        || morale_text == NULL || zone_text == NULL) {
        return ERR_SYNTAX;
    }
    ErrorCode err = ERR_NONE;
    int side = dom_side_from_text(side_text, &err);
    if (err != ERR_NONE) {
        return err;
    }
    int cls = dom_class_from_text(cls_text, &err);
    if (err != ERR_NONE) {
        return err;
    }
    int64_t strength = lex_int(str_text, STR_MIN, STR_MAX, &err);
    if (err != ERR_NONE) {
        return err;
    }
    int64_t morale = lex_int(morale_text, 0, MORALE_MAX, &err);
    if (err != ERR_NONE) {
        return err;
    }
    int zone = (int)lex_int(zone_text, 1, MAX_ZONES, &err);
    if (err != ERR_NONE) {
        return err;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->uid, sizeof(out->uid), "U%d", seq);
    out->seq = seq;
    out->side = side;
    out->cls = cls;
    out->strength = strength;
    out->morale = morale;
    out->zone = zone;
    out->active = true;
    return ERR_NONE;
}

void dom_render_unit(const Unit *unit, char *buf, size_t cap) {
    snprintf(buf, cap, "UNIT id=%s side=%s cls=%s str=%" PRId64 " morale=%" PRId64 " zone=%d",
             unit->uid, dom_side_name(unit->side), dom_class_name(unit->cls),
             unit->strength, unit->morale, unit->zone);
}
