#include "common.h"

static const char *const TERRAINS[] = {"plains", "hills", "forest", "fortress"};

void dom_build_province(int index, Province *province) {
    memset(province, 0, sizeof(*province));
    snprintf(province->pid, sizeof(province->pid), "P%d", index);
    province->index = index;
    snprintf(province->terrain, sizeof(province->terrain), "%s", TERRAINS[(index - 1) % 4]);
    snprintf(province->owner, sizeof(province->owner), "%s", "none");
    province->garrison = 6 + (index % 4) * 2;
    province->value = 5 + (index * 3) % 9;
}

int64_t dom_terrain_bonus(const char *terrain, bool defense) {
    if (strcmp(terrain, "plains") == 0) return defense ? 1 : 3;
    if (strcmp(terrain, "hills") == 0) return defense ? 3 : 1;
    if (strcmp(terrain, "forest") == 0) return 2;
    if (strcmp(terrain, "fortress") == 0) return defense ? 5 : 0;
    return 0;
}

const char *dom_status(const Province *province) {
    return strcmp(province->owner, "none") == 0 ? "neutral" : "held";
}

int64_t dom_attack_power(const Army *army, const Province *province) {
    return army->strength * 2 + dom_terrain_bonus(province->terrain, false);
}

int64_t dom_defense_power(const Province *province) {
    return province->garrison * 2 + dom_terrain_bonus(province->terrain, true);
}
