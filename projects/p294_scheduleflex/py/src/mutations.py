"""Create / update / delete transitions plus placement invariants."""

import history
import store


def add_task(st, tid, title, priority, duration, deadline):
    if store.find_task(st, tid) is not None:
        return "DUP"
    task = store.Task(tid, title, priority, duration, deadline, -1)
    st.tasks[tid] = task
    history.record(st, "ADD", {"tid": tid})
    return ""


def delete_task(st, tid):
    task = store.find_task(st, tid)
    if task is None:
        return "NOENT"
    record = {
        "tid": task.tid,
        "title": task.title,
        "priority": task.priority,
        "duration": task.duration,
        "deadline": task.deadline,
        "start": task.start,
    }
    history.record(st, "DEL", record)
    del st.tasks[tid]
    return ""


def place_task(st, tid, start, op):
    task = store.find_task(st, tid)
    if task is None:
        return "NOENT"
    if start < st.open_min or start + task.duration > st.close_min:
        return "HOURS"
    if not store.slot_free(st, start, start + task.duration, tid):
        return "OVERLAP"
    if task.start == start:
        return "STATE"
    previous = task.start
    task.start = start
    history.record(st, op, {"tid": tid, "prev": previous})
    return ""


def set_hours(st, open_min, close_min):
    if open_min < 0 or open_min >= close_min or close_min > 1440:
        return "ARG"
    if store.breaks_outside(st, open_min, close_min):
        return "STATE"
    if store.placements_outside(st, open_min, close_min):
        return "STATE"
    old_open = st.open_min
    old_close = st.close_min
    st.open_min = open_min
    st.close_min = close_min
    history.record(st, "HOURS", {"open": old_open, "close": old_close})
    return ""


def add_break(st, start, end):
    if start < st.open_min or end > st.close_min or start >= end:
        return "HOURS"
    if store.break_overlap(st, start, end):
        return "OVERLAP"
    for task in st.tasks.values():
        if task.start < 0:
            continue
        if start < task.start + task.duration and task.start < end:
            return "OVERLAP"
    st.breaks.append((start, end))
    history.record(st, "BREAK", {"index": len(st.breaks) - 1})
    return ""


def overrun_minutes(task):
    end = task.start + task.duration
    if end > task.deadline:
        return end - task.deadline
    return 0
