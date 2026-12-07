"""Integer aggregate statistics and report formatting."""

import store


def median_duration(st):
    durations = []
    for task in st.tasks.values():
        durations.append(task.duration)
    if len(durations) == 0:
        return 0
    durations.sort()
    return durations[(len(durations) - 1) // 2]


def mean_priority(st):
    total = 0
    count = 0
    for task in st.tasks.values():
        total += task.priority
        count += 1
    if count == 0:
        return 0
    return total // count


def utilisation_bp(booked, capacity):
    if capacity <= 0:
        return 0
    return booked * 10000 // capacity


def stats_line(st):
    scheduled = 0
    pending = 0
    booked = 0
    late = 0
    for task in st.tasks.values():
        if task.start < 0:
            pending += 1
            continue
        scheduled += 1
        booked += task.duration
        if task.start + task.duration > task.deadline:
            late += 1
    capacity = store.usable_capacity(st)
    util = utilisation_bp(booked, capacity)
    mean_pri = mean_priority(st)
    med_dur = median_duration(st)
    return "STATS scheduled=%d pending=%d booked=%d capacity=%d util=%d mean_pri=%d med_dur=%d late=%d" % (
        scheduled,
        pending,
        booked,
        capacity,
        util,
        mean_pri,
        med_dur,
        late,
    )
