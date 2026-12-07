"""Create, update and delete state transitions with full validation."""

from parser import MAX_DEADLINE, MAX_DUR, MAX_ID, in_range, parse_deps, parse_uint
from store import MAX_TASKS, Task


def check_fields(raw, tid):
    """Parse the four numeric fields shared by ADD and UPD."""
    if len(raw) != 5:
        return None
    dur = parse_uint(raw[1])
    prio = parse_uint(raw[2])
    deadline = parse_uint(raw[3])
    if not in_range(dur, 1, MAX_DUR):
        return None
    if not in_range(prio, 1, 100):
        return None
    if not in_range(deadline, 0, MAX_DEADLINE):
        return None
    deps = parse_deps(raw[4], tid)
    if deps is None:
        return None
    return (dur, prio, deadline, deps)


def check_deps(store, deps):
    """Every dependency must be a live task; returns an error code or None."""
    index = 0
    while index < len(deps):
        dep = deps[index]
        if not store.has(dep):
            return "ERR DEP"
        index += 1
    return None


def add_task(store, history, raw):
    if len(raw) != 5:
        return "ERR SYNTAX"
    tid = parse_uint(raw[0])
    if not in_range(tid, 1, MAX_ID):
        return "ERR ARG"
    fields = check_fields(raw, tid)
    if fields is None:
        return "ERR ARG"
    dur, prio, deadline, deps = fields
    bad = check_deps(store, deps)
    if bad is not None:
        return bad
    if store.has(tid):
        return "ERR DUP"
    if store.count() >= MAX_TASKS:
        return "ERR CAP"
    history.record(store)
    store.insert(Task(tid, dur, prio, deadline, deps))
    return "OK ADD " + str(tid)


def update_task(store, history, raw):
    if len(raw) != 5:
        return "ERR SYNTAX"
    tid = parse_uint(raw[0])
    if not in_range(tid, 1, MAX_ID):
        return "ERR ARG"
    if not store.has(tid):
        return "ERR NOTFOUND"
    fields = check_fields(raw, tid)
    if fields is None:
        return "ERR ARG"
    dur, prio, deadline, deps = fields
    bad = check_deps(store, deps)
    if bad is not None:
        return bad
    history.record(store)
    store.replace(Task(tid, dur, prio, deadline, deps))
    return "OK UPD " + str(tid)


def delete_task(store, history, raw):
    if len(raw) != 1:
        return "ERR SYNTAX"
    tid = parse_uint(raw[0])
    if not in_range(tid, 1, MAX_ID):
        return "ERR ARG"
    if not store.has(tid):
        return "ERR NOTFOUND"
    history.record(store)
    store.remove(tid)
    return "OK DEL " + str(tid)
