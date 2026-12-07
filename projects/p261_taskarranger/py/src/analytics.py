"""Aggregate day statistics with integer-only means and basis-point load."""

from parser import CATEGORIES, DAY_MINUTES


def category_totals(tasks):
    counts = {}
    minutes = {}
    for name in CATEGORIES:
        counts[name] = 0
        minutes[name] = 0
    for task in tasks:
        counts[task.category] += 1
        minutes[task.category] += task.duration
    return counts, minutes


def mean_priority(sum_priority, total):
    if total <= 0:
        return 0
    return (sum_priority * 100) // total


def utilisation(used):
    return (used * 10000) // DAY_MINUTES


def stats_lines(store):
    tasks = store.ordered()
    total = len(tasks)
    scheduled = [task for task in tasks if task.start >= 0]
    used = 0
    sum_priority = 0
    for task in tasks:
        sum_priority += task.priority
    for task in scheduled:
        used += task.duration
    counts, minutes = category_totals(tasks)
    lines = [
        "STATS %d" % total,
        "SCHED %d" % len(scheduled),
        "USED %d" % used,
        "IDLE %d" % (DAY_MINUTES - used),
        "PRIO %d %d" % (sum_priority, mean_priority(sum_priority, total)),
        "UTIL %d" % utilisation(used),
    ]
    for name in CATEGORIES:
        if counts[name] > 0:
            lines.append("CAT %s %d %d" % (name, counts[name], minutes[name]))
    return lines


def render_stats(store):
    return stats_lines(store)
