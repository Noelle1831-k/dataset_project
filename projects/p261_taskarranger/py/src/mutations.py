"""Create, update, delete and schedule transitions with validation guards."""

from parser import (valid_category, valid_duration, valid_id, valid_priority,
                    valid_span, valid_start, valid_title, parse_int)
from store import Task


def do_add(store, args):
    if len(args) != 6:
        return "ARGS"
    task_id, title, category, prio_token, dur_token, start_token = args
    if not valid_id(task_id):
        return "ID"
    if store.find(task_id) is not None:
        return "DUP"
    if not valid_title(title):
        return "TITLE"
    if not valid_category(category):
        return "CAT"
    priority = parse_int(prio_token)
    if not valid_priority(priority):
        return "PRIO"
    duration = parse_int(dur_token)
    if not valid_duration(duration):
        return "DUR"
    start = parse_int(start_token)
    if not valid_start(start) or not valid_span(start, duration):
        return "START"
    if start >= 0 and store.overlaps(start, duration, None):
        return "OVERLAP"
    store.add(Task(task_id, title, category, priority, duration, start))
    return None


def do_update(store, args):
    if len(args) != 4:
        return "ARGS"
    task_id, prio_token, dur_token, start_token = args
    if not valid_id(task_id):
        return "ID"
    task = store.find(task_id)
    if task is None:
        return "NOID"
    priority = parse_int(prio_token)
    if not valid_priority(priority):
        return "PRIO"
    duration = parse_int(dur_token)
    if not valid_duration(duration):
        return "DUR"
    start = parse_int(start_token)
    if not valid_start(start) or not valid_span(start, duration):
        return "START"
    if start >= 0 and store.overlaps(start, duration, task_id):
        return "OVERLAP"
    task.priority = priority
    task.duration = duration
    task.start = start
    return None


def do_delete(store, args):
    if len(args) != 1:
        return "ARGS"
    task_id = args[0]
    if not valid_id(task_id):
        return "ID"
    if store.find(task_id) is None:
        return "NOID"
    store.remove(task_id)
    return None


def do_schedule(store, args):
    if len(args) != 2:
        return "ARGS"
    task_id, start_token = args
    if not valid_id(task_id):
        return "ID"
    task = store.find(task_id)
    if task is None:
        return "NOID"
    start = parse_int(start_token)
    if not valid_start(start) or not valid_span(start, task.duration):
        return "START"
    if start >= 0 and store.overlaps(start, task.duration, task_id):
        return "OVERLAP"
    task.start = start
    return None
