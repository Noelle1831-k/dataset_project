#include "common.h"

static const char *MODE_NAMES[] = {"LENIENT", "STANDARD", "STRICT"};
static const int64_t MODE_WEIGHTS[] = {1, 2, 3};
static const char *FLAG_NAMES[] = {"FOUL", "OFFSIDE", "CARD", "TIME", "GOAL"};
static const int64_t FLAG_PENALTIES[] = {60, 40, 225, 30, 0};

void dom_clamp(DomTeam *team) {
    if (team->discipline < 0) {
        team->discipline = 0;
    }
    if (team->discipline > 10000) {
        team->discipline = 10000;
    }
}

int64_t dom_mode_weight(const char *mode) {
    int i;
    if (mode == NULL) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (strcmp(MODE_NAMES[i], mode) == 0) {
            return MODE_WEIGHTS[i];
        }
    }
    return 0;
}

bool dom_penalty(const char *kind, const char *mode, int64_t *out) {
    int i;
    if (kind == NULL) {
        return false;
    }
    for (i = 0; i < 5; i++) {
        if (strcmp(FLAG_NAMES[i], kind) == 0) {
            *out = FLAG_PENALTIES[i] * dom_mode_weight(mode);
            return true;
        }
    }
    return false;
}

bool dom_build(const char *home, const char *away, const char *mode, DomMatch *out) {
    DomTeam homeTeam;
    DomTeam awayTeam;
    if (home == NULL || away == NULL || mode == NULL) {
        return false;
    }
    if (strcmp(home, away) == 0 || dom_mode_weight(mode) == 0) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    strncpy(out->home, home, NAME_CAP - 1);
    strncpy(out->away, away, NAME_CAP - 1);
    strncpy(out->mode, mode, MODE_CAP - 1);
    memset(&homeTeam, 0, sizeof(homeTeam));
    memset(&awayTeam, 0, sizeof(awayTeam));
    strncpy(homeTeam.ident, home, NAME_CAP - 1);
    strncpy(awayTeam.ident, away, NAME_CAP - 1);
    out->teams[0] = homeTeam;
    out->teams[1] = awayTeam;
    return true;
}

void dom_snapshot(const DomMatch *match, JrSnapshot *snap) {
    snap->tick = match->tick;
    snap->alerts = match->alerts;
    snap->flags = match->flags;
    snap->fouls = match->fouls;
    snap->cards = match->cards;
    snap->goals = match->goals;
    memcpy(snap->teams, match->teams, sizeof(snap->teams));
}

void dom_restore(DomMatch *match, const JrSnapshot *snap) {
    match->tick = snap->tick;
    match->alerts = snap->alerts;
    match->flags = snap->flags;
    match->fouls = snap->fouls;
    match->cards = snap->cards;
    match->goals = snap->goals;
    memcpy(match->teams, snap->teams, sizeof(match->teams));
}

DomTeam *dom_home(DomMatch *match) {
    return &match->teams[0];
}

DomTeam *dom_away(DomMatch *match) {
    return &match->teams[1];
}
