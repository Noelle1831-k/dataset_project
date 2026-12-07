#include "common.h"

static const char *const TERRAINS[] = {
    "plains", "forest", "hills", "coast"
};

const char *dom_decode_terrain(const char *token, char *out) {
    for (size_t index = 0; token[index] != '\0' && index < 7; index++) {
        out[index] = (char)tolower((unsigned char)token[index]);
        out[index + 1] = '\0';
    }
    for (size_t index = 0; index < 4; index++) {
        if (strcmp(out, TERRAINS[index]) == 0) {
            return NULL;
        }
    }
    return "ARG";
}

const char *dom_build_province(int64_t pid, const char *terrain,
                               int64_t garrison, int64_t resource,
                               int64_t tech, int64_t owner, Province *out) {
    if (pid < C_ID_MIN || pid > C_ID_MAX ||
        garrison < 0 || garrison > C_GARRISON_MAX ||
        resource < 0 || resource > C_RESOURCE_MAX ||
        tech < 0 || tech > C_TECH_MAX ||
        owner < 0 || owner > C_OWNER_MAX) {
        return "RANGE";
    }
    const char *error = dom_decode_terrain(terrain, out->terrain);
    if (error != NULL) {
        return error;
    }
    out->pid = pid;
    out->owner = owner;
    out->garrison = garrison;
    out->resource = resource;
    out->tech = tech;
    return NULL;
}

int64_t dom_score(const Province *province) {
    return province->garrison * 3 + province->resource * 2 +
           province->tech * 5;
}

int64_t dom_multiplier(const char *terrain) {
    if (strcmp(terrain, "forest") == 0) {
        return 1200;
    }
    if (strcmp(terrain, "hills") == 0) {
        return 1400;
    }
    if (strcmp(terrain, "coast") == 0) {
        return 1100;
    }
    return 1000;
}

bool dom_troops_ok(int64_t troops) {
    return troops >= C_TROOP_MIN && troops <= C_TROOP_MAX;
}
