"""Predicate filtering, multi-key sorting, and top-K leaderboards."""

from domain import task_line


def _primary(task, sort_key):
    if sort_key == "title":
        return task.title
    if sort_key == "priority":
        return task.priority
    if sort_key == "duration":
        return task.duration
    if sort_key == "start":
        return task.start
    return task.task_id


def select_tasks(tasks, criteria):
    """Apply status, priority, and scheduled predicates."""
    selected = []
    status = criteria.get("status")
    scheduled = criteria.get("scheduled")
    pmin = criteria.get("pmin", 0)
    pmax = criteria.get("pmax", 100)
    for task in tasks:
        if status is not None and task.status != status:
            continue
        if task.priority < pmin or task.priority > pmax:
            continue
        if scheduled is True and not task.is_scheduled():
            continue
        if scheduled is False and task.is_scheduled():
            continue
        selected.append(task)
    return selected


def order_tasks(tasks, sort_key, order):
    """Sort by chosen key then id, keeping id ascending on descending sorts."""
    ordered = sorted(tasks, key=lambda task: task.task_id)
    ordered = sorted(ordered, key=lambda task: _primary(task, sort_key), reverse=order == "desc")
    return ordered


def filter_lines(tasks, criteria):
    """Return canonical task lines for a FILTER request."""
    selected = select_tasks(tasks, criteria)
    selected = order_tasks(selected, criteria.get("sort", "id"), criteria.get("order", "asc"))
    lines = []
    for task in selected[:criteria.get("limit", 100)]:
        lines.append(task_line(task))
    return lines


def leaderboard_lines(tasks, count):
    """Rank by priority descending, duration ascending, then id."""
    ordered = sorted(tasks, key=lambda task: (-task.priority, task.duration, task.task_id))
    lines = []
    for index, task in enumerate(ordered[:count], start=1):
        lines.append("rank=%d id=%s priority=%d duration=%d" % (index, task.task_id, task.priority, task.duration))
    return lines
