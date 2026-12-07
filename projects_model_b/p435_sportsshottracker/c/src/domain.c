#include "common.h"

const char *const SPORTS[SPORT_COUNT] = {"basketball", "hockey", "soccer"};
const char *const SHOT_TYPES[SHOT_TYPE_COUNT] = {"two", "three", "free", "lateral", "penalty"};
const char *const OUTCOMES[OUTCOME_COUNT] = {"made", "missed"};
const char *const ZONES[ZONE_COUNT] = {"rim", "short", "mid", "long", "deep"};
const char *const METRICS[METRIC_COUNT] = {"acc", "made", "volume"};

static void dom_copy(char *dest, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dest, src, len);
    dest[len] = '\0';
}

void dom_set_athlete(Athlete *athlete, const char *id, const char *name, const char *sport) {
    dom_copy(athlete->id, ID_CAP, id);
    dom_copy(athlete->name, NAME_CAP, name);
    dom_copy(athlete->sport, SPORT_CAP, sport);
}

void dom_set_shot(Shot *shot, int64_t shot_id, const char *athlete_id, const char *shot_type,
                  int64_t dist, const char *outcome) {
    shot->shot_id = shot_id;
    dom_copy(shot->athlete_id, ID_CAP, athlete_id);
    dom_copy(shot->shot_type, TYPE_CAP, shot_type);
    shot->dist = dist;
    dom_copy(shot->outcome, OUTCOME_CAP, outcome);
}

int dom_zone_index(int64_t dist) {
    int64_t index = dist / 150;
    if (index < 0) {
        index = 0;
    }
    if (index > 4) {
        index = 4;
    }
    return (int)index;
}

const char *dom_zone_of(int64_t dist) {
    return ZONES[dom_zone_index(dist)];
}

bool dom_is_made(const Shot *shot) {
    return strcmp(shot->outcome, "made") == 0;
}
