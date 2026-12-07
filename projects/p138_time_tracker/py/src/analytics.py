"""Aggregate statistics and report formatting."""

from store import usage_bps


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        return ordered[size // 2]
    low = ordered[size // 2 - 1]
    high = ordered[size // 2]
    return (low + high) // 2


def count_over(store):
    total = 0
    for task in store.ordered():
        if task.budget > 0 and usage_bps(task) >= 10000:
            total += 1
    return total


def count_alerts(store):
    total = 0
    for task in store.ordered():
        for at in task.alarms:
            if at <= task.elapsed:
                total += 1
    return total


def run_stats(store, args):
    if args:
        return (False, "ERR ARGS")
    tasks = store.ordered()
    count = len(tasks)
    total = 0
    running = 0
    for task in tasks:
        total += task.elapsed
        if task.since >= 0:
            running += 1
    values = []
    for task in tasks:
        values.append(task.elapsed)
    mean = total // count if count > 0 else 0
    median = median_of(values)
    peak = max(values) if values else 0
    line = "STATS n=%d total=%d mean=%d median=%d max=%d running=%d over=%d alerts=%d" % (
        count, total, mean, median, peak, running, count_over(store), count_alerts(store))
    return (True, line)
