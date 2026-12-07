"""Integer statistical rollups and canonical report formatting."""

from domain import STATUS_ACTIVE, STATUS_DONE, STATUS_PENDING


def mean_of(values):
    """Floor mean of a non-empty sample, zero for an empty one."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_of(values):
    """Lower-middle median over an ascending copy of the sample."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def p90_of(values):
    """Ninety-percentile by fixed index, clamped to the final element."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * 90) // 100
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def count_status(tasks, wanted):
    """Count tasks whose derived workflow status equals the target."""
    total = 0
    for task in tasks:
        if task.status() == wanted:
            total += 1
    return total


def report_lines(registry):
    """Build the four fixed REPORT lines from live registry aggregates."""
    tasks = registry.tasks()
    planned, span = registry.totals()
    pri = [task.pri for task in tasks]
    dur = [task.dur for task in tasks]
    dur_mean = mean_of(dur)
    outliers = 0
    for value in dur:
        if value > dur_mean * 2:
            outliers += 1
    rate = 0 if span == 0 else planned * 10000 // span
    lines = [
        "REPORT count=%d done=%d active=%d pending=%d"
        % (len(tasks), count_status(tasks, STATUS_DONE),
           count_status(tasks, STATUS_ACTIVE), count_status(tasks, STATUS_PENDING)),
        "PRI mean=%d median=%d p90=%d"
        % (mean_of(pri), median_of(pri), p90_of(pri)),
        "DUR mean=%d median=%d p90=%d outliers=%d"
        % (dur_mean, median_of(dur), p90_of(dur), outliers),
        "UTIL planned=%d span=%d rate=%d" % (planned, span, rate),
    ]
    return lines
