#include "common.h"

static const struct {
    const char *tid;
    const char *name;
    const char *terrain;
    const char *owner;
    int64_t troops;
    int64_t fort;
    int64_t resource;
} WORLD[MAX_TERRITORIES] = {
    {"T1", "Alderan", "PLAINS", "PLAYER", 12, 2, 5},
    {"T2", "Bastion", "HILLS", "PLAYER", 8, 1, 4},
    {"T3", "Cinder", "FOREST", "PLAYER", 6, 0, 3},
    {"T4", "Dune", "DESERT", "ENEMY", 5, 1, 2},
    {"T5", "Everpeak", "MOUNTAIN", "ENEMY", 9, 3, 6},
    {"T6", "Frostmoor", "FOREST", "ENEMY", 4, 0, 3},
    {"T7", "Granite", "HILLS", "ENEMY", 7, 2, 4},
    {"T8", "Haven", "PLAINS", "ENEMY", 6, 1, 5},
    {"T9", "Ironhold", "MOUNTAIN", "ENEMY", 10, 4, 7},
    {"T10", "Juniper", "FOREST", "NEUTRAL", 3, 0, 3},
    {"T11", "Karst", "DESERT", "NEUTRAL", 2, 0, 2},
    {"T12", "Lowmoor", "PLAINS", "NEUTRAL", 4, 1, 4},
};

void dom_build_world(Registry *reg)
{
    int index;
    reg_clear(reg);
    for (index = 0; index < MAX_TERRITORIES; ++index) {
        Territory territory;
        memset(&territory, 0, sizeof territory);
        snprintf(territory.tid, sizeof territory.tid, "%s", WORLD[index].tid);
        snprintf(territory.name, sizeof territory.name, "%s", WORLD[index].name);
        snprintf(territory.terrain, sizeof territory.terrain, "%s", WORLD[index].terrain);
        snprintf(territory.owner, sizeof territory.owner, "%s", WORLD[index].owner);
        territory.troops = WORLD[index].troops;
        territory.fort = WORLD[index].fort;
        territory.resource = WORLD[index].resource;
        reg_add(reg, &territory);
    }
}

int64_t dom_terrain_def(const char *terrain)
{
    if (strcmp(terrain, "HILLS") == 0) return 120;
    if (strcmp(terrain, "FOREST") == 0) return 110;
    if (strcmp(terrain, "DESERT") == 0) return 90;
    if (strcmp(terrain, "MOUNTAIN") == 0) return 140;
    return 100;
}

int64_t dom_capacity(const Territory *territory)
{
    return territory->resource * 5 + 10;
}

int64_t dom_power(const Territory *territory)
{
    return territory->troops * 2 + territory->fort * 3 + territory->resource * 5;
}

bool dom_valid(const Territory *territory)
{
    if (territory->troops < 0 || territory->fort < 0 || territory->fort > 10) {
        return false;
    }
    if (territory->resource < 1 || territory->resource > 9) {
        return false;
    }
    return strcmp(territory->terrain, "PLAINS") == 0
        || strcmp(territory->terrain, "HILLS") == 0
        || strcmp(territory->terrain, "FOREST") == 0
        || strcmp(territory->terrain, "DESERT") == 0
        || strcmp(territory->terrain, "MOUNTAIN") == 0;
}
