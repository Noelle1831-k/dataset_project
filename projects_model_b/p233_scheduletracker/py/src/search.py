"""Predicate filtering, deterministic ordering, and top-K selection."""

from domain import DAY_MINUTES


def filter_tasks(tasks, window_start, window_end, minimum_priority):
    """Select overlapping tasks meeting the priority floor."""
    selected = []
    for task in tasks:
        if task.start >= window_end or task.finish() <= window_start:
            continue
        if task.priority < minimum_priority:
            continue
        selected.append(task)
    selected.sort(key=lambda task: (task.start, -task.priority,
                                    -task.duration, task.task_id))
    return selected


def leaderboard(tasks, limit):
    """Rank tasks by score and stable domain tie-breakers."""
    ranked = list(tasks)
    ranked.sort(key=lambda task: (-task.score(), -task.priority,
                                  -task.duration, task.start, task.task_id))
    if limit == 0:
        return []
    return ranked[:limit]


def best_task(tasks):
    """Return the highest-ranked task or None for an empty collection."""
    top = leaderboard(tasks, 1)
    if not top:
        return None
    return top[0]


def render_filter(tasks):
    """Format a filter result header followed by canonical task rows."""
    lines = ["RESULT %d" % len(tasks)]
    for task in tasks:
        lines.append("TASK %d %s %d %d %d" % (task.task_id, task.name,
                                              task.start, task.duration,
                                              task.priority))
    return lines


def render_leaderboard(tasks):
    """Format ranked rows with one-based positions and integer scores."""
    lines = ["LEADERBOARD %d" % len(tasks)]
    position = 1
    for task in tasks:
        lines.append("RANK %d %d %s %d" % (position, task.task_id, task.name,
                                           task.score()))
        position += 1
    return lines


def window_is_full_day(window_start, window_end):
    """Check whether a window spans the complete scheduling day."""
    return window_start == 0 and window_end == DAY_MINUTES
