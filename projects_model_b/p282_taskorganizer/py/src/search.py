"""Predicate filtering, multi-key ordering and ranked selection."""
from domain import DomainError, score
from lexer import LexError, as_int, ensure_keys
import metrics

SORTS = ("score", "start", "pri", "id")


def _number(fields, key, lo, hi, default):
    return as_int(fields[key], lo, hi) if key in fields else default


def filter_tasks(registry, args):
    fields = ensure_keys(args, ("status", "pri_min", "pri_max", "start_from", "start_to", "sort", "limit"))
    pri_min = _number(fields, "pri_min", 1, 5, 1)
    pri_max = _number(fields, "pri_max", 1, 5, 5)
    start_from = _number(fields, "start_from", 0, 1000, 0)
    start_to = _number(fields, "start_to", 0, 1000, 1000)
    limit = _number(fields, "limit", 1, 20, 10)
    order = fields.get("sort", "score")
    if order not in SORTS:
        raise LexError("sort")
    status = fields.get("status")
    if status is not None and status not in ("pending", "done"):
        raise LexError("status")
    if pri_min > pri_max or start_from > start_to:
        raise DomainError("RANGE")
    picked = []
    for task in registry.tasks.values():
        if task.pri < pri_min or task.pri > pri_max:
            continue
        if task.start < start_from or task.start > start_to:
            continue
        if status == "pending" and task.done:
            continue
        if status == "done" and not task.done:
            continue
        picked.append(task)
    key = _sort_key(order)
    picked.sort(key=key)
    selected = picked[:limit]
    lines = ["RESULT count=%d" % len(selected)]
    for task in selected:
        lines.append(metrics.task_line(task))
    return lines


def _sort_key(order):
    if order == "start":
        return lambda task: (task.start, task.task_id)
    if order == "pri":
        return lambda task: (task.pri, task.start, task.task_id)
    if order == "id":
        return lambda task: (task.task_id,)
    return lambda task: (-score(task), task.start, task.task_id)


def leaderboard(registry, args):
    fields = ensure_keys(args, ("limit",))
    limit = _number(fields, "limit", 1, 20, 10)
    picked = [task for task in registry.tasks.values() if not task.done]
    picked.sort(key=lambda task: (-score(task), task.start, task.task_id))
    selected = picked[:limit]
    lines = ["LEADERBOARD count=%d" % len(selected)]
    for index, task in enumerate(selected, 1):
        lines.append("RANK n=%d id=%s score=%d" % (index, task.task_id, score(task)))
    return lines
