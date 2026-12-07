"""State transitions for create, update, delete, planning and completion."""

import history
import parser
import store


def valid_metrics(args):
    dur = parser.parse_int(args[1])
    prio = parser.parse_int(args[2])
    deadline = parser.parse_int(args[3])
    if not parser.in_range(dur, 1, 10000):
        return None
    if not parser.in_range(prio, 1, 5):
        return None
    if not parser.in_range(deadline, 0, 1000000):
        return None
    return (dur, prio, deadline)


def do_add(state, args):
    if len(args) != 4:
        return "BAD_ARGS"
    tid = args[0]
    if not parser.valid_id(tid):
        return "BAD_ARGS"
    metrics = valid_metrics(args)
    if metrics is None:
        return "BAD_ARGS"
    if store.find_index(state, tid) >= 0:
        return "DUP_ID"
    if store.count(state) >= store.MAX_TASKS:
        return "FULL"
    history.push(state, store.snapshot(state))
    task = store.make_task(tid, metrics[0], metrics[1], metrics[2])
    store.append_task(state, task)
    return None


def do_upd(state, args):
    if len(args) != 4:
        return "BAD_ARGS"
    tid = args[0]
    if not parser.valid_id(tid):
        return "BAD_ARGS"
    metrics = valid_metrics(args)
    if metrics is None:
        return "BAD_ARGS"
    index = store.find_index(state, tid)
    if index < 0:
        return "NO_ID"
    history.push(state, store.snapshot(state))
    task = store.at(state, index)
    task["dur"] = metrics[0]
    task["prio"] = metrics[1]
    task["deadline"] = metrics[2]
    task["status"] = store.STATUS_PENDING
    task["start"] = -1
    task["end"] = -1
    task["progress"] = 0
    return None


def do_del(state, args):
    if len(args) != 1:
        return "BAD_ARGS"
    tid = args[0]
    if not parser.valid_id(tid):
        return "BAD_ARGS"
    index = store.find_index(state, tid)
    if index < 0:
        return "NO_ID"
    history.push(state, store.snapshot(state))
    store.remove_at(state, index)
    return None


def overlaps(state, skip, start, end):
    tasks = state["tasks"]
    index = 0
    while index < len(tasks):
        if index != skip:
            task = tasks[index]
            if task["status"] == store.STATUS_PLANNED:
                if start < task["end"] and task["start"] < end:
                    return True
        index += 1
    return False


def do_plan(state, args):
    if len(args) != 2:
        return "BAD_ARGS"
    tid = args[0]
    if not parser.valid_id(tid):
        return "BAD_ARGS"
    start = parser.parse_int(args[1])
    if not parser.in_range(start, 0, 1000000):
        return "BAD_ARGS"
    index = store.find_index(state, tid)
    if index < 0:
        return "NO_ID"
    task = store.at(state, index)
    if task["status"] == store.STATUS_DONE:
        return "STATE"
    end = start + task["dur"]
    if overlaps(state, index, start, end):
        return "CONFLICT"
    history.push(state, store.snapshot(state))
    task["status"] = store.STATUS_PLANNED
    task["start"] = start
    task["end"] = end
    task["progress"] = 0
    return None


def do_done(state, args):
    if len(args) != 1:
        return "BAD_ARGS"
    tid = args[0]
    if not parser.valid_id(tid):
        return "BAD_ARGS"
    index = store.find_index(state, tid)
    if index < 0:
        return "NO_ID"
    task = store.at(state, index)
    if task["status"] != store.STATUS_PLANNED:
        return "STATE"
    history.push(state, store.snapshot(state))
    task["status"] = store.STATUS_DONE
    task["progress"] = 100
    return None
