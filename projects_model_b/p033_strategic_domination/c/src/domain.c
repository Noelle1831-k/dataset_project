#include "common.h"

bool dom_terrain_parse(const char *name, Terrain *out) {
    if (strcmp(name, "plain") == 0) *out = TERRAIN_PLAIN;
    else if (strcmp(name, "forest") == 0) *out = TERRAIN_FOREST;
    else if (strcmp(name, "hill") == 0) *out = TERRAIN_HILL;
    else if (strcmp(name, "fort") == 0) *out = TERRAIN_FORT;
    else return false;
    return true;
}

const char *dom_terrain_name(Terrain terrain) {
    static const char *names[] = {"plain", "forest", "hill", "fort"};
    return names[(int)terrain];
}

int64_t dom_score(const Territory *item) {
    static const int64_t bonus[] = {0, 40, 90, 160};
    return item->troops * 5 + item->supply * 3 + item->intel * 2 + bonus[(int)item->terrain];
}

TerritoryStatus dom_status(const Territory *item) {
    if (item->troops == 0) return STATUS_ROUTED;
    if (item->supply < 200) return STATUS_STRAINED;
    return STATUS_READY;
}

const char *dom_status_name(TerritoryStatus status) {
    if (status == STATUS_ROUTED) return "routed";
    if (status == STATUS_STRAINED) return "strained";
    return "ready";
}
