"""State transitions for create, update, delete and completion."""

import parser
import store
import history


def add_task(db, hist, args):
    """Create a TODO task after full validation."""
    fields = parser.parse_add(args)
    if fields is None:
        return "ERR ARG"
    if store.has_task(db, fields["id"]):
        return "ERR DUP"
    task = {
        "id": fields["id"],
        "priority": fields["priority"],
        "duration": fields["duration"],
        "deadline": fields["deadline"],
        "status": "TODO",
        "title": fields["title"],
    }
    if not store.insert_task(db, task):
        return "ERR FULL"
    history.record(hist, "ADD", {"id": task["id"]})
    return "OK ADD " + str(task["id"])


def update_task(db, hist, args):
    """Replace mutable fields of an existing task."""
    fields = parser.parse_update(args)
    if fields is None:
        return "ERR ARG"
    current = store.get_task(db, fields["id"])
    if current is None:
        return "ERR NOTFOUND"
    old = store.clone_task(current)
    current["priority"] = fields["priority"]
    current["duration"] = fields["duration"]
    current["deadline"] = fields["deadline"]
    history.record(hist, "UPDATE", {"id": fields["id"], "old": old})
    return "OK UPDATE " + str(fields["id"])


def delete_task(db, hist, args):
    """Remove a task while retaining a restorable snapshot."""
    task_id = parser.parse_id(args)
    if task_id is None:
        return "ERR ARG"
    removed = store.remove_task(db, task_id)
    if removed is None:
        return "ERR NOTFOUND"
    history.record(hist, "DEL", {"id": task_id, "task": removed})
    return "OK DEL " + str(task_id)


def complete_task(db, hist, args):
    """Flip a task to DONE, rejecting repeated completion."""
    task_id = parser.parse_id(args)
    if task_id is None:
        return "ERR ARG"
    current = store.get_task(db, task_id)
    if current is None:
        return "ERR NOTFOUND"
    if current["status"] == "DONE":
        return "ERR STATE"
    old = store.clone_task(current)
    current["status"] = "DONE"
    history.record(hist, "DONE", {"id": task_id, "old": old})
    return "OK DONE " + str(task_id)
