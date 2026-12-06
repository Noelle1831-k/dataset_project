"""Aggregate build statistics with exact integer basis-point efficiency."""

from ranking import skill_score


def compute_stats(state):
    invested = 0
    base = 0
    tier_bonus = 0
    total_ranks = 0
    learned = 0
    tier_counts = [0, 0, 0, 0, 0, 0]
    for skill in state.skills:
        if skill.rank <= 0:
            continue
        learned += 1
        total_ranks += skill.rank
        invested += skill.cost * skill.rank
        base += skill.power * skill.rank
        tier_bonus += (skill.tier - 1) * 10 * skill.rank
        tier_counts[skill.tier] += 1
    synergy = 0
    for tier in range(1, 6):
        if tier_counts[tier] >= 2:
            synergy += tier * 5
    total = base + tier_bonus + synergy
    efficiency = 0
    if invested > 0:
        efficiency = total * 10000 // invested
    best_id = 0
    best_score = -1
    for skill in state.skills:
        score = skill_score(skill)
        if skill.rank > 0 and (score > best_score or
                              (score == best_score and skill.skill_id < best_id)):
            best_id = skill.skill_id
            best_score = score
    return {
        "learned": learned, "ranks": total_ranks, "invested": invested,
        "power": base, "tier_bonus": tier_bonus, "synergy": synergy,
        "total": total, "efficiency": efficiency, "best": best_id,
    }


def cmd_stats(state, args):
    if len(args) != 0:
        return "ERR ARGS"
    stats = compute_stats(state)
    return ("STATS level=%d xp=%d sp=%d learned=%d ranks=%d invested=%d "
            "power=%d tier_bonus=%d synergy=%d total=%d efficiency=%d best=%d" % (
                state.level, state.xp, state.skill_points, stats["learned"],
                stats["ranks"], stats["invested"], stats["power"],
                stats["tier_bonus"], stats["synergy"], stats["total"],
                stats["efficiency"], stats["best"]))
