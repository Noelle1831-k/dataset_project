"""Aggregate productivity statistics and report formatting."""

import query
import store


def duration_stats(tasks):
    durations = []
    for task in tasks:
        durations.append(task["duration"])
    durations.sort()
    return durations


def median_of(durations):
    n = len(durations)
    if n == 0:
        return 0
    if n % 2 == 1:
        return durations[n // 2]
    left = durations[n // 2 - 1]
    right = durations[n // 2]
    return (left + right) // 2


def busiest_slot(tasks):
    slots = []
    for task in tasks:
        slots.append(task["slot"])
    slots.sort()
    best_slot = -1
    best_freq = 0
    index = 0
    while index < len(slots):
        slot = slots[index]
        run = 0
        while index < len(slots) and slots[index] == slot:
            run += 1
            index += 1
        if run > best_freq:
            best_freq = run
            best_slot = slot
    return best_slot, best_freq


def priority_histogram(tasks):
    counts = [0, 0, 0, 0, 0]
    for task in tasks:
        level = task["priority"]
        if 1 <= level <= 5:
            counts[level - 1] += 1
    return counts


def stats_lines(db):
    tasks = store.all_tasks(db)
    total = 0
    for task in tasks:
        total += task["duration"]
    lines = []
    lines.append("STATS %d" % len(tasks))
    lines.append("TOTAL %d" % total)
    mean = 0
    if len(tasks) > 0:
        mean = total // len(tasks)
    lines.append("MEAN %d" % mean)
    durations = duration_stats(tasks)
    lines.append("MEDIAN %d" % median_of(durations))
    spread = 0
    if len(durations) > 0:
        spread = durations[-1] - durations[0]
    lines.append("SPREAD %d" % spread)
    slot, freq = busiest_slot(tasks)
    lines.append("BUSIEST %d %d" % (slot, freq))
    lines.append("OVERLAP %d" % query.overlap_pairs(db))
    lines.append("LOAD %d" % (total * 10000 // 1440))
    counts = priority_histogram(tasks)
    lines.append("PRIORITY %d %d %d %d %d" % (counts[0], counts[1], counts[2], counts[3], counts[4]))
    return lines
