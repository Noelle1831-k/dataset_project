#include "app.h"

BuildStats compute_stats(const PlannerState *state) {
    BuildStats stats;
    memset(&stats, 0, sizeof(stats));
    int tier_counts[6] = {0, 0, 0, 0, 0, 0};
    for (int index = 0; index < state->count; index += 1) {
        const Skill *skill = &state->skills[index];
        if (skill->rank <= 0) {
            continue;
        }
        stats.learned += 1;
        stats.ranks += skill->rank;
        stats.invested += skill->cost * skill->rank;
        stats.power += skill->power * skill->rank;
        stats.tier_bonus += (skill->tier - 1) * 10 * skill->rank;
        tier_counts[skill->tier] += 1;
    }
    for (int tier = 1; tier <= 5; tier += 1) {
        if (tier_counts[tier] >= 2) {
            stats.synergy += tier * 5;
        }
    }
    stats.total = stats.power + stats.tier_bonus + stats.synergy;
    if (stats.invested > 0) {
        long long scaled = (long long)stats.total * 10000;
        stats.efficiency = (int)(scaled / stats.invested);
    }
    int best_score = -1;
    for (int index = 0; index < state->count; index += 1) {
        const Skill *skill = &state->skills[index];
        int score = skill_score(skill);
        if (skill->rank > 0 &&
            (score > best_score ||
             (score == best_score && skill->id < stats.best))) {
            stats.best = skill->id;
            best_score = score;
        }
    }
    return stats;
}

void cmd_stats(const PlannerState *state,
               char words[][MAX_TOKEN], int count) {
    (void)words;
    if (count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    BuildStats stats = compute_stats(state);
    printf("STATS level=%d xp=%d sp=%d learned=%d ranks=%d invested=%d ",
           state->level, state->xp, state->skill_points, stats.learned,
           stats.ranks, stats.invested);
    printf("power=%d tier_bonus=%d synergy=%d total=%d efficiency=%d best=%d\n",
           stats.power, stats.tier_bonus, stats.synergy, stats.total,
           stats.efficiency, stats.best);
}
