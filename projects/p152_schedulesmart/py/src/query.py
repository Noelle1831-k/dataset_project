"""Read-only scans and predicates shared by analytics and the scheduler."""

HEAVY_MINUTES = 240
URGENT_PRIO = 4


def sum_durations(items):
    total = 0
    for task in items:
        total += task.dur
    return total


def sorted_durations(items):
    values = []
    for task in items:
        values.append(task.dur)
    values.sort()
    return values


def priority_counts(items):
    counts = [0, 0, 0, 0, 0]
    for task in items:
        level = task.prio
        if level < 1 or level > 5:
            continue
        counts[level - 1] += 1
    return counts


def tightest_slack(items):
    best_id = None
    best_slack = 0
    for task in items:
        slack = task.deadline * 480 - task.dur
        if best_id is None or slack < best_slack:
            best_id = task.tid
            best_slack = slack
        elif slack == best_slack and task.tid < best_id:
            best_id = task.tid
    return best_id, best_slack


def classify_load(items):
    heavy = 0
    urgent = 0
    for task in items:
        if task.dur >= HEAVY_MINUTES:
            heavy += 1
        if task.prio >= URGENT_PRIO:
            urgent += 1
    return heavy, urgent


def next_free_day(used, deadline, dur, capacity):
    day = 1
    while day <= deadline:
        if used[day] + dur <= capacity:
            return day
        day += 1
    return 0
