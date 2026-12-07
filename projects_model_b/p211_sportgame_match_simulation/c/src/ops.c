#include "common.h"

int64_t ops_roll(int64_t seed, int64_t tick, int side, int kind) {
    int64_t base = llabs(seed) * INT64_C(1103515245);
    int64_t step = tick * INT64_C(12345);
    return (base + step + (int64_t)side * 7 + (int64_t)kind * 13) % 1000;
}

int64_t ops_shot_chance(const DomMatch *match, int side) {
    int64_t weather_bonus;
    int64_t venue_bonus = 0;
    if (strcmp(match->weather, "CLEAR") == 0) {
        weather_bonus = 60;
    } else if (strcmp(match->weather, "RAIN") == 0) {
        weather_bonus = -40;
    } else {
        weather_bonus = -20;
    }
    if (strcmp(match->venue, "HOME") == 0 && side == SIDE_HOME) {
        venue_bonus = 30;
    }
    if (strcmp(match->venue, "AWAY") == 0 && side == SIDE_AWAY) {
        venue_bonus = 30;
    }
    return 180 + weather_bonus + venue_bonus;
}

static void act_shot(DomMatch *match, int side, int64_t roll, char *result,
                     size_t cap) {
    DomStats *stats = &match->stats[side];
    int64_t chance = ops_shot_chance(match, side);
    stats->shots += 1;
    if (roll < chance) {
        stats->goals += 1;
        stats->ontarget += 1;
        match->score[side] += 1;
        snprintf(result, cap, "GOAL");
    } else if (roll < chance + 250) {
        stats->ontarget += 1;
        snprintf(result, cap, "SAVED");
    } else {
        snprintf(result, cap, "OFF");
    }
}

static void act_pass(DomMatch *match, int side, int64_t roll, char *result,
                     size_t cap) {
    DomStats *stats = &match->stats[side];
    int64_t threshold = 700;
    stats->passes += 1;
    if (strcmp(match->weather, "CLEAR") == 0) {
        threshold += 40;
    } else if (strcmp(match->weather, "RAIN") == 0) {
        threshold -= 90;
    } else {
        threshold -= 60;
    }
    if (roll < threshold) {
        stats->completed += 1;
        snprintf(result, cap, "COMPLETE");
    } else {
        snprintf(result, cap, "INTERCEPTED");
    }
}

static void act_press(DomMatch *match, int side, int64_t roll, char *result,
                      size_t cap) {
    DomStats *stats = &match->stats[side];
    stats->presses += 1;
    if (roll < 421) {
        stats->turnovers += 1;
        snprintf(result, cap, "TAKEN");
    } else {
        snprintf(result, cap, "BEATEN");
    }
}

static void act_foul(DomMatch *match, int side, int64_t roll, char *result,
                     size_t cap) {
    DomStats *stats = &match->stats[side];
    stats->fouls += 1;
    if (roll < 81) {
        stats->red += 1;
        snprintf(result, cap, "RED");
    } else if (roll < 301) {
        stats->yellow += 1;
        snprintf(result, cap, "YELLOW");
    } else {
        snprintf(result, cap, "PLAYON");
    }
}

StatusCode ops_act(DomMatch *match, Journal *journal, int side, int kind,
                   char *result, size_t cap) {
    DomSnapshot snapshot = dom_snapshot(match);
    int64_t roll;
    if (!jrn_push(journal, match->mid, &snapshot)) {
        return ST_BAD_ARG;
    }
    match->tick += 1;
    roll = ops_roll(match->seed, match->tick, side, kind);
    if (kind == ACT_SHOT) {
        act_shot(match, side, roll, result, cap);
    } else if (kind == ACT_PASS) {
        act_pass(match, side, roll, result, cap);
    } else if (kind == ACT_PRESS) {
        act_press(match, side, roll, result, cap);
    } else {
        act_foul(match, side, roll, result, cap);
    }
    match->events += 1;
    return ST_OK;
}

int ops_undo(DomMatch *match, Journal *journal, int count) {
    return jrn_rollback(journal, match, count);
}
