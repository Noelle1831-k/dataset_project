"""Filtering, range scans and listing predicates."""
from parser import to_int, valid_name


def match_priority(task, value):
    return task.prio == value


def match_min_dur(task, value):
    return task.dur >= value


def match_name(task, prefix):
    if len(prefix) > len(task.name):
        return False
    head = task.name[:len(prefix)]
    return head == prefix


def collect(store, mode, arg):
    ids = store.ids_sorted()
    out = []
    if mode == "P":
        val = to_int(arg)
        if val is None or val < 1 or val > 9:
            return None
        for tid in ids:
            task = store.get(tid)
            if task is not None and match_priority(task, val):
                out.append(task)
    elif mode == "MIN":
        val = to_int(arg)
        if val is None or val < 0:
            return None
        for tid in ids:
            task = store.get(tid)
            if task is not None and match_min_dur(task, val):
                out.append(task)
    elif mode == "NAME":
        if not valid_name(arg):
            return None
        for tid in ids:
            task = store.get(tid)
            if task is not None and match_name(task, arg):
                out.append(task)
    else:
        return None
    return out


def format_rows(rows):
    lines = ["Q %d" % len(rows)]
    for task in rows:
        lines.append("T %d %s %d %d %d" % (task.tid, task.name, task.dur, task.prio, task.fixed))
    return lines


def run_query(store, args):
    if len(args) != 2:
        return ["ERR E_ARG"]
    mode = args[0].upper()
    rows = collect(store, mode, args[1])
    if rows is None:
        return ["ERR E_ARG"]
    return format_rows(rows)
