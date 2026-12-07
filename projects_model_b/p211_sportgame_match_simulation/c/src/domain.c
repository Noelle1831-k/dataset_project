#include "common.h"

int dom_side_index(const char *side) {
    if (side != NULL && strcmp(side, "home") == 0) {
        return SIDE_HOME;
    }
    if (side != NULL && strcmp(side, "away") == 0) {
        return SIDE_AWAY;
    }
    return -1;
}

int dom_kind_index(const char *kind) {
    if (kind == NULL) {
        return -1;
    }
    if (strcmp(kind, "shot") == 0) {
        return ACT_SHOT;
    }
    if (strcmp(kind, "pass") == 0) {
        return ACT_PASS;
    }
    if (strcmp(kind, "press") == 0) {
        return ACT_PRESS;
    }
    if (strcmp(kind, "foul") == 0) {
        return ACT_FOUL;
    }
    return -1;
}

const char *dom_side_name(int side) {
    return side == SIDE_AWAY ? "away" : "home";
}

bool dom_valid_venue(const char *venue) {
    if (venue == NULL) {
        return false;
    }
    return strcmp(venue, "HOME") == 0 || strcmp(venue, "AWAY") == 0 ||
           strcmp(venue, "NEUTRAL") == 0;
}

bool dom_valid_weather(const char *weather) {
    if (weather == NULL) {
        return false;
    }
    return strcmp(weather, "CLEAR") == 0 || strcmp(weather, "RAIN") == 0 ||
           strcmp(weather, "WIND") == 0;
}

void dom_match_init(DomMatch *match, const char *mid, const char *home,
                    const char *away, const char *venue, const char *weather,
                    int64_t seed) {
    memset(match, 0, sizeof(*match));
    snprintf(match->mid, sizeof(match->mid), "%s", mid);
    snprintf(match->home, sizeof(match->home), "%s", home);
    snprintf(match->away, sizeof(match->away), "%s", away);
    snprintf(match->venue, sizeof(match->venue), "%s", venue);
    snprintf(match->weather, sizeof(match->weather), "%s", weather);
    match->seed = seed;
    match->tick = 0;
    match->score[SIDE_HOME] = 0;
    match->score[SIDE_AWAY] = 0;
    match->events = 0;
    match->undos = 0;
}

DomSnapshot dom_snapshot(const DomMatch *match) {
    DomSnapshot snapshot;
    snapshot.tick = match->tick;
    snapshot.score[0] = match->score[0];
    snapshot.score[1] = match->score[1];
    snapshot.stats[0] = match->stats[0];
    snapshot.stats[1] = match->stats[1];
    snapshot.events = match->events;
    return snapshot;
}

void dom_restore(DomMatch *match, const DomSnapshot *snapshot) {
    match->tick = snapshot->tick;
    match->score[0] = snapshot->score[0];
    match->score[1] = snapshot->score[1];
    match->stats[0] = snapshot->stats[0];
    match->stats[1] = snapshot->stats[1];
    match->events = snapshot->events;
    match->undos += 1;
}
