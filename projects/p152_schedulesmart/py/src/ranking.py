"""Composite scoring, deterministic ordering and earliest-deadline-first packing."""

from query import next_free_day
from store import DAY_CAPACITY, HORIZON_DAYS

DURATION_LIMIT = 1440


def composite_score(task):
    urgency = HORIZON_DAYS - task.deadline
    room = DURATION_LIMIT - task.dur
    return task.prio * 100000 + urgency * 100 + room


def urgency_key(task):
    return (task.deadline, -task.prio, task.tid)


def ranked(items, limit):
    scored = []
    for task in items:
        scored.append((composite_score(task), task.tid))
    scored.sort(key=lambda pair: (-pair[0], pair[1]))
    return scored[:limit]


def plan(items, capacity=DAY_CAPACITY):
    candidates = list(items)
    candidates.sort(key=urgency_key)
    used = [0] * (HORIZON_DAYS + 2)
    assignments = []
    late = []
    for task in candidates:
        day = next_free_day(used, task.deadline, task.dur, capacity)
        if day == 0:
            late.append(task)
            continue
        start = used[day] + 1
        end = start + task.dur - 1
        used[day] += task.dur
        assignments.append((day, start, end, task.tid))
    assignments.sort(key=lambda row: (row[0], row[1], row[3]))
    late.sort(key=lambda task: (task.deadline, task.tid))
    used_days = 0
    for day in range(1, HORIZON_DAYS + 1):
        if used[day] > 0:
            used_days += 1
    return assignments, late, used_days
