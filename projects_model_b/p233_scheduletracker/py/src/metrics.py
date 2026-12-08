"""Integer statistical rollups and canonical report formatting."""

from domain import DAY_MINUTES
from search import best_task


def _sorted_durations(tasks):
    durations = []
    for task in tasks:
        durations.append(task.duration)
    durations.sort()
    return durations


def median_duration(sorted_durations):
    """Return the exact integer median, averaging the middle pair if needed."""
    count = len(sorted_durations)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_durations[middle]
    return (sorted_durations[middle - 1] + sorted_durations[middle]) // 2


def percentile_nearest_rank(sorted_values, numerator, denominator):
    """Compute a non-negative nearest-rank percentile without floats."""
    count = len(sorted_values)
    if count == 0:
        return 0
    rank = (numerator * count + denominator - 1) // denominator
    index = max(0, rank - 1)
    return sorted_values[index]


def count_conflicts(tasks):
    """Count unordered overlapping task pairs."""
    pairs = 0
    total = len(tasks)
    for left in range(total):
        for right in range(left + 1, total):
            if tasks[left].overlaps(tasks[right]):
                pairs += 1
    return pairs


def compute_metrics(tasks):
    """Build the complete integer-only report aggregate."""
    count = len(tasks)
    sorted_durations = _sorted_durations(tasks)
    minutes = sum(sorted_durations)
    mean = minutes // count if count else 0
    median = median_duration(sorted_durations)
    p90 = percentile_nearest_rank(sorted_durations, 9, 10)
    conflicts = count_conflicts(tasks)
    utilization = min(10000, minutes * 10000 // DAY_MINUTES) if count else 0
    top = best_task(tasks)
    top_id = top.task_id if top is not None else "-"
    return {
        "count": count,
        "minutes": minutes,
        "mean": mean,
        "median": median,
        "p90": p90,
        "conflicts": conflicts,
        "utilization": utilization,
        "top": top_id,
    }


def render_report(registry):
    """Render one canonical REPORT line for a repository state."""
    metrics = compute_metrics(registry.all_tasks())
    return ("REPORT tasks=%d minutes=%d mean=%d median=%d p90=%d "
            "conflicts=%d utilization_bps=%d top=%s" %
            (metrics["count"], metrics["minutes"], metrics["mean"],
             metrics["median"], metrics["p90"], metrics["conflicts"],
             metrics["utilization"], metrics["top"]))
