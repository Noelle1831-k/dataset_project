"""Integer-only aggregate statistics for the scheduler."""


def lower_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def completion_pct(target, logged):
    if target <= 0:
        return 0
    return (logged * 100) // target


def average_priority(total, count):
    if count <= 0:
        return 0
    return total // count


def summarize(store):
    count = store.count()
    target = store.target_total()
    logged = store.logged_total()
    pct = completion_pct(target, logged)
    avg_priority = average_priority(store.priority_total(), count)
    median = lower_median(store.minutes_histogram())
    return {
        "count": count,
        "target": target,
        "logged": logged,
        "pct": pct,
        "avg_priority": avg_priority,
        "median": median,
    }


def format_stats(summary):
    fields = [
        "STATS",
        str(summary["count"]),
        str(summary["target"]),
        str(summary["logged"]),
        str(summary["pct"]),
        str(summary["avg_priority"]),
        str(summary["median"]),
    ]
    return " ".join(fields)
