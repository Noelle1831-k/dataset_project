#include "common.h"

int dom_kind_parse(const char *text, AssetKind *kind) {
    if (strcmp(text, "road") == 0) *kind = KIND_ROAD;
    else if (strcmp(text, "signal") == 0) *kind = KIND_SIGNAL;
    else if (strcmp(text, "transit") == 0) *kind = KIND_TRANSIT;
    else {
        err_set("ARG");
        return 0;
    }
    return 1;
}

int dom_zone_parse(const char *text, Zone *zone) {
    if (strcmp(text, "north") == 0) *zone = ZONE_NORTH;
    else if (strcmp(text, "south") == 0) *zone = ZONE_SOUTH;
    else if (strcmp(text, "east") == 0) *zone = ZONE_EAST;
    else if (strcmp(text, "west") == 0) *zone = ZONE_WEST;
    else {
        err_set("ARG");
        return 0;
    }
    return 1;
}

int dom_mode_parse(const char *text, Mode *mode) {
    if (strcmp(text, "balanced") == 0) *mode = MODE_BALANCED;
    else if (strcmp(text, "priority") == 0) *mode = MODE_PRIORITY;
    else {
        err_set("ARG");
        return 0;
    }
    return 1;
}

const char *dom_kind_name(AssetKind kind) {
    if (kind == KIND_ROAD) return "road";
    if (kind == KIND_SIGNAL) return "signal";
    return "transit";
}

const char *dom_zone_name(Zone zone) {
    if (zone == ZONE_NORTH) return "north";
    if (zone == ZONE_SOUTH) return "south";
    if (zone == ZONE_EAST) return "east";
    return "west";
}

const char *dom_mode_name(Mode mode) {
    return mode == MODE_BALANCED ? "balanced" : "priority";
}

int64_t dom_util(const Asset *asset) {
    return (asset->flow * 10000) / asset->capacity;
}

Level dom_level(int64_t util) {
    if (util <= 6000) return LEVEL_LOW;
    if (util <= 8500) return LEVEL_MEDIUM;
    if (util <= 10000) return LEVEL_HIGH;
    return LEVEL_CRITICAL;
}

const char *dom_level_name(Level level) {
    if (level == LEVEL_LOW) return "LOW";
    if (level == LEVEL_MEDIUM) return "MEDIUM";
    if (level == LEVEL_HIGH) return "HIGH";
    return "CRITICAL";
}

int64_t dom_alert_cutoff(Mode mode) {
    return mode == MODE_BALANCED ? 8500 : 7000;
}

int dom_build(Asset *asset, const char *ident, AssetKind kind, Zone zone,
              int64_t flow, int64_t capacity) {
    if (flow < 0 || flow > 1000000 || capacity < 1 || capacity > 1000000) {
        err_set("ARG");
        return 0;
    }
    strcpy(asset->ident, ident);
    asset->kind = kind;
    asset->zone = zone;
    asset->flow = flow;
    asset->capacity = capacity;
    return 1;
}

int dom_revise(Asset *asset, bool has_flow, int64_t flow, bool has_capacity,
               int64_t capacity, bool has_zone, Zone zone) {
    if (has_flow && (flow < 0 || flow > 1000000)) {
        err_set("ARG");
        return 0;
    }
    if (has_capacity && (capacity < 1 || capacity > 1000000)) {
        err_set("ARG");
        return 0;
    }
    if (has_flow) asset->flow = flow;
    if (has_capacity) asset->capacity = capacity;
    if (has_zone) asset->zone = zone;
    return 1;
}
