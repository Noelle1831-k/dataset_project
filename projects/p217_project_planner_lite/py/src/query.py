"""Filtered task listings and deterministic active-task ordering."""

from parser import parse_bounded
from store import DONE


def task_line(task, today):
    return "TASK %d %d %d %d %d %d %s" % (
        task.tid, task.deadline, task.priority, task.effort,
        task.progress, task.done_day, task.status(today))


def active_key(task):
    return (task.deadline, -task.priority, task.tid)


def active_tasks(store):
    return sorted((t for t in store.tasks.values()
                   if t.status(store.today) != DONE), key=active_key)


def as_list(tasks, today):
    lines = ["LIST %d" % len(tasks)]
    for task in tasks:
        lines.append(task_line(task, today))
    return lines


def report_all(store):
    return as_list(store.ordered(), store.today)


def report_open(store):
    tasks = [t for t in store.tasks.values() if t.status(store.today) == "OPEN"]
    return as_list(sorted(tasks, key=active_key), store.today)


def report_done(store):
    tasks = [t for t in store.ordered() if t.status(store.today) == DONE]
    return as_list(tasks, store.today)


def report_overdue(store):
    tasks = [t for t in store.tasks.values() if t.status(store.today) == "OVERDUE"]
    return as_list(sorted(tasks, key=active_key), store.today)


def report_due(store, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    cutoff = parse_bounded(tokens[0], 0, 1000000000)
    if cutoff is None:
        return ["ERR RANGE"]
    tasks = [t for t in store.tasks.values()
             if t.status(store.today) != DONE and t.deadline <= cutoff]
    return as_list(sorted(tasks, key=active_key), store.today)


def report_task(store, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    tid = parse_bounded(tokens[0], 1, 1000000)
    if tid is None:
        return ["ERR RANGE"]
    task = store.get(tid)
    if task is None:
        return ["ERR NO_TASK"]
    return [task_line(task, store.today)]
