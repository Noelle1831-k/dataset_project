"""Create/update/delete state transitions with invariant checks."""
from store import Task
from parser import parse_positive, parse_range, parse_flag, valid_name, to_int


def apply_setday(store, hist, args):
    if len(args) != 2:
        return "ERR E_ARG"
    work = to_int(args[0])
    brk = to_int(args[1])
    if work is None or brk is None:
        return "ERR E_ARG"
    if work < 0 or brk < 0 or brk > work:
        return "ERR E_RANGE"
    hist.push("SETDAY", store)
    store.work = work
    store.brk = brk
    store.applied += 1
    return "OK %d %d" % (work, brk)


def apply_add(store, hist, args):
    if len(args) < 4 or len(args) > 5:
        return "ERR E_ARG"
    tid = parse_positive(args[0])
    if tid is None:
        return "ERR E_ARG"
    name = args[1]
    if not valid_name(name):
        return "ERR E_ARG"
    dur = to_int(args[2])
    prio = parse_range(args[3], 1, 9)
    if dur is None or prio is None:
        return "ERR E_ARG"
    fixed = 0
    if len(args) == 5:
        fixed = parse_flag(args[4])
        if fixed is None:
            return "ERR E_ARG"
    if dur <= 0 or dur > store.work:
        return "ERR E_RANGE"
    if store.has(tid):
        return "ERR E_DUP"
    if store.size() >= store.limit:
        return "ERR E_FULL"
    task = Task(tid, name, dur, prio, fixed)
    hist.push("ADD", store)
    if not store.insert(task):
        return "ERR E_FULL"
    store.applied += 1
    return "OK %d" % tid


def apply_upd(store, hist, args):
    if len(args) != 3:
        return "ERR E_ARG"
    tid = parse_positive(args[0])
    dur = to_int(args[1])
    prio = parse_range(args[2], 1, 9)
    if tid is None or dur is None or prio is None:
        return "ERR E_ARG"
    task = store.get(tid)
    if task is None:
        return "ERR E_NOID"
    if dur <= 0 or dur > store.work:
        return "ERR E_RANGE"
    hist.push("UPD", store)
    task.dur = dur
    task.prio = prio
    store.applied += 1
    return "OK %d" % tid


def apply_del(store, hist, args):
    if len(args) != 1:
        return "ERR E_ARG"
    tid = parse_positive(args[0])
    if tid is None:
        return "ERR E_ARG"
    if not store.has(tid):
        return "ERR E_NOID"
    hist.push("DEL", store)
    store.remove(tid)
    store.applied += 1
    return "OK %d" % tid


def dispatch_mutation(store, hist, cmd, args):
    if cmd == "SETDAY":
        return apply_setday(store, hist, args)
    if cmd == "ADD":
        return apply_add(store, hist, args)
    if cmd == "UPD":
        return apply_upd(store, hist, args)
    if cmd == "DEL":
        return apply_del(store, hist, args)
    return None


def is_mutation(cmd):
    return cmd == "SETDAY" or cmd == "ADD" or cmd == "UPD" or cmd == "DEL"
