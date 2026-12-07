"""Filtering, range scans and canonical list row formatting."""

from parser import parse_int
from store import status_of

MODES = ("ALL", "OPEN", "DONE", "TAG", "WIN")


def task_row(task):
    return "T {} {} {} {} {} {} {} {}".format(
        task["id"],
        task["prio"],
        task["dur"],
        task["start"],
        task["deadline"],
        task["progress"],
        status_of(task),
        task["tag"],
    )


def select_tasks(store, args):
    if not args:
        return (False, "ERR ARG")
    mode = args[0]
    if mode not in MODES:
        return (False, "ERR FIELD")
    tasks = store.sorted_tasks()
    if mode == "ALL":
        if len(args) != 1:
            return (False, "ERR ARG")
        return (True, tasks)
    if mode == "OPEN" or mode == "DONE":
        if len(args) != 1:
            return (False, "ERR ARG")
        wanted = "open" if mode == "OPEN" else "done"
        picked = []
        index = 0
        while index < len(tasks):
            if status_of(tasks[index]) == wanted:
                picked.append(tasks[index])
            index += 1
        return (True, picked)
    if mode == "TAG":
        if len(args) != 2:
            return (False, "ERR ARG")
        tag = args[1]
        picked = [task for task in tasks if task["tag"] == tag]
        return (True, picked)
    if len(args) != 3:
        return (False, "ERR ARG")
    ok_a, low = parse_int(args[1])
    ok_b, high = parse_int(args[2])
    if not ok_a or not ok_b:
        return (False, "ERR SYNTAX")
    if low < 0 or high > 200000 or low >= high:
        return (False, "ERR RANGE")
    picked = []
    for task in tasks:
        if task["start"] < high and task["deadline"] > low:
            picked.append(task)
    return (True, picked)
