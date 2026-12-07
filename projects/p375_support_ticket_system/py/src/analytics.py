"""Aggregate report construction for the STATS command."""

from parser import STATES
from ranking import score, sort_items


def mean_minutes(items):
    if not items:
        return 0
    total = 0
    for item in items:
        total += item.minutes
    return total // len(items)


def median_minutes(items):
    if not items:
        return 0
    values = sorted(item.minutes for item in items)
    return values[len(values) // 2]


def state_counts(items):
    counts = {}
    for state in STATES:
        counts[state] = 0
    for item in items:
        counts[item.state] += 1
    return counts


def build_stats(store):
    items = store.items
    lines = ["OK STATS %d" % len(items)]
    counts = state_counts(items)
    for state in STATES:
        lines.append("STATUS %s %d" % (state, counts[state]))
    for priority in range(1, 6):
        tally = 0
        for item in items:
            if item.priority == priority:
                tally += 1
        lines.append("PRIORITY %d %d" % (priority, tally))
    lines.append("MEAN_MINUTES %d" % mean_minutes(items))
    lines.append("MEDIAN_MINUTES %d" % median_minutes(items))
    if items:
        best = sort_items(items)[0]
        lines.append("MAX_SCORE %s %d" % (best.tid, score(best)))
    else:
        lines.append("MAX_SCORE - 0")
    unresolved = counts["OPEN"] + counts["PENDING"]
    lines.append("UNRESOLVED %d" % unresolved)
    escalations = 0
    for item in items:
        escalations += item.escalated
    lines.append("ESCALATED %d" % escalations)
    return lines
