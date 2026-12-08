"""Predicate filtering, multi-key ordering and top-K leaderboards."""

from domain import overlaps


def filter_tasks(tasks, spec):
    """Apply all supplied predicates, then canonical filter order."""
    matched = []
    for task in tasks:
        if "category" in spec and task.category != spec["category"]:
            continue
        if "status" in spec and task.status != spec["status"]:
            continue
        if "priority" in spec and task.priority != spec["priority"]:
            continue
        if "priority_min" in spec and task.priority < spec["priority_min"]:
            continue
        if "priority_max" in spec and task.priority > spec["priority_max"]:
            continue
        if "window" in spec:
            left, right = spec["window"]
            if not overlaps(task.window_start, task.window_end, left, right):
                continue
        if "min_slack" in spec and task.slack < spec["min_slack"]:
            continue
        matched.append(task)
    matched.sort(key=lambda task: (task.slot_start < 0,
                                   task.slot_start if task.slot_start >= 0 else 0,
                                   -task.priority, -task.duration, task.id))
    return matched


def leaderboard(tasks, metric, count, category=None, status=None):
    """Rank entities by an explicit integer metric and stable tie-breakers."""
    selected = [task for task in tasks
                if (category is None or task.category == category)
                and (status is None or task.status == status)]
    if metric == "priority":
        selected.sort(key=lambda task: (-task.priority, -task.duration, task.slack, task.id))
    elif metric == "duration":
        selected.sort(key=lambda task: (-task.duration, -task.priority, task.id))
    elif metric == "start":
        selected.sort(key=lambda task: (task.slot_start < 0,
                                        task.slot_start if task.slot_start >= 0 else 0,
                                        -task.priority, task.id))
    else:
        selected.sort(key=lambda task: (task.slack, -task.priority, task.id))
    return selected[:count]


def metric_value(task, metric):
    """Project one task onto the requested ordering metric."""
    if metric == "priority":
        return task.priority
    if metric == "duration":
        return task.duration
    if metric == "start":
        return task.slot_start
    return task.slack
