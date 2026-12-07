"""Create, update and delete transitions with validation and invariant checks."""

from parser import in_range, is_valid_id, is_valid_name, parse_int
from store import MAX_TASKS

FIELD_DOMAINS = {"dur": (1, 1440), "deadline": (1, 365), "prio": (1, 5)}


def cmd_add(store, history, args):
    if len(args) != 5:
        return ["ERR SYNTAX"]
    tid, name, dur_text, deadline_text, prio_text = args
    if not is_valid_id(tid) or not is_valid_name(name):
        return ["ERR ARG"]
    dur = parse_int(dur_text)
    deadline = parse_int(deadline_text)
    prio = parse_int(prio_text)
    if dur is None or deadline is None or prio is None:
        return ["ERR ARG"]
    if not in_range(dur, 1, 1440) or not in_range(deadline, 1, 365):
        return ["ERR RANGE"]
    if not in_range(prio, 1, 5):
        return ["ERR RANGE"]
    if store.index_of(tid) >= 0:
        return ["ERR DUP"]
    if store.is_full():
        return ["ERR FULL"]
    history.record(store)
    store.add(tid, name, dur, deadline, prio)
    return ["ADD OK %s %d" % (tid, store.count())]


def cmd_update(store, history, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    tid, field, value_text = args
    if not is_valid_id(tid):
        return ["ERR ARG"]
    if field not in FIELD_DOMAINS:
        return ["ERR ARG"]
    value = parse_int(value_text)
    if value is None:
        return ["ERR ARG"]
    low, high = FIELD_DOMAINS[field]
    if not in_range(value, low, high):
        return ["ERR RANGE"]
    task = store.find(tid)
    if task is None:
        return ["ERR NOTFOUND"]
    history.record(store)
    if field == "dur":
        task.dur = value
    elif field == "deadline":
        task.deadline = value
    else:
        task.prio = value
    return ["UPD OK %s %d" % (tid, store.count())]


def cmd_delete(store, history, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    tid = args[0]
    if not is_valid_id(tid):
        return ["ERR ARG"]
    position = store.index_of(tid)
    if position < 0:
        return ["ERR NOTFOUND"]
    history.record(store)
    store.remove_at(position)
    return ["DEL OK %s %d" % (tid, store.count())]


def cmd_undo(store, history, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    if not history.undo(store):
        return ["ERR NO_HISTORY"]
    return ["UNDO OK %d" % (store.count())]
