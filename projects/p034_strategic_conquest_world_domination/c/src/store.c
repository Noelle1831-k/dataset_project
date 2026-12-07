#include "app.h"

int terrain_bonus(const char *name) {
    if (strcmp(name, "MOUNTAIN") == 0) {
        return 5;
    } else if (strcmp(name, "FOREST") == 0) {
        return 3;
    } else if (strcmp(name, "COAST") == 0) {
        return 2;
    } else if (strcmp(name, "PLAIN") == 0) {
        return 1;
    }
    return 0;
}

void init_game(Game *game, int scenario) {
    static const char names[REGION_COUNT][NAME_LEN] = {
        "Aegean", "Balkan", "Anatolia", "Levant", "Mesopotamia", "Arabia", "Nile"
    };
    static const char terrains[REGION_COUNT][TERRAIN_LEN] = {
        "PLAIN", "FOREST", "MOUNTAIN", "COAST", "PLAIN", "FOREST", "COAST"
    };
    static const char owners[REGION_COUNT][OWNER_LEN] = {"P1", "P1", "A1", "A1", "A2", "A2", "P1"};
    static const int troops[REGION_COUNT] = {28, 21, 35, 24, 31, 18, 26};
    static const int defenses[REGION_COUNT] = {8, 10, 16, 9, 7, 12, 11};
    static const int incomes[REGION_COUNT] = {12, 10, 14, 11, 16, 9, 13};
    static const int neighbors[REGION_COUNT][MAX_NEIGHBORS] = {
        {2, 3, 0, 0}, {1, 3, 4, 0}, {1, 2, 4, 5}, {2, 3, 5, 6},
        {3, 4, 6, 7}, {4, 5, 7, 0}, {5, 6, 0, 0}
    };
    static const int neighbor_counts[REGION_COUNT] = {2, 3, 4, 4, 4, 3, 2};
    int gold[OWNER_COUNT] = {240, 180, 160};
    const char owner_names[OWNER_COUNT][OWNER_LEN] = {"P1", "A1", "A2"};
    int index = 0;
    game->scenario = scenario;
    game->turn = 1;
    game->max_turns = 20;
    for (index = 0; index < REGION_COUNT; index++) {
        Region *region = &game->regions[index];
        region->id = index + 1;
        snprintf(region->name, sizeof(region->name), "%s", names[index]);
        snprintf(region->terrain, sizeof(region->terrain), "%s", terrains[index]);
        snprintf(region->owner, sizeof(region->owner), "%s", owners[index]);
        region->troops = troops[index];
        region->defense = defenses[index];
        region->income = incomes[index];
        region->neighbor_count = neighbor_counts[index];
        for (int slot = 0; slot < MAX_NEIGHBORS; slot++) {
            region->neighbors[slot] = neighbors[index][slot];
        }
    }
    if (scenario == 2) {
        gold[0] = 265;
        for (index = 0; index < REGION_COUNT; index++) {
            game->regions[index].troops += strcmp(game->regions[index].owner, "P1") == 0 ? 5 : 4;
        }
    } else if (scenario == 3) {
        gold[0] = 190;
        for (index = 0; index < REGION_COUNT; index++) {
            game->regions[index].income += 2;
            if (strcmp(game->regions[index].owner, "P1") == 0) {
                game->regions[index].defense += 2;
            }
        }
    }
    for (index = 0; index < OWNER_COUNT; index++) {
        Faction *faction = &game->factions[index];
        snprintf(faction->name, sizeof(faction->name), "%s", owner_names[index]);
        faction->gold = gold[index];
        faction->territories = 0;
        faction->troops = 0;
        faction->income = 0;
    }
    recount(game);
}

Region *find_region(Game *game, int region_id) {
    for (int index = 0; index < REGION_COUNT; index++) {
        if (game->regions[index].id == region_id) {
            return &game->regions[index];
        }
    }
    return NULL;
}

Faction *get_faction(Game *game, const char *name) {
    for (int index = 0; index < OWNER_COUNT; index++) {
        if (strcmp(game->factions[index].name, name) == 0) {
            return &game->factions[index];
        }
    }
    return NULL;
}

void recount(Game *game) {
    int index = 0;
    int other = 0;
    for (index = 0; index < OWNER_COUNT; index++) {
        game->factions[index].territories = 0;
        game->factions[index].troops = 0;
        game->factions[index].income = 0;
    }
    for (other = 0; other < REGION_COUNT; other++) {
        Faction *faction = get_faction(game, game->regions[other].owner);
        if (faction != NULL) {
            faction->territories += 1;
            faction->troops += game->regions[other].troops;
            faction->income += game->regions[other].income;
        }
    }
}
