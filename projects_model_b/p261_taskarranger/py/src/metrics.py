"""Integer statistics rollups and fixed REPORT formatting."""


def compute_metrics(tasks):
    """Return counts, duration, lower median, and nearest-rank p90."""
    priorities = sorted(task.priority for task in tasks)
    total = len(tasks)
    duration = sum(task.duration for task in tasks)
    pending = sum(1 for task in tasks if task.status == "PENDING")
    planned = total - pending
    if total == 0:
        average, median, p90 = 0, 0, 0
    else:
        average = sum(priorities) // total
        median = priorities[(total - 1) // 2]
        rank = (90 * total + 99) // 100
        p90 = priorities[rank - 1]
    return {
        "total": total, "pending": pending, "planned": planned,
        "duration": duration, "average": average,
        "median": median, "p90": p90,
    }


def report_lines(tasks):
    """Render a stable three-line statistical summary."""
    metrics = compute_metrics(tasks)
    return [
        "REPORT total=%d pending=%d planned=%d" %
        (metrics["total"], metrics["pending"], metrics["planned"]),
        "DURATION total=%d" % metrics["duration"],
        "PRIORITY avg=%d median=%d p90=%d" %
        (metrics["average"], metrics["median"], metrics["p90"]),
    ]
