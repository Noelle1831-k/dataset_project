"""Integer aggregate statistics and report line formatting."""

import store


def median_minutes(durations):
    if not durations:
        return 0
    durations.sort()
    size = len(durations)
    mid = size // 2
    if size % 2 == 1:
        return durations[mid]
    return (durations[mid - 1] + durations[mid]) // 2


def priority_histogram(tasks):
    hist = [0] * 6
    for task in tasks:
        hist[task.prio] += 1
    return hist


def conflicted_tasks(st):
    count = 0
    for task in st.values():
        if st.overlaps(task.start, task.dur, task.tid):
            count += 1
    return count


def utilization_bp(total):
    return total * 10000 // store.DAY_MIN


def stats_report(st):
    rows = st.values()
    count = len(rows)
    durations = []
    total = 0
    for task in rows:
        durations.append(task.dur)
        total += task.dur
    mean = 0
    if count > 0:
        mean = total // count
    median = median_minutes(durations)
    hist = priority_histogram(rows)
    parts = ["STATS", str(count), str(total), str(mean), str(median), str(utilization_bp(total))]
    parts.append(str(conflicted_tasks(st)))
    parts.append(str(st.free_minutes()))
    for bucket in hist:
        parts.append(str(bucket))
    return " ".join(parts)
