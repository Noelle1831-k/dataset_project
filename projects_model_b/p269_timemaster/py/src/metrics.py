"""Integer-only productivity rollups and canonical report formatting."""


def _median(values):
    """Return the exact lower median of a non-empty integer list."""
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _percentile(values, percent):
    """Select a nearest-rank percentile using a non-negative index."""
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


def compute_report(registry):
    """Summarize task states, budget use, and score distribution."""
    pending, active, done, planned, used = registry.totals()
    count = len(registry.tasks)
    remaining = registry.budget - used
    utilization = used * 10000 // registry.budget
    scores = [task.score for task in registry.tasks]
    priorities = [task.priority for task in registry.tasks]
    if scores:
        average = sum(scores) // count
        median = _median(scores)
        p90 = _percentile(scores, 90)
        maximum = max(scores)
    else:
        average = 0
        median = 0
        p90 = 0
        maximum = 0
    priority_median = _median(priorities) if priorities else 0
    return [
        "OK REPORT tasks=%d pending=%d active=%d done=%d" % (
            count, pending, active, done),
        "STAT planned=%d used=%d remaining=%d utilization_bp=%d" % (
            planned, used, remaining, utilization),
        "SCORE avg=%d median=%d p90=%d max=%d priority_median=%d" % (
            average, median, p90, maximum, priority_median),
    ]
