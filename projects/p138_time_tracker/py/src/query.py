"""Filtering, range selection and listing output."""

from parser import parse_int
from store import usage_bps


def select_tasks(store, args):
    if not args:
        return (False, [], "ERR ARGS")
    mode = args[0]
    if mode == "ALL" and len(args) == 1:
        return (True, store.ordered(), "")
    if mode == "RUNNING" and len(args) == 1:
        picked = []
        for task in store.ordered():
            if task.since >= 0:
                picked.append(task)
        return (True, picked, "")
    if mode == "NAME" and len(args) == 2:
        picked = []
        for task in store.ordered():
            if args[1] in task.name:
                picked.append(task)
        return (True, picked, "")
    if mode == "OVER" and len(args) == 2:
        ok, limit, err = parse_int(args[1], 0, 10000)
        if not ok:
            return (False, [], err)
        picked = []
        for task in store.ordered():
            if task.budget > 0 and usage_bps(task) >= limit:
                picked.append(task)
        return (True, picked, "")
    return (False, [], "ERR ARGS")


def render_rows(tasks):
    lines = []
    for task in tasks:
        state = "S"
        if task.since >= 0:
            state = "R"
        lines.append("T %d %s %d %d %s" % (
            task.tid, task.name, task.elapsed, usage_bps(task), state))
    lines.append("END %d" % len(tasks))
    return lines


def run_query(store, args):
    ok, picked, err = select_tasks(store, args)
    if not ok:
        return (False, err)
    return (True, "\n".join(render_rows(picked)))
