"""Create / update / progress / delete state transitions with guards."""

from parser import is_valid_id, is_valid_tag, parse_int, parse_int_in
from store import new_task

FIELDS = ("prio", "dur", "start", "deadline", "tag")


def validate_slot(prio, dur, start, deadline):
    if prio < 1 or prio > 5:
        return False
    if dur < 1 or dur > 480:
        return False
    if start < 0 or start > 100000:
        return False
    if deadline <= start or deadline > 200000:
        return False
    return True


def handle_add(store, journal, args):
    if len(args) != 6:
        return (False, "ERR ARG")
    tid = args[0]
    if not is_valid_id(tid):
        return (False, "ERR SYNTAX")
    ok, prio = parse_int(args[1])
    ok2, dur = parse_int(args[2])
    ok3, start = parse_int(args[3])
    ok4, deadline = parse_int(args[4])
    if not ok or not ok2 or not ok3 or not ok4:
        return (False, "ERR SYNTAX")
    if not is_valid_tag(args[5]):
        return (False, "ERR SYNTAX")
    if not validate_slot(prio, dur, start, deadline):
        return (False, "ERR RANGE")
    if store.find(tid) is not None:
        return (False, "ERR DUP")
    if store.is_full():
        return (False, "ERR CAP")
    task = new_task(tid, prio, dur, start, deadline, args[5])
    store.insert(task)
    journal.push(tid, False, None)
    return (True, "OK ADD " + tid)


def parse_field_value(field, token):
    if field == "tag":
        if not is_valid_tag(token):
            return (False, None)
        return (True, token)
    if field == "prio":
        return parse_int_in(token, 1, 5)
    if field == "dur":
        return parse_int_in(token, 1, 480)
    if field == "start":
        return parse_int_in(token, 0, 100000)
    return parse_int_in(token, 1, 200000)


def handle_update(store, journal, args):
    if len(args) != 3:
        return (False, "ERR ARG")
    tid = args[0]
    if not is_valid_id(tid):
        return (False, "ERR SYNTAX")
    task = store.find(tid)
    if task is None:
        return (False, "ERR NOTFOUND")
    field = args[1]
    if field not in FIELDS:
        return (False, "ERR FIELD")
    ok, value = parse_field_value(field, args[2])
    if not ok:
        if field == "tag":
            return (False, "ERR SYNTAX")
        return (False, "ERR RANGE")
    start = task["start"]
    deadline = task["deadline"]
    if field == "start":
        start = value
    if field == "deadline":
        deadline = value
    if deadline <= start:
        return (False, "ERR RANGE")
    journal.push(tid, True, dict(task))
    updated = dict(task)
    updated[field] = value
    store.replace(tid, updated)
    return (True, "OK UPD " + tid)


def handle_progress(store, journal, args):
    if len(args) != 2:
        return (False, "ERR ARG")
    tid = args[0]
    if not is_valid_id(tid):
        return (False, "ERR SYNTAX")
    task = store.find(tid)
    if task is None:
        return (False, "ERR NOTFOUND")
    ok, delta = parse_int_in(args[1], -100, 100)
    if not ok:
        return (False, "ERR SYNTAX")
    journal.push(tid, True, dict(task))
    total = task["progress"] + delta
    if total < 0:
        total = 0
    if total > 100:
        total = 100
    updated = dict(task)
    updated["progress"] = total
    store.replace(tid, updated)
    return (True, "OK PROG " + tid + " " + str(total))


def handle_delete(store, journal, args):
    if len(args) != 1:
        return (False, "ERR ARG")
    tid = args[0]
    if not is_valid_id(tid):
        return (False, "ERR SYNTAX")
    task = store.remove(tid)
    if task is None:
        return (False, "ERR NOTFOUND")
    journal.push(tid, True, task)
    return (True, "OK DEL " + tid)
