"""Predicate filtering, multi-key ordering and deterministic top-K selection."""
from functools import cmp_to_key
from lexer import decode_int
from domain import STATUSES, STATUS_OPEN, STATUS_PLANNED, STATUS_DONE

SORT_KEYS = ("id", "priority", "est", "deadline", "spent")
ORDERS = ("asc", "desc")


def decode_filter(fields):
    """Validate FILTER options and return a normalized query dictionary."""
    allowed = ("status", "priority", "sort", "order", "top")
    for key in fields:
        if key not in allowed:
            return None
    status = fields.get("status")
    if status is not None and status not in STATUSES:
        return None
    priority = None
    if "priority" in fields:
        priority = decode_int(fields["priority"], 1, 5)
        if priority is None:
            return None
    sort_key = fields.get("sort", "id")
    order = fields.get("order", "asc")
    if sort_key not in SORT_KEYS or order not in ORDERS:
        return None
    top = None
    if "top" in fields:
        top = decode_int(fields["top"], 1, 1000)
        if top is None:
            return None
    return {"status": status, "priority": priority, "sort": sort_key,
            "order": order, "top": top}


def matches(task, query):
    """Apply all active predicates to one task."""
    if query["status"] is not None and task.status() != query["status"]:
        return False
    if query["priority"] is not None and task.priority != query["priority"]:
        return False
    return True


def sort_value(task, key):
    """Expose the comparable field for the chosen sort key."""
    if key == "priority":
        return task.priority
    if key == "est":
        return task.est
    if key == "deadline":
        return task.deadline
    if key == "spent":
        return task.spent
    return task.id


def select(tasks, query):
    """Filter, then order by primary key and ascending id tie-break."""
    rows = [task for task in tasks if matches(task, query)]
    direction = -1 if query["order"] == "desc" else 1

    def compare(first, second):
        left = sort_value(first, query["sort"])
        right = sort_value(second, query["sort"])
        if left != right:
            return direction if left > right else -direction
        if first.id == second.id:
            return 0
        return -1 if first.id < second.id else 1

    rows.sort(key=cmp_to_key(compare))
    if query["top"] is not None:
        return rows[:query["top"]]
    return rows
