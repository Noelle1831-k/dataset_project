"""Validated state transitions for create, update, delete, allocation and progress."""

from parser import FIELDS, parse_int, check_range
from store import Task


def alloc_key(task):
    weight = 100 - task.progress
    return (-(task.priority * 100 + weight), task.duration, task.tid)


def overlaps(start, duration, intervals):
    end = start + duration
    for (left, right) in intervals:
        if start < right and left < end:
            return True
    return False


def greedy_assign(pending, intervals):
    queue = sorted(pending, key=alloc_key)
    assigned = []
    cursor = 0
    rounds = 0
    while queue and rounds <= len(pending):
        rounds += 1
        retry = []
        for task in queue:
            start = cursor
            if not overlaps(start, task.duration, intervals):
                task.slot = start if start > 0 else 1
                intervals.append((task.slot, task.end()))
                cursor = task.end()
                assigned.append(task)
                continue
            nxt = -1
            for (left, right) in intervals:
                if right >= start:
                    nxt = right
                    break
            cursor = nxt if nxt > cursor else cursor + 1
            retry.append(task)
        queue = retry
    return assigned, cursor


def do_add(store, history, args, emit):
    if len(args) != 4:
        emit("ERR ARGS")
        return
    tid = parse_int(args[0])
    if tid is None or tid <= 0:
        emit("ERR BAD_ID")
        return
    if store.has(tid):
        emit("ERR DUP_ID")
        return
    priority = parse_int(args[2])
    duration = parse_int(args[3])
    if priority is None or duration is None:
        emit("ERR BAD_INT")
        return
    if not check_range(priority, 0, 10) or not check_range(duration, 1, 480):
        emit("ERR RANGE")
        return
    history.push("ADD", store.snapshot())
    store.add(Task(tid, args[1], priority, duration))
    emit("OK ADD {} {} {}".format(tid, priority, duration))


def do_set(store, history, args, emit):
    if len(args) != 3:
        emit("ERR ARGS")
        return
    tid = parse_int(args[0])
    if tid is None or tid <= 0:
        emit("ERR BAD_ID")
        return
    field = args[1]
    if field not in FIELDS:
        emit("ERR FIELD")
        return
    task = store.get(tid)
    if task is None:
        emit("ERR NO_ID")
        return
    if field == "title":
        history.push("SET", store.snapshot())
        task.title = args[2]
        emit("OK SET {} title {}".format(tid, args[2]))
        return
    value = parse_int(args[2])
    if value is None:
        emit("ERR BAD_INT")
        return
    limits = {"priority": (0, 10), "duration": (1, 480), "slot": (0, 1440), "progress": (0, 100)}
    lo, hi = limits[field]
    if not check_range(value, lo, hi):
        emit("ERR RANGE")
        return
    if field == "slot" and value > 0:
        value = store.free_slot(task, value)
    history.push("SET", store.snapshot())
    if field == "priority":
        task.priority = value
    elif field == "duration":
        task.duration = value
    elif field == "slot":
        task.slot = value
    else:
        task.progress = value
    emit("OK SET {} {} {}".format(tid, field, value))


def do_del(store, history, args, emit):
    if len(args) != 1:
        emit("ERR ARGS")
        return
    tid = parse_int(args[0])
    if tid is None or tid <= 0:
        emit("ERR BAD_ID")
        return
    if not store.has(tid):
        emit("ERR NO_ID")
        return
    history.push("DEL", store.snapshot())
    store.remove(tid)
    emit("OK DEL {}".format(tid))


def do_alloc(store, history, args, emit):
    if len(args) != 0:
        emit("ERR ARGS")
        return
    history.push("ALLOC", store.snapshot())
    intervals = []
    for task in store.ordered():
        if task.slot > 0:
            intervals.append((task.slot, task.end()))
    pending = [task for task in store.ordered() if task.slot == 0]
    assigned, last_end = greedy_assign(pending, intervals)
    for task in sorted(assigned, key=lambda item: item.tid):
        emit("ALLOC {} {} {}".format(task.tid, task.slot, task.end()))
    emit("ALLOC_DONE {} {}".format(len(assigned), last_end))


def do_progress(store, history, args, emit):
    if len(args) != 2:
        emit("ERR ARGS")
        return
    tid = parse_int(args[0])
    delta = parse_int(args[1])
    if tid is None or delta is None:
        emit("ERR BAD_INT")
        return
    if tid <= 0:
        emit("ERR BAD_ID")
        return
    task = store.get(tid)
    if task is None:
        emit("ERR NO_ID")
        return
    history.push("PROGRESS", store.snapshot())
    value = task.progress + delta
    if value > 100:
        value = 100
    elif value < 0:
        value = 0
    task.progress = value
    emit("PROGRESS {} {} {}".format(tid, value, task.status()))
