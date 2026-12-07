#include "common.h"

int64_t dom_power(const Warlord *entity) {
    return entity->troops * entity->level + entity->gold / 2
        + entity->territory * 100;
}

bool dom_is_active(const Warlord *entity) {
    return entity->active;
}

void dom_make_warlord(Warlord *entity, int64_t ident, const char *name,
                      Terrain terrain, int64_t gold, int64_t troops) {
    memset(entity, 0, sizeof(*entity));
    entity->ident = ident;
    snprintf(entity->name, sizeof(entity->name), "%s", name);
    entity->terrain = terrain;
    entity->gold = gold;
    entity->troops = troops;
    entity->level = 1;
    entity->territory = 1;
    entity->wins = 0;
    entity->losses = 0;
    entity->active = true;
}

int64_t dom_attack_mod(Terrain terrain) {
    switch (terrain) {
        case TER_PLAINS: return 120;
        case TER_FOREST: return 90;
        case TER_HILLS: return 100;
        case TER_DESERT: return 80;
        case TER_COAST: return 95;
    }
    return 100;
}

int64_t dom_defense_mod(Terrain terrain) {
    switch (terrain) {
        case TER_PLAINS: return 100;
        case TER_FOREST: return 140;
        case TER_HILLS: return 130;
        case TER_DESERT: return 90;
        case TER_COAST: return 110;
    }
    return 100;
}

int64_t dom_capacity(int64_t level) {
    return level * 1000;
}
