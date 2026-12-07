#include "app.h"

void race_init(Race *race) {
    memset(race, 0, sizeof(Race));
    race->initialized = false;
    race->track_len = 0;
    race->clock = 0;
    race->count = 0;
}

void race_initialize(Race *race, int track_len) {
    memset(race, 0, sizeof(Race));
    race->initialized = true;
    race->track_len = track_len;
    race->clock = 0;
    race->count = 0;
}

bool race_add(Race *race, const Vehicle *vehicle) {
    if (race->count >= MAX_VEHICLES) {
        return false;
    }
    race->vehicles[race->count] = *vehicle;
    race->count += 1;
    return true;
}

Vehicle *race_get(Race *race, const char *vid) {
    for (int index = 0; index < race->count; index += 1) {
        if (strcmp(race->vehicles[index].id, vid) == 0) {
            return &race->vehicles[index];
        }
    }
    return NULL;
}
