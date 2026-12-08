"""Predicate filtering, deterministic sorting, and top-K ranking."""
from domain import (MAX_PRIORITY, MAX_MINUTE, MIN_PRIORITY, clone_task,
                    task_score, task_status)
from lexer import parse_pair, parse_uint

FILTER_KEYS = {"status", "priority", "min_priority", "min_start", "max_start"}
STATUS_VALUES = {"ANY", "PENDING", "ACTIVE", "DONE"}


def parse_filter(pairs):
    """Decode and validate FILTER predicates."""
    criteria = {"status": "ANY", "priority": None, "min_priority": None,
                "min_start": None, "max_start": None}
    seen = set()
    for token in pairs:
        decoded = parse_pair(token)
        if decoded is None:
            return None, "SYNTAX"
        key, raw = decoded
        if key in seen:
            return None, "SYNTAX"
        seen.add(key)
        if key not in FILTER_KEYS:
            return None, "BAD_FIELD"
        if key == "status":
            if raw not in STATUS_VALUES:
                return None, "BAD_FIELD"
            criteria["status"] = raw
            continue
        low = MIN_PRIORITY if key == "priority" or key == "min_priority" else 0
        high = MAX_PRIORITY if key == "priority" or key == "min_priority" else MAX_MINUTE
        value, error = parse_uint(raw, low, high)
        if error is not None:
            return None, error
        criteria[key] = value
    return criteria, None


def filter_tasks(tasks, criteria):
    """Apply inclusive predicates and the canonical filter ordering."""
    selected = []
    for task in tasks:
        status = task_status(task)
        if criteria["status"] != "ANY" and status != criteria["status"]:
            continue
        if criteria["priority"] is not None and task.priority != criteria["priority"]:
            continue
        if criteria["min_priority"] is not None and task.priority < criteria["min_priority"]:
            continue
        if criteria["min_start"] is not None and task.start < criteria["min_start"]:
            continue
        if criteria["max_start"] is not None and task.start > criteria["max_start"]:
            continue
        selected.append(clone_task(task))
    selected.sort(key=lambda task: (task.start, -task.priority, task.id))
    return selected


def rank_tasks(tasks, limit):
    """Return the highest-scoring tasks with full deterministic tie-breaking."""
    ranked = sorted(tasks, key=lambda task: (-task_score(task), -task.priority,
                                             task.start, task.id))
    return [clone_task(task) for task in ranked[:limit]]
