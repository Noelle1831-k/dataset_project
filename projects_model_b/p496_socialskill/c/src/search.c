#include "common.h"

i64 srch_compatibility(const User *left, const User *right) {
    i64 score = 0;
    int i;
    for (i = 0; i < SKILL_COUNT; ++i) {
        i64 a = dom_skill_pct(left->points[i], left->goals[i]);
        i64 b = dom_skill_pct(right->points[i], right->goals[i]);
        i64 delta = a > b ? a - b : b - a;
        score += BASIS - delta;
    }
    return score;
}

StatusCode srch_leaderboard(const Registry *registry, int skill, int limit, Lines *lines) {
    const User *ranked[MAX_USERS];
    int n = reg_count(registry);
    int i;
    int shown;
    if (n == 0) return ST_EMPTY;
    for (i = 0; i < n; ++i) ranked[i] = &registry->users[i];
    for (i = 0; i < n - 1; ++i) {
        int best = i;
        int j;
        for (j = i + 1; j < n; ++j) {
            i64 a = ranked[j]->points[skill];
            i64 b = ranked[best]->points[skill];
            if (a > b || (a == b && strcmp(ranked[j]->uid, ranked[best]->uid) < 0)) best = j;
        }
        if (best != i) {
            const User *swap = ranked[i];
            ranked[i] = ranked[best];
            ranked[best] = swap;
        }
    }
    shown = limit < n ? limit : n;
    for (i = 0; i < shown; ++i) {
        out_addf(lines, "RANK %d %s %" PRId64, i + 1, ranked[i]->uid,
                 ranked[i]->points[skill]);
    }
    return ST_OK;
}

StatusCode srch_match(const Registry *registry, const char *uid, Lines *lines) {
    const User *user = reg_at(registry, uid, &(StatusCode){ST_OK});
    const User *best = NULL;
    i64 best_score = 0;
    int i;
    if (user == NULL) return ST_NOUSER;
    for (i = 0; i < registry->count; ++i) {
        const User *peer = &registry->users[i];
        i64 score;
        if (strcmp(peer->uid, uid) == 0) continue;
        score = srch_compatibility(user, peer);
        if (best == NULL || score > best_score ||
            (score == best_score && strcmp(peer->uid, best->uid) < 0)) {
            best = peer;
            best_score = score;
        }
    }
    if (best == NULL) return ST_EMPTY;
    out_addf(lines, "MATCH %s score=%" PRId64 " peer_focus=%s",
             best->uid, best_score, best->focus);
    return ST_OK;
}
