"""Deterministic multi-key ordering and top-K ranking."""

import store


def sort_tasks(tasks):
    """Key = priority descending, remaining ascending, id ascending."""
    ordered = list(tasks)
    ordered.sort(key=lambda t: (-t["prio"], t["rem"], t["id"]))
    return ordered


def order_active(state):
    """Scheduler candidate list for the current day."""
    return sort_tasks(store.active_tasks(state))


def rank_report(state, k):
    """Top-K ACTIVE tasks; k larger than the pool simply clamps."""
    pool = order_active(state)
    limit = k if k < len(pool) else len(pool)
    lines = ["OK RANK %d" % limit]
    pos = 1
    while pos <= limit:
        task = pool[pos - 1]
        lines.append("R %d %s %d %d" % (pos, task["id"], task["prio"], task["rem"]))
        pos += 1
    return lines


def best_task(state):
    """Highest-priority ACTIVE task, or None when the queue drained."""
    pool = order_active(state)
    if len(pool) == 0:
        return None
    return pool[0]
