#include "common.h"

static const char *STYLE_NAMES[STYLE_COUNT] = {"blade", "shuriken", "chain"};
static const char *STATUS_NAMES[STATUS_COUNT] = {"ready", "dueling", "defeated"};
static const char *MOVE_NAMES[MOVE_COUNT] = {"strike", "guard", "feint", "shuriken"};

const char *dom_style_name(StyleId style) {
    if ((int)style < 0 || (int)style >= STYLE_COUNT) {
        return "blade";
    }
    return STYLE_NAMES[style];
}

const char *dom_status_name(NinjaStatus status) {
    if ((int)status < 0 || (int)status >= STATUS_COUNT) {
        return "ready";
    }
    return STATUS_NAMES[status];
}

int dom_style_from_name(const char *text) {
    for (int i = 0; i < STYLE_COUNT; ++i) {
        if (strcmp(text, STYLE_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int dom_status_from_name(const char *text) {
    for (int i = 0; i < STATUS_COUNT; ++i) {
        if (strcmp(text, STATUS_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int dom_move_from_name(const char *text) {
    for (int i = 0; i < MOVE_COUNT; ++i) {
        if (strcmp(text, MOVE_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int64_t dom_pct_hp(const Ninja *ninja) {
    return ninja->hp * 100 / ninja->max_hp;
}

int64_t dom_score(const Ninja *ninja) {
    return ninja->atk * 3 + ninja->dfn * 2 + ninja->spd * 2 + ninja->hp / 10 + ninja->wins * 50;
}

bool dom_style_beats(StyleId attacker, StyleId defender) {
    if (attacker == STYLE_BLADE && defender == STYLE_CHAIN) {
        return true;
    }
    if (attacker == STYLE_CHAIN && defender == STYLE_SHURIKEN) {
        return true;
    }
    return attacker == STYLE_SHURIKEN && defender == STYLE_BLADE;
}

bool dom_valid_ninja(const Ninja *ninja) {
    return ninja->hp >= 1 && ninja->hp <= 9999 && ninja->atk >= 1 && ninja->atk <= 999 &&
           ninja->dfn >= 0 && ninja->dfn <= 999 && ninja->spd >= 0 && ninja->spd <= 999 &&
           (int)ninja->style >= 0 && (int)ninja->style < STYLE_COUNT;
}
