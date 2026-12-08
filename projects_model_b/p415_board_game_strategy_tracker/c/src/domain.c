#include "common.h"

static int clamp_meter(int value) {
    if (value < 0) return 0;
    if (value > 100) return 100;
    return value;
}

Strategy dom_create(const char *id, int arch, int risk, int focus) {
    Strategy strategy;
    memset(&strategy, 0, sizeof(strategy));
    snprintf(strategy.id, sizeof(strategy.id), "%s", id);
    strategy.archetype = arch;
    strategy.risk = risk;
    strategy.focus = focus;
    return strategy;
}

void dom_apply(Strategy *strategy, int action, int tile, int value) {
    int points = value;
    int drisk, dfocus, bonus = 0;
    if (action == ACT_CLAIM) {
        points += tile / 8; drisk = -1; dfocus = 1;
    } else if (action == ACT_BUILD) {
        points += 2 * value + 5; drisk = -2; dfocus = 2;
    } else if (action == ACT_STRIKE) {
        points += 3 * value + tile % 6 + 5; drisk = 3; dfocus = -1;
    } else {
        points += strategy->focus / 4 + strategy->risk / 5 + 4; drisk = -1; dfocus = 1;
    }
    if (strategy->archetype == ARCH_RUSH && action == ACT_STRIKE) bonus = 5;
    if (strategy->archetype == ARCH_CONTROL && action == ACT_ADAPT) bonus = 3;
    if (strategy->archetype == ARCH_ECON && action == ACT_BUILD) bonus = 4;
    if (strategy->archetype == ARCH_HYBRID) bonus = 2;
    strategy->score += points + bonus;
    strategy->risk = clamp_meter(strategy->risk + drisk);
    strategy->focus = clamp_meter(strategy->focus + dfocus);
    strategy->moves += 1;
}

Snapshot dom_snapshot(const Strategy *strategy) {
    Snapshot snap;
    snap.score = strategy->score;
    snap.risk = strategy->risk;
    snap.focus = strategy->focus;
    snap.moves = strategy->moves;
    return snap;
}

void dom_restore(Strategy *strategy, Snapshot snap) {
    strategy->score = snap.score;
    strategy->risk = snap.risk;
    strategy->focus = snap.focus;
    strategy->moves = snap.moves;
}

const char *dom_arch_name(int arch) {
    if (arch == ARCH_RUSH) return "RUSH";
    if (arch == ARCH_CONTROL) return "CONTROL";
    if (arch == ARCH_ECON) return "ECON";
    return "HYBRID";
}

const char *dom_grade(int score) {
    if (score >= 120) return "S";
    if (score >= 80) return "A";
    if (score >= 40) return "B";
    if (score >= 10) return "C";
    return "D";
}
