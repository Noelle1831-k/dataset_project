"""Aggregate statistics and deterministic report formatting."""

from mutations import ready_count
from query import active_count, sorted_users

SKILL_COUNT = 3


def mean_of(values, count):
    """Integer floor average; an empty population yields zero."""
    if count == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // count


def stat_totals(store):
    """Sum minutes and xp across the table."""
    minutes = 0
    xp = 0
    for user in store.users:
        minutes += user.minutes
        xp += user.xp
    return minutes, xp


def leader_of(store):
    """Highest total score, ties broken by the lexicographically smallest uid."""
    best_id = "-"
    best_total = 0
    for user in sorted_users(store):
        total = user.total_score()
        if total > best_total:
            best_total = total
            best_id = user.uid
    return best_id, best_total


def goal_totals(store):
    """Achieved versus defined goals across all members."""
    achieved = 0
    defined = 0
    for user in store.users:
        achieved += ready_count(user)
        for skill in range(SKILL_COUNT):
            if user.goals[skill] > 0:
                defined += 1
    return achieved, defined


def stats_report(store, history_depth):
    """Seven line deterministic report consumed by the CLI."""
    lines = []
    count = store.count()
    lines.append("USERS " + str(count))
    minutes, xp = stat_totals(store)
    lines.append("MINUTES " + str(minutes))
    lines.append("XP " + str(xp))
    leader_id, leader_total = leader_of(store)
    lines.append("LEADER " + leader_id + " " + str(leader_total))
    avgs = []
    for skill in range(SKILL_COUNT):
        values = [user.scores[skill] for user in store.users]
        avgs.append(mean_of(values, count))
    lines.append("AVG " + " ".join(str(value) for value in avgs))
    achieved, defined = goal_totals(store)
    lines.append("GOALS " + str(achieved) + " " + str(defined))
    active = [active_count(store, skill) for skill in range(SKILL_COUNT)]
    lines.append("ACTIVE " + " ".join(str(value) for value in active))
    lines.append("HISTORY " + str(history_depth))
    return lines
