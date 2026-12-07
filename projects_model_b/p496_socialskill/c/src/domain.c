#include "common.h"

const char *const SKILL_NAMES[SKILL_COUNT] = {
    "communication", "empathy", "listening", "teamwork"
};

int dom_skill_index(const char *raw) {
    int i;
    for (i = 0; i < SKILL_COUNT; ++i) {
        if (strcmp(raw, SKILL_NAMES[i]) == 0) return i;
    }
    return -1;
}

void dom_create_user(User *user, const char *uid, const char *name, int focus) {
    int i;
    memset(user, 0, sizeof(User));
    snprintf(user->uid, sizeof(user->uid), "%s", uid);
    snprintf(user->name, sizeof(user->name), "%s", name);
    snprintf(user->focus, sizeof(user->focus), "%s", SKILL_NAMES[focus]);
    for (i = 0; i < SKILL_COUNT; ++i) {
        user->points[i] = 0;
        user->goals[i] = DEFAULT_GOAL;
    }
}

i64 dom_skill_pct(i64 points, i64 goal) {
    i64 pct = points * BASIS / goal;
    return pct > BASIS ? BASIS : pct;
}

i64 dom_total_points(const User *user) {
    int i;
    i64 total = 0;
    for (i = 0; i < SKILL_COUNT; ++i) total += user->points[i];
    return total;
}

i64 dom_total_goal(const User *user) {
    int i;
    i64 total = 0;
    for (i = 0; i < SKILL_COUNT; ++i) total += user->goals[i];
    return total;
}

const char *dom_level(i64 total) {
    if (total < 100) return "novice";
    if (total < 250) return "developing";
    if (total < 500) return "capable";
    return "confident";
}

int dom_weakest_index(const User *user, i64 *pct) {
    int best = 0;
    int i;
    i64 best_pct = dom_skill_pct(user->points[0], user->goals[0]);
    for (i = 1; i < SKILL_COUNT; ++i) {
        i64 current = dom_skill_pct(user->points[i], user->goals[i]);
        if (current < best_pct) {
            best = i;
            best_pct = current;
        }
    }
    *pct = best_pct;
    return best;
}
