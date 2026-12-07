"""Predicate filtering, range scans and deterministic rankings."""

from domain import score_of, parse_status, STATUS_DONE, STATUS_OPEN
from lexer import parse_int, split_kv, valid_title

STATUS_VALUES = (STATUS_OPEN, STATUS_DONE)


def parse_filters(args):
    """Decode FILTER key=value arguments, returning None on any bad field."""
    spec = {}
    for field in args:
        pair = split_kv(field)
        if pair is None:
            return None
        key, raw = pair
        if key == "status":
            value = parse_status(raw)
        elif key in ("priority", "min_priority", "max_priority"):
            value = parse_int(raw)
            if value is None or not 1 <= value <= 5:
                return None
        elif key in ("min_score", "max_score"):
            value = parse_int(raw)
            if value is None or not 0 <= value <= 1000:
                return None
        elif key in ("start_from", "start_to"):
            value = parse_int(raw)
            if value is None or not 0 <= value <= 1440:
                return None
        elif key == "title":
            if not valid_title(raw):
                return None
            value = raw
        else:
            return None
        if key == "status" and value not in STATUS_VALUES:
            return None
        spec[key] = value
    return spec


def matches(task, spec):
    """Apply every supplied predicate with short-circuit AND semantics."""
    task_score = score_of(task)
    if "status" in spec and task.status != spec["status"]:
        return False
    if "priority" in spec and task.priority != spec["priority"]:
        return False
    if "min_priority" in spec and task.priority < spec["min_priority"]:
        return False
    if "max_priority" in spec and task.priority > spec["max_priority"]:
        return False
    if "min_score" in spec and task_score < spec["min_score"]:
        return False
    if "max_score" in spec and task_score > spec["max_score"]:
        return False
    if "start_from" in spec and task.start < spec["start_from"]:
        return False
    if "start_to" in spec and task.start > spec["start_to"]:
        return False
    if "title" in spec and task.title != spec["title"]:
        return False
    return True


def filtered(tasks, spec):
    """Return matches sorted by start minute and canonical identifier."""
    chosen = [task for task in tasks if matches(task, spec)]
    return sorted(chosen, key=lambda task: (task.start, task.id))


def leaderboard(tasks, limit):
    """Rank by score desc, priority desc, start asc, then id asc."""
    ordered = sorted(tasks, key=lambda task: (
        -score_of(task), -task.priority, task.start, task.id))
    return ordered[:limit]
