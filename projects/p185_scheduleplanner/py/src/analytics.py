"""Integer-only productivity aggregates and report formatting."""

import query
import store

PER_MILLE = 1000


def mean_duration(tasks):
    total = 0
    for task in tasks:
        total += task["dur"]
    if not tasks:
        return 0
    return total // len(tasks)


def median_duration(tasks):
    if not tasks:
        return 0
    durations = []
    for task in tasks:
        durations.append(task["dur"])
    durations.sort()
    return durations[(len(durations) - 1) // 2]


def planned_span(tasks):
    low = -1
    high = -1
    planned_minutes = 0
    for task in tasks:
        if task["status"] == store.STATUS_PLANNED:
            planned_minutes += task["dur"]
            if low < 0 or task["start"] < low:
                low = task["start"]
            if high < 0 or task["end"] > high:
                high = task["end"]
    if low < 0 or high <= low:
        return (0, 0)
    return (high - low, planned_minutes)


def utilization(tasks):
    span, planned_minutes = planned_span(tasks)
    if span <= 0:
        return 0
    return (planned_minutes * PER_MILLE) // span


def stats_line(state):
    tasks = state["tasks"]
    pending = query.count_status(state, store.STATUS_PENDING)
    planned = query.count_status(state, store.STATUS_PLANNED)
    done = query.count_status(state, store.STATUS_DONE)
    total_dur = 0
    for task in tasks:
        total_dur += task["dur"]
    span, _ = planned_span(tasks)
    row = "STATS %d %d %d %d %d %d %d %d %d" % (
        len(tasks),
        pending,
        planned,
        done,
        total_dur,
        mean_duration(tasks),
        median_duration(tasks),
        span,
        utilization(tasks),
    )
    return row


def report(state):
    lines = [stats_line(state)]
    lines.append(query.list_tasks(state)[0])
    lines.append("BEST " + str(len(state["tasks"])))
    return lines
