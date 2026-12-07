"""Aggregate statistics over the live task set."""

from store import MAX_TASKS


def compute_stats(store):
    """Collect count, duration totals, floor mean/median and priority extremes."""
    tasks = []
    for tid in store.sorted_ids():
        tasks.append(store.get(tid))
    count = len(tasks)
    if count == 0:
        return {
            "count": 0,
            "total": 0,
            "mean": 0,
            "median": 0,
            "dur_max": 0,
            "dur_min": 0,
            "prio_max": 0,
            "deadline_min": 0,
            "deps": 0,
        }
    total = 0
    dep_total = 0
    dur_max = 0
    dur_min = tasks[0].dur
    prio_max = 0
    deadline_min = tasks[0].deadline
    durations = []
    for task in tasks:
        total += task.dur
        durations.append(task.dur)
        dep_total += len(task.deps)
        if task.dur > dur_max:
            dur_max = task.dur
        if task.dur < dur_min:
            dur_min = task.dur
        if task.prio > prio_max:
            prio_max = task.prio
        if task.deadline < deadline_min:
            deadline_min = task.deadline
    durations.sort()
    mean = total // count
    mid = count // 2
    if count % 2 == 1:
        median = durations[mid]
    else:
        median = (durations[mid - 1] + durations[mid]) // 2
    stats = {}
    stats["count"] = count
    stats["total"] = total
    stats["mean"] = mean
    stats["median"] = median
    stats["dur_max"] = dur_max
    stats["dur_min"] = dur_min
    stats["prio_max"] = prio_max
    stats["deadline_min"] = deadline_min
    stats["deps"] = dep_total
    return stats


def render_stats(store):
    stats = compute_stats(store)
    return (
        "STATS count=%d total=%d mean=%d median=%d dur_max=%d dur_min=%d "
        "prio_max=%d deadline_min=%d deps=%d"
        % (
            stats["count"],
            stats["total"],
            stats["mean"],
            stats["median"],
            stats["dur_max"],
            stats["dur_min"],
            stats["prio_max"],
            stats["deadline_min"],
            stats["deps"],
        )
    )


def handle_stats(store, raw):
    if len(raw) != 0:
        return ["ERR SYNTAX"]
    return [render_stats(store)]
