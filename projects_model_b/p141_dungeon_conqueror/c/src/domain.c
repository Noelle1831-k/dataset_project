#include "common.h"

typedef struct {
    const char *name;
    int64_t hp;
    int64_t attack;
} ClassSpec;

static const ClassSpec CLASS_TABLE[] = {
    {"WARRIOR", 46, 10},
    {"ROGUE", 38, 8},
    {"MAGE", 32, 12},
};

static const ClassSpec *find_class(const char *klass) {
    size_t total = sizeof(CLASS_TABLE) / sizeof(CLASS_TABLE[0]);
    for (size_t i = 0; i < total; ++i) {
        if (strcmp(klass, CLASS_TABLE[i].name) == 0) {
            return &CLASS_TABLE[i];
        }
    }
    return NULL;
}

bool dom_is_class(const char *klass) {
    return find_class(klass) != NULL;
}

int64_t dom_base_hp(const char *klass) {
    const ClassSpec *spec = find_class(klass);
    return spec == NULL ? 0 : spec->hp;
}

int64_t dom_base_attack(const char *klass) {
    const ClassSpec *spec = find_class(klass);
    return spec == NULL ? 0 : spec->attack;
}

Hero dom_build_hero(int64_t hid, const char *name, const char *klass) {
    Hero hero;
    memset(&hero, 0, sizeof(hero));
    hero.hid = hid;
    strncpy(hero.name, name, sizeof(hero.name) - 1);
    strncpy(hero.klass, klass, sizeof(hero.klass) - 1);
    hero.hp = dom_base_hp(klass);
    hero.maxhp = hero.hp;
    return hero;
}

int64_t dom_monster_power(int64_t depth, int64_t hid) {
    return 12 + depth * 4 + (hid % 5) * 2;
}

int64_t dom_attack_value(const Hero *hero, int64_t power) {
    return dom_base_attack(hero->klass) + power + hero->hp / 10;
}

int64_t dom_clamp_hp(int64_t hp) {
    return hp > DOM_HP_FLOOR ? hp : DOM_HP_FLOOR;
}

void dom_hero_line(const Hero *hero, char *buf, size_t cap) {
    snprintf(buf, cap,
             "HERO id=%" PRId64 " name=%s class=%s hp=%" PRId64
             " gold=%" PRId64 " depth=%" PRId64 " score=%" PRId64,
             hero->hid, hero->name, hero->klass, hero->hp,
             hero->gold, hero->depth, hero->score);
}

void dom_match_line(const Hero *hero, char *buf, size_t cap) {
    snprintf(buf, cap,
             "MATCH id=%" PRId64 " name=%s class=%s hp=%" PRId64
             " gold=%" PRId64 " score=%" PRId64,
             hero->hid, hero->name, hero->klass, hero->hp,
             hero->gold, hero->score);
}
