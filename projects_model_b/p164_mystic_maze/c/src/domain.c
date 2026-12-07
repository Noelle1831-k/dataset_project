#include "common.h"

void dom_make_hero(Hero *hero, const char *id, int64_t hp, int64_t power, int64_t armor, int64_t cell) {
    memset(hero, 0, sizeof(*hero));
    strncpy(hero->id, id, ID_LIMIT);
    hero->id[ID_LIMIT] = '\0';
    hero->hp = hp;
    hero->power = power;
    hero->armor = armor;
    hero->cell = cell;
    hero->kills = 0;
    hero->score = 0;
    hero->moves = 0;
    hero->fallen = 0;
}

bool dom_kind_mult(const char *name, int64_t *mult_bp) {
    if (strcmp(name, "goblin") == 0) {
        *mult_bp = 10000;
        return true;
    }
    if (strcmp(name, "wraith") == 0) {
        *mult_bp = 12500;
        return true;
    }
    if (strcmp(name, "golem") == 0) {
        *mult_bp = 15000;
        return true;
    }
    return false;
}

const char *dom_status_name(int fallen) {
    return fallen ? "fallen" : "active";
}
