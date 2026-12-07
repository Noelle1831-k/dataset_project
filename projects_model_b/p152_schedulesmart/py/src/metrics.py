"""Integer statistical rollups and canonical report formatting."""


def percentile_index(count, percent):
    """Index of the nearest-rank sample below a percentile."""
    if count <= 0:
        return 0
    return (count - 1) * percent // 100


def summarize(tasks):
    """Compute totals, integer means/median, p90, and high-priority count."""
    total = len(tasks)
    if total == 0:
        return {"total": 0, "mean_duration": 0, "median_duration": 0,
                "mean_priority": 0, "p90_priority": 0, "high_priority": 0}
    durations = sorted(task.duration for task in tasks)
    priorities = sorted(task.priority for task in tasks)
    duration_sum = sum(durations)
    priority_sum = sum(task.priority for task in tasks)
    median = durations[total // 2]
    if total % 2 == 0:
        median = (durations[total // 2 - 1] + durations[total // 2]) // 2
    p90 = priorities[percentile_index(total, 90)]
    high = 0
    for task in tasks:
        if task.priority >= 80:
            high += 1
    return {"total": total, "mean_duration": duration_sum // total,
            "median_duration": median, "mean_priority": priority_sum // total,
            "p90_priority": p90, "high_priority": high}


def render_report(stats):
    """Render one stable, space-separated report line."""
    return ("REPORT total=%d mean_duration=%d median_duration=%d "
            "mean_priority=%d p90_priority=%d high_priority=%d") % (
        stats["total"], stats["mean_duration"], stats["median_duration"],
        stats["mean_priority"], stats["p90_priority"], stats["high_priority"])
