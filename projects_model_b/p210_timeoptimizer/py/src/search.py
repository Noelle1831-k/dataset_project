"""Predicate filtering, deterministic ordering, and dependency-aware planning."""

from domain import (DomainError, ERR_ARG, DUE_MAX, LIMIT_MAX, MAX_DEPS,
                    decode_int, decode_deps)
from lexer import decode_id


def _parse_filter(values):
    """Validate FILTER keywords and defaults."""
    allowed = {"status", "min_prio", "max_due", "sort", "limit"}
    if any(key not in allowed for key in values):
        raise DomainError(ERR_ARG)
    status = values.get("status", "any")
    if status not in ("any", "pending", "done"):
        raise DomainError(ERR_ARG)
    min_prio = decode_int(values.get("min_prio", "1"), 1, 5)
    max_due = decode_int(values.get("max_due", str(DUE_MAX)), 0, DUE_MAX)
    limit = decode_int(values.get("limit", str(LIMIT_MAX)), 0, LIMIT_MAX)
    sort = values.get("sort", "id")
    if None in (min_prio, max_due, limit) or sort not in ("id", "prio", "due", "dur"):
        raise DomainError(ERR_ARG)
    return status, min_prio, max_due, limit, sort


def _filter_key(task, mode):
    """Build a stable multi-key tuple for each supported sort mode."""
    if mode == "prio":
        return (-task.prio, task.due, task.dur, task.ident)
    if mode == "due":
        return (task.due, -task.prio, task.dur, task.ident)
    if mode == "dur":
        return (task.dur, -task.prio, task.due, task.ident)
    return (task.ident,)


def filter_tasks(tasks, values):
    """Apply predicates and a deterministic sort before taking top-K."""
    status, min_prio, max_due, limit, mode = _parse_filter(values)
    selected = []
    for task in tasks:
        if status == "pending" and task.done:
            continue
        if status == "done" and not task.done:
            continue
        if task.prio < min_prio or task.due > max_due:
            continue
        selected.append(task)
    selected.sort(key=lambda task: _filter_key(task, mode))
    return selected[:limit]


def plan_pending(tasks):
    """Greedily schedule pending tasks while honoring transitive dependencies."""
    done_ids = {task.ident for task in tasks if task.done}
    pending = {task.ident: task for task in tasks if not task.done}
    scheduled = set()
    order = []
    makespan = 0
    late = 0
    total_late = 0
    while pending:
        ready = []
        for task in pending.values():
            if all(dep in done_ids or dep in scheduled for dep in task.deps):
                ready.append(task)
        if not ready:
            raise DomainError(ERR_ARG)
        task = min(ready, key=lambda item: (-item.prio, item.due, item.dur, item.ident))
        del pending[task.ident]
        scheduled.add(task.ident)
        order.append(task.ident)
        makespan += task.dur
        if makespan > task.due:
            late += 1
            total_late += makespan - task.due
    return {"count": len(order), "makespan": makespan, "late": late,
            "total_late": total_late, "order": order}
