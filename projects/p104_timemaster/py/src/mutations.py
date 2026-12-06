"""Create, update and delete transitions with invariant checks."""

import history
import parser
import store


def add_task(db, args):
    if len(args) != 5:
        return "ARGS"
    task_id = args[0]
    name = args[1]
    if not parser.is_id(task_id) or not parser.is_name(name):
        return "ARG"
    priority = parser.parse_ranged(args[2], 1, 5)
    duration = parser.parse_ranged(args[3], 1, 480)
    slot = parser.parse_ranged(args[4], 0, 1439)
    if priority is None or duration is None or slot is None:
        return "RANGE"
    if store.has_task(db, task_id):
        return "DUPLICATE"
    task = store.make_task(task_id, name, priority, duration, slot)
    if not store.insert_task(db, task):
        return "FULL"
    history.record(db, {"kind": "ADD", "id": task_id, "prev": None})
    return None


def update_task(db, args):
    if len(args) != 4:
        return "ARGS"
    task_id = args[0]
    if not parser.is_id(task_id):
        return "ARG"
    priority = parser.parse_ranged(args[1], 1, 5)
    duration = parser.parse_ranged(args[2], 1, 480)
    slot = parser.parse_ranged(args[3], 0, 1439)
    if priority is None or duration is None or slot is None:
        return "RANGE"
    task = store.get_task(db, task_id)
    if task is None:
        return "NOENT"
    prev = dict(task)
    task["priority"] = priority
    task["duration"] = duration
    task["slot"] = slot
    history.record(db, {"kind": "UPDATE", "id": task_id, "prev": prev})
    return None


def delete_task(db, args):
    if len(args) != 1:
        return "ARGS"
    task_id = args[0]
    if not parser.is_id(task_id):
        return "ARG"
    task = store.get_task(db, task_id)
    if task is None:
        return "NOENT"
    prev = dict(task)
    store.delete_task(db, task_id)
    history.record(db, {"kind": "DEL", "id": task_id, "prev": prev})
    return None
