#include "common.h"

const char *const DOM_CLASSES[DOM_CLASS_COUNT] = {"knight", "rogue", "mage"};
const char *const DOM_STATUSES[DOM_STATUS_COUNT] = {"active", "wounded", "fallen"};
const char *const DOM_ACTIONS[DOM_ACTION_COUNT] = {"attack", "guard", "search", "rest"};
const char *const DOM_SORTS[DOM_SORT_COUNT] = {"score", "gold", "hp"};
const FieldLimit DOM_LIMITS[DOM_LIMIT_COUNT] = {
    {"hp", 1, 9999}, {"atk", 0, 999}, {"def", 0, 999},
    {"gold", 0, 9999}, {"floor", 1, 99}};

int dom_valid_id(const char *id) {
    size_t length = strlen(id);
    if (length == 0 || length > 12) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = id[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

LifeStatus dom_status_for(int64_t hp, int64_t max_hp) {
    if (hp <= 0) {
        return LIFE_FALLEN;
    }
    if (hp * 3 <= max_hp) {
        return LIFE_WOUNDED;
    }
    return LIFE_ACTIVE;
}

const char *dom_status_name(LifeStatus status) {
    if (status == LIFE_FALLEN) {
        return "fallen";
    }
    return status == LIFE_WOUNDED ? "wounded" : "active";
}

StatusCode dom_parse_status(const char *text, LifeStatus *status) {
    if (strcmp(text, "active") == 0) {
        *status = LIFE_ACTIVE;
        return ST_OK;
    }
    if (strcmp(text, "wounded") == 0) {
        *status = LIFE_WOUNDED;
        return ST_OK;
    }
    if (strcmp(text, "fallen") == 0) {
        *status = LIFE_FALLEN;
        return ST_OK;
    }
    return ST_BAD_ARG;
}

int64_t dom_score(const Hero *hero) {
    return hero->hp * 3 + hero->atk * 7 + hero->def * 4 + hero->gold * 2
        + hero->floor * 15 + hero->kills * 20 + hero->turns * 5;
}

void dom_refresh(Hero *hero) {
    if (hero->hp < 0) {
        hero->hp = 0;
    }
    if (hero->hp > 9999) {
        hero->hp = 9999;
    }
    hero->status = dom_status_for(hero->hp, hero->max_hp);
    hero->score = dom_score(hero);
}

Hero dom_make(const char *id, const char *cls, int64_t hp, int64_t atk,
              int64_t def, int64_t gold, int64_t floor) {
    Hero hero;
    memset(&hero, 0, sizeof(hero));
    snprintf(hero.id, sizeof(hero.id), "%s", id);
    snprintf(hero.cls, sizeof(hero.cls), "%s", cls);
    hero.hp = hp;
    hero.max_hp = hp;
    hero.atk = atk;
    hero.def = def;
    hero.gold = gold;
    hero.floor = floor;
    dom_refresh(&hero);
    return hero;
}
