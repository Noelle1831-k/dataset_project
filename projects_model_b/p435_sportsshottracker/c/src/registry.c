#include "common.h"

void reg_init(Registry *registry) {
    registry->athlete_count = 0;
    registry->shot_count = 0;
    memset(registry->athletes, 0, sizeof(registry->athletes));
    memset(registry->shots, 0, sizeof(registry->shots));
}

int reg_count_athletes(const Registry *registry) {
    return registry->athlete_count;
}

int reg_count_shots(const Registry *registry) {
    return registry->shot_count;
}

bool reg_has_athlete(const Registry *registry, const char *athlete_id) {
    int idx;
    for (idx = 0; idx < registry->athlete_count; idx++) {
        if (strcmp(registry->athletes[idx].id, athlete_id) == 0) {
            return true;
        }
    }
    return false;
}

Athlete *reg_find_athlete(Registry *registry, const char *athlete_id) {
    int idx;
    for (idx = 0; idx < registry->athlete_count; idx++) {
        if (strcmp(registry->athletes[idx].id, athlete_id) == 0) {
            return &registry->athletes[idx];
        }
    }
    return NULL;
}

StatusCode reg_add_athlete(Registry *registry, const Athlete *athlete) {
    if (registry->athlete_count >= MAX_ATHLETES) {
        return ST_RANGE;
    }
    registry->athletes[registry->athlete_count] = *athlete;
    registry->athlete_count++;
    return ST_OK;
}

Shot *reg_find_shot(Registry *registry, int64_t shot_id) {
    int idx;
    for (idx = 0; idx < registry->shot_count; idx++) {
        if (registry->shots[idx].shot_id == shot_id) {
            return &registry->shots[idx];
        }
    }
    return NULL;
}

StatusCode reg_add_shot(Registry *registry, const Shot *shot) {
    if (registry->shot_count >= MAX_SHOTS) {
        return ST_RANGE;
    }
    registry->shots[registry->shot_count] = *shot;
    registry->shot_count++;
    return ST_OK;
}

StatusCode reg_replace_shot(Registry *registry, const Shot *shot) {
    int idx;
    for (idx = 0; idx < registry->shot_count; idx++) {
        if (registry->shots[idx].shot_id == shot->shot_id) {
            registry->shots[idx] = *shot;
            return ST_OK;
        }
    }
    return ST_NO_SHOT;
}

StatusCode reg_remove_shot(Registry *registry, int64_t shot_id, Shot *out) {
    int idx;
    for (idx = 0; idx < registry->shot_count; idx++) {
        if (registry->shots[idx].shot_id == shot_id) {
            int move;
            *out = registry->shots[idx];
            for (move = idx; move + 1 < registry->shot_count; move++) {
                registry->shots[move] = registry->shots[move + 1];
            }
            registry->shot_count--;
            return ST_OK;
        }
    }
    return ST_NO_SHOT;
}

int reg_shots_for(const Registry *registry, const char *athlete_id, Shot *out, int cap) {
    int idx;
    int found = 0;
    for (idx = 0; idx < registry->shot_count && found < cap; idx++) {
        if (strcmp(registry->shots[idx].athlete_id, athlete_id) == 0) {
            out[found] = registry->shots[idx];
            found++;
        }
    }
    return found;
}

int reg_all_athletes(const Registry *registry, Athlete *out, int cap) {
    int idx;
    int found = 0;
    for (idx = 0; idx < registry->athlete_count && found < cap; idx++) {
        out[found] = registry->athletes[idx];
        found++;
    }
    return found;
}
