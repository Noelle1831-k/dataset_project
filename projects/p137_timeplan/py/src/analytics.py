"""Integer aggregate statistics and productivity report fields."""


def build_stats(store, now):
    """Accumulate counts and exact integer means in one scan."""
    task_count = 0
    open_count = 0
    done_count = 0
    load = 0
    progress_sum = 0
    priority_sum = 0
    max_priority = 0
    overdue = 0
    index = 0
    while index < len(store.tasks):
        task = store.tasks[index]
        task_count += 1
        progress_sum += task.progress
        priority_sum += task.priority
        if task.priority > max_priority:
            max_priority = task.priority
        if task.done:
            done_count += 1
        else:
            open_count += 1
            load += task.duration
            if task.deadline < now:
                overdue += 1
        index += 1
    average_progress = 0
    average_priority = 0
    if task_count > 0:
        average_progress = progress_sum // task_count
        average_priority = priority_sum // task_count
    return {
        "count": task_count,
        "open": open_count,
        "done": done_count,
        "load": load,
        "avgprog": average_progress,
        "avgpri": average_priority,
        "maxpri": max_priority,
        "overdue": overdue,
    }


def stats_rows(store, now):
    """Format the fixed eight-line statistics response."""
    values = build_stats(store, now)
    return [
        "COUNT %d" % values["count"],
        "OPEN %d" % values["open"],
        "DONE %d" % values["done"],
        "LOAD %d" % values["load"],
        "AVGPROG %d" % values["avgprog"],
        "AVGPRI %d" % values["avgpri"],
        "MAXPRI %d" % values["maxpri"],
        "OVERDUE %d" % values["overdue"],
    ]
