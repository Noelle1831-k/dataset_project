"""Create, update and delete transitions with inverse recording."""

from parser import CommandError, check_day, check_prio, check_span, check_status
from parser import parse_int, require_id, valid_title
from store import clone_task, make_task, task_end


def add_task(store, history, args):
    """ADD id title day start dur prio."""
    if len(args) != 6:
        raise CommandError("E_ARG")
    task_id = require_id(args[0])
    if not valid_title(args[1]):
        raise CommandError("E_ARG")
    if store.has(task_id):
        raise CommandError("E_DUP")
    day = check_day(parse_int(args[2]))
    start = parse_int(args[3])
    dur = parse_int(args[4])
    check_span(start, dur)
    prio = check_prio(parse_int(args[5]))
    task = make_task(task_id, args[1], day, start, dur, prio)
    store.add(task)
    history.record("del", clone_task(task))
    return "OK ADD " + task_id


def _candidate(task, field, value):
    """Return the edited record without mutating the live one."""
    edited = clone_task(task)
    if field == "TITLE":
        if not valid_title(value):
            raise CommandError("E_ARG")
        edited["title"] = value
        return edited
    if field == "STATUS":
        edited["status"] = check_status(value)
        return edited
    if field == "DAY":
        edited["day"] = check_day(parse_int(value))
    elif field == "START":
        edited["start"] = parse_int(value)
    elif field == "DUR":
        edited["dur"] = parse_int(value)
    elif field == "PRIO":
        edited["prio"] = check_prio(parse_int(value))
    else:
        raise CommandError("E_ARG")
    check_span(edited["start"], edited["dur"])
    return edited


def update_task(store, history, args):
    """UPDATE id field value, rejecting any record that breaks invariants."""
    if len(args) != 3:
        raise CommandError("E_ARG")
    task_id = require_id(args[0])
    task = store.get(task_id)
    if task is None:
        raise CommandError("E_ID")
    field = args[1].upper()
    edited = _candidate(task, field, args[2])
    old_day = task["day"]
    history.record("restore", clone_task(task))
    store.tasks[task_id] = edited
    if old_day != edited["day"] or task["start"] != edited["start"]:
        store.reindex(task_id, old_day)
    return "OK UPDATE " + task_id + " " + field


def delete_task(store, history, args):
    """DEL id."""
    if len(args) != 1:
        raise CommandError("E_ARG")
    task_id = require_id(args[0])
    task = store.get(task_id)
    if task is None:
        raise CommandError("E_ID")
    history.record("restore", clone_task(task))
    store.remove(task_id)
    return "OK DEL " + task_id
