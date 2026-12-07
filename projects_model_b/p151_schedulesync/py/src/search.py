"""Predicate filtering, deterministic sorting, and limited schedule views."""
from domain import MAX_PRIORITY, MAX_START, MIN_PRIORITY, STATUSES, format_task
from lexer import parse_uint

FILTER_KEYS = ("status", "priority", "min_priority", "max_priority",
               "from", "to", "sort", "limit")


def _bounded(pairs, key, low, high, default):
    if key not in pairs:
        return default, None
    value = parse_uint(pairs[key])
    if value is None:
        return None, "FORMAT"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def sort_tasks(tasks, mode):
    """Sort tasks by the requested stable multi-key schedule order."""
    if mode == "priority":
        return sorted(tasks, key=lambda task: (-task.priority, task.start,
                                               task.id))
    if mode == "id":
        return sorted(tasks, key=lambda task: (task.id, task.start,
                                               -task.priority))
    return sorted(tasks, key=lambda task: (task.start, -task.priority,
                                           task.id))


def run_filter(tasks, pairs):
    """Validate FILTER arguments, apply predicates, and render records."""
    for key in pairs:
        if key not in FILTER_KEYS:
            return ["ERR ARG"]
    status = pairs.get("status", "ALL")
    if status not in STATUSES and status != "ALL":
        return ["ERR ARG"]
    priority, error = _bounded(pairs, "priority", MIN_PRIORITY,
                               MAX_PRIORITY, None)
    if error is not None:
        return ["ERR " + error]
    pmin, error = _bounded(pairs, "min_priority", MIN_PRIORITY,
                           MAX_PRIORITY, MIN_PRIORITY)
    if error is not None:
        return ["ERR " + error]
    pmax, error = _bounded(pairs, "max_priority", MIN_PRIORITY,
                           MAX_PRIORITY, MAX_PRIORITY)
    if error is not None:
        return ["ERR " + error]
    if pmin > pmax:
        return ["ERR RANGE"]
    low, error = _bounded(pairs, "from", 0, MAX_START, 0)
    if error is not None:
        return ["ERR " + error]
    high, error = _bounded(pairs, "to", 0, MAX_START, MAX_START)
    if error is not None:
        return ["ERR " + error]
    if low > high:
        return ["ERR RANGE"]
    limit, error = _bounded(pairs, "limit", 1, 10000, 10000)
    if error is not None:
        return ["ERR " + error]
    mode = pairs.get("sort", "start")
    if mode not in ("start", "priority", "id"):
        return ["ERR ARG"]
    matched = []
    for task in tasks:
        if status != "ALL" and task.status != status:
            continue
        if priority is not None and task.priority != priority:
            continue
        if task.priority < pmin or task.priority > pmax:
            continue
        if task.start < low or task.start > high:
            continue
        matched.append(task)
    ordered = sort_tasks(matched, mode)[:limit]
    lines = ["RESULT count={}".format(len(ordered))]
    for task in ordered:
        lines.append(format_task(task))
    lines.append("END count={}".format(len(ordered)))
    return lines
