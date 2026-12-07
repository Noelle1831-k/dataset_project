"""Create, timer, alarm and delete state transitions."""

from parser import MAX_BUDGET, parse_id, parse_int, valid_name
from store import MAX_ALARMS, Task


def create_task(store, args):
    if len(args) != 3:
        return (False, "ERR ARGS")
    ok, tid, err = parse_id(args[0])
    if not ok:
        return (False, err)
    if not valid_name(args[1]):
        return (False, "ERR ARGS")
    ok, budget, err = parse_int(args[2], 0, MAX_BUDGET)
    if not ok:
        return (False, err)
    if store.get(tid) is not None:
        return (False, "ERR DUP")
    store.add(Task(tid, args[1], budget))
    return (True, "OK TASK %d %s %d" % (tid, args[1], budget))


def delete_task(store, args):
    if len(args) != 1:
        return (False, "ERR ARGS")
    ok, tid, err = parse_id(args[0])
    if not ok:
        return (False, err)
    if store.get(tid) is None:
        return (False, "ERR MISSING")
    store.remove(tid)
    return (True, "OK DEL %d" % tid)


def start_timer(store, args):
    if len(args) != 2:
        return (False, "ERR ARGS")
    ok, tid, err = parse_id(args[0])
    if not ok:
        return (False, err)
    ok, stamp, err = parse_int(args[1], 0, MAX_BUDGET)
    if not ok:
        return (False, err)
    task = store.get(tid)
    if task is None:
        return (False, "ERR MISSING")
    if task.since >= 0:
        return (False, "ERR RUNNING")
    task.since = stamp
    return (True, "OK START %d" % tid)


def stop_timer(store, args):
    if len(args) != 2:
        return (False, "ERR ARGS")
    ok, tid, err = parse_id(args[0])
    if not ok:
        return (False, err)
    ok, stamp, err = parse_int(args[1], 0, MAX_BUDGET)
    if not ok:
        return (False, err)
    task = store.get(tid)
    if task is None:
        return (False, "ERR MISSING")
    if task.since < 0:
        return (False, "ERR NOTRUNNING")
    if stamp < task.since:
        return (False, "ERR TIME")
    task.elapsed += stamp - task.since
    task.since = -1
    return (True, "OK STOP %d %d" % (tid, task.elapsed))


def add_alarm(store, args):
    if len(args) != 2:
        return (False, "ERR ARGS")
    ok, tid, err = parse_id(args[0])
    if not ok:
        return (False, err)
    ok, at, err = parse_int(args[1], 0, MAX_BUDGET)
    if not ok:
        return (False, err)
    task = store.get(tid)
    if task is None:
        return (False, "ERR MISSING")
    if at in task.alarms:
        return (False, "ERR DUP")
    if len(task.alarms) >= MAX_ALARMS:
        return (False, "ERR LIMIT")
    task.alarms.append(at)
    task.alarms.sort()
    return (True, "OK ALARM %d %d" % (tid, at))
