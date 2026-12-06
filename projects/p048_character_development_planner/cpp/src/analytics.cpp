#include "app.hpp"

#include <string>

BuildStats compute_stats(const PlannerState &state) {
    BuildStats stats = {};
    int tier_counts[6] = {0, 0, 0, 0, 0, 0};
    for (const Skill &skill : state.skills) {
        if (skill.rank <= 0) {
            continue;
        }
        stats.learned += 1;
        stats.ranks += skill.rank;
        stats.invested += skill.cost * skill.rank;
        stats.power += skill.power * skill.rank;
        stats.tier_bonus += (skill.tier - 1) * 10 * skill.rank;
        tier_counts[skill.tier] += 1;
    }
    for (int tier = 1; tier <= 5; tier += 1) {
        if (tier_counts[tier] >= 2) {
            stats.synergy += tier * 5;
        }
    }
    stats.total = stats.power + stats.tier_bonus + stats.synergy;
    if (stats.invested > 0) {
        long long scaled = static_cast<long long>(stats.total) * 10000;
        stats.efficiency = static_cast<int>(scaled / stats.invested);
    }
    int best_score = -1;
    for (const Skill &skill : state.skills) {
        int score = skill.score();
        if (skill.rank > 0 &&
            (score > best_score ||
             (score == best_score && skill.id < stats.best))) {
            stats.best = skill.id;
            best_score = score;
        }
    }
    return stats;
}

std::string cmd_stats(const PlannerState &state,
                      const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    BuildStats stats = compute_stats(state);
    return "STATS level=" + std::to_string(state.level) +
           " xp=" + std::to_string(state.xp) +
           " sp=" + std::to_string(state.skill_points) +
           " learned=" + std::to_string(stats.learned) +
           " ranks=" + std::to_string(stats.ranks) +
           " invested=" + std::to_string(stats.invested) +
           " power=" + std::to_string(stats.power) +
           " tier_bonus=" + std::to_string(stats.tier_bonus) +
           " synergy=" + std::to_string(stats.synergy) +
           " total=" + std::to_string(stats.total) +
           " efficiency=" + std::to_string(stats.efficiency) +
           " best=" + std::to_string(stats.best);
}
