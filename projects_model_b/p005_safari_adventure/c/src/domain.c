#include "common.h"

typedef struct {
    const char *name;
    int64_t base;
} SpeciesPoint;

static const SpeciesPoint SPECIES[] = {
    {"LION", 12}, {"ELEPHANT", 10}, {"RHINO", 15}, {"CHEETAH", 9},
    {"GIRAFFE", 7}, {"ZEBRA", 5}, {"HIPPO", 6},
};

static const char *ZONES[] = {"NORTH", "SOUTH", "EAST", "WEST"};

int64_t dom_species_base(const char *species, const char **error) {
    for (size_t index = 0; index < sizeof(SPECIES) / sizeof(SPECIES[0]); ++index) {
        if (strcmp(species, SPECIES[index].name) == 0) return SPECIES[index].base;
    }
    *error = "BAD_VALUE";
    return 0;
}

const char *dom_zone_code(const char *zone, const char **error) {
    for (size_t index = 0; index < sizeof(ZONES) / sizeof(ZONES[0]); ++index) {
        if (strcmp(zone, ZONES[index]) == 0) return zone;
    }
    *error = "BAD_VALUE";
    return NULL;
}

const char *dom_create_sighting(int64_t id, const char *species, const char *zone,
                                int64_t count, int64_t distance, Sighting *out,
                                const char **error) {
    const char *probe = NULL;
    dom_species_base(species, &probe);
    if (probe != NULL) {
        *error = probe;
        return *error;
    }
    if (dom_zone_code(zone, &probe) == NULL) {
        *error = probe != NULL ? probe : "BAD_VALUE";
        return *error;
    }
    if (id < 1 || id > SAFARI_MAX_ID || count < 1 || count > SAFARI_MAX_COUNT ||
        distance < 0 || distance > SAFARI_MAX_DISTANCE) {
        *error = "BAD_VALUE";
        return *error;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    strcpy(out->species, species);
    strcpy(out->zone, zone);
    out->count = count;
    out->distance = distance;
    return NULL;
}

int64_t dom_value(const Sighting *item) {
    int64_t bonus = 30 - item->distance;
    if (bonus < 0) bonus = 0;
    const char *ignored = NULL;
    return dom_species_base(item->species, &ignored) * item->count + 2 * bonus;
}

int64_t dom_max_shots(const Sighting *item) {
    return item->count * 2;
}
