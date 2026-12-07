"""Predicate scanning, multi-key ordering and greedy slot planning."""

from domain import STATUSES, STATUS_DONE, DomainError, rank_key
from lexer import parse_int, valid_label

FILTER_OPS = ("eq", "ne", "lt", "le", "gt", "ge")
FILTER_KEYS = ("status", "tag", "title", "pri", "dur", "start", "progress")
NUMERIC_BOUNDS = {
    "pri": (0, 100),
    "dur": (1, 600),
    "start": (0, 10080),
    "progress": (0, 100),
}


def compare(left, right, op):
    """Apply one comparison operator to two already-normalised values."""
    if op == "eq":
        return left == right
    if op == "ne":
        return left != right
    if op == "lt":
        return left < right
    if op == "le":
        return left <= right
    if op == "gt":
        return left > right
    return left >= right


def field_value(task, key):
    """Read the filterable projection of a task field."""
    if key == "status":
        return task.status()
    if key == "tag":
        return task.tag
    if key == "title":
        return task.title
    return getattr(task, key)


def normalise(key, raw):
    """Decode the filter operand according to the chosen field."""
    if key in NUMERIC_BOUNDS:
        low, high = NUMERIC_BOUNDS[key]
        return parse_int(raw, low, high)
    if key == "status":
        if raw not in STATUSES:
            raise DomainError("BAD_ARG")
        return raw
    if not valid_label(raw, 24):
        raise DomainError("BAD_ARG")
    return raw


def filter_tasks(registry, pairs):
    """Render the matching rows in canonical planning order."""
    for key in ("key", "op", "val"):
        if key not in pairs:
            raise DomainError("BAD_ARG")
    key = pairs["key"]
    op = pairs["op"]
    if key not in FILTER_KEYS:
        raise DomainError("BAD_ARG")
    if op not in FILTER_OPS:
        raise DomainError("BAD_ARG")
    target = normalise(key, pairs["val"])
    hits = [task for task in registry.ranked()
            if compare(field_value(task, key), target, op)]
    lines = ["FILTER %d" % len(hits)]
    for task in hits:
        lines.append("ROW %s %s %d %d" % (task.tid, task.status(), task.pri, task.dur))
    return lines


def plan_lines(registry):
    """Greedy earliest-start packing over the ranked, unfinished tasks."""
    pending = [task for task in registry.ranked() if task.status() != STATUS_DONE]
    cursor = 0
    planned = 0
    slots = []
    for task in pending:
        begin = cursor if cursor > task.start else task.start
        finish = begin + task.dur
        slots.append((begin, task.tid, finish))
        cursor = finish
        planned += task.dur
    slots.sort()
    rate = 0 if cursor == 0 else planned * 10000 // cursor
    lines = ["PLAN %d %d %d" % (len(slots), cursor, rate)]
    for begin, tid, finish in slots:
        lines.append("SLOT %s %d %d" % (tid, begin, finish))
    return lines
