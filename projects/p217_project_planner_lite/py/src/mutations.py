"""State-changing planner commands and their validation rules."""

from parser import parse_bounded, valid_arity
from store import Task

DAY_LIMIT = 1000000000
UNIT_LIMIT = 1000000


def cmd_init(store, history, tokens):
    if not valid_arity(tokens, 2):
        return "ERR SYNTAX"
    today = parse_bounded(tokens[1], 0, DAY_LIMIT)
    if today is None:
        return "ERR RANGE"
    store.reset(today)
    history.clear()
    return "OK INIT %d" % today


def cmd_add(store, history, tokens):
    if not valid_arity(tokens, 5):
        return "ERR SYNTAX"
    tid = parse_bounded(tokens[1], 1, 1000000)
    deadline = parse_bounded(tokens[2], 0, DAY_LIMIT)
    priority = parse_bounded(tokens[3], 1, 5)
    effort = parse_bounded(tokens[4], 1, UNIT_LIMIT)
    if tid is None or deadline is None or priority is None or effort is None:
        return "ERR RANGE"
    if store.get(tid) is not None:
        return "ERR DUP_ID"
    if store.count() >= 128:
        return "ERR CAPACITY"
    history.record(store)
    store.insert(Task(tid, deadline, priority, effort))
    return "OK ADD %d" % tid


def cmd_log(store, history, tokens):
    if not valid_arity(tokens, 3):
        return "ERR SYNTAX"
    tid = parse_bounded(tokens[1], 1, 1000000)
    units = parse_bounded(tokens[2], 1, UNIT_LIMIT)
    if tid is None or units is None:
        return "ERR RANGE"
    task = store.get(tid)
    if task is None:
        return "ERR NO_TASK"
    if task.done_day >= 0:
        return "ERR ALREADY_DONE"
    history.record(store)
    task.progress += units
    if task.progress >= task.effort:
        task.progress = task.effort
        task.done_day = store.today
    return "OK LOG %d %d %s" % (tid, task.progress, task.status(store.today))


def cmd_del(store, history, tokens):
    if not valid_arity(tokens, 2):
        return "ERR SYNTAX"
    tid = parse_bounded(tokens[1], 1, 1000000)
    if tid is None:
        return "ERR RANGE"
    if store.get(tid) is None:
        return "ERR NO_TASK"
    history.record(store)
    store.remove(tid)
    return "OK DEL %d" % tid


def cmd_day(store, history, tokens):
    if not valid_arity(tokens, 2):
        return "ERR SYNTAX"
    delta = parse_bounded(tokens[1], 1, UNIT_LIMIT)
    if delta is None:
        return "ERR RANGE"
    if store.today + delta > DAY_LIMIT:
        return "ERR RANGE"
    history.record(store)
    store.today += delta
    return "OK DAY %d" % store.today
