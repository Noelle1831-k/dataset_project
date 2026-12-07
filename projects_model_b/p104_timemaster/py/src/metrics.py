"""Statistical rollups and fixed-format report rendering."""
from domain import CAPACITY_PER_DAY


def lower_median(values):
    """Middle value for odd counts, floored mean of the pair for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def nearest_rank(values, pct):
    """Nearest-rank percentile with a 1-based rank, clamped to the sample."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    rank = (pct * size + 99) // 100
    index = rank - 1
    if index < 0:
        index = 0
    if index >= size:
        index = size - 1
    return ordered[index]


def build_report(tasks, scope_label, day_count):
    """Aggregate counters, utilization, efficiency and duration percentiles."""
    count = len(tasks)
    minutes = sum(task.dur for task in tasks)
    done = len([task for task in tasks if task.state == "done"])
    pending = len([task for task in tasks if task.state == "pending"])
    skipped = len([task for task in tasks if task.state == "skipped"])
    done_minutes = sum(task.dur for task in tasks if task.state == "done")
    capacity = CAPACITY_PER_DAY * day_count if day_count > 0 else CAPACITY_PER_DAY
    util = (done_minutes * 10000) // capacity if count else 0
    eff = (done * 10000) // count if count else 0
    durations = [task.dur for task in tasks]
    return {
        "scope": scope_label,
        "count": count,
        "minutes": minutes,
        "done": done,
        "pending": pending,
        "skipped": skipped,
        "util": util,
        "median": lower_median(durations),
        "p90": nearest_rank(durations, 90),
        "eff": eff,
    }


def render_report(stats):
    return ("OK REPORT scope=%s count=%d minutes=%d done=%d pending=%d skipped=%d "
            "util=%d median=%d p90=%d eff=%d"
            % (stats["scope"], stats["count"], stats["minutes"], stats["done"],
               stats["pending"], stats["skipped"], stats["util"],
               stats["median"], stats["p90"], stats["eff"]))
