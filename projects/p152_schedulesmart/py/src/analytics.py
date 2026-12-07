"""Integer aggregate statistics and report formatting."""

from query import classify_load, priority_counts, sorted_durations, sum_durations, tightest_slack
from store import DAY_CAPACITY


def median_of(values):
    size = len(values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    lower = values[middle - 1]
    upper = values[middle]
    return (lower + upper) // 2


def days_required(total):
    return (total + DAY_CAPACITY - 1) // DAY_CAPACITY


def stats_lines(items):
    count = len(items)
    if count == 0:
        return ["STATS 0 0 0 0", "PRIO 0 0 0 0 0", "CAP 0 none 0", "LOAD 0 0"]
    total = sum_durations(items)
    mean = total // count
    median = median_of(sorted_durations(items))
    counts = priority_counts(items)
    days = days_required(total)
    heavy, urgent = classify_load(items)
    best_id, best_slack = tightest_slack(items)
    lines = []
    lines.append("STATS %d %d %d %d" % (count, total, mean, median))
    lines.append("PRIO %d %d %d %d %d" % (counts[0], counts[1], counts[2], counts[3], counts[4]))
    lines.append("CAP %d %s %d" % (days, best_id, best_slack))
    lines.append("LOAD %d %d" % (heavy, urgent))
    return lines
