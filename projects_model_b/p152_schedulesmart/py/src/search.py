"""Predicate filtering, deterministic sorting, and greedy schedule placement."""

SORT_MODES = ("priority", "deadline", "duration", "id")


def order_tasks(tasks, mode="priority"):
    """Return a new ordered list with an explicit id tie-break."""
    if mode == "deadline":
        return sorted(tasks, key=lambda item: (item.deadline, item.task_id))
    if mode == "duration":
        return sorted(tasks, key=lambda item: (item.duration, item.task_id))
    if mode == "id":
        return sorted(tasks, key=lambda item: item.task_id)
    return sorted(tasks, key=lambda item: (-item.priority, item.task_id))


def filter_tasks(tasks, min_priority=0, max_deadline=1000000,
                 sort_mode="priority", limit=None):
    """Apply inclusive bounds, then order and truncate the result."""
    selected = []
    for task in tasks:
        if task.priority < min_priority or task.deadline > max_deadline:
            continue
        selected.append(task)
    selected = order_tasks(selected, sort_mode)
    if limit is not None:
        selected = selected[:limit]
    return selected


def schedule_tasks(tasks, start, days, capacity):
    """Greedily place highest-priority feasible tasks on earliest days."""
    ordered = sorted(tasks, key=lambda item: (-item.priority, item.deadline,
                                               item.duration, item.task_id))
    used = [0] * days
    plans = [[] for _ in range(days)]
    placed = 0
    missed = 0
    for task in ordered:
        found = False
        last = min(start + days - 1, task.deadline)
        for day in range(start, last + 1):
            index = day - start
            if used[index] + task.duration <= capacity:
                used[index] += task.duration
                plans[index].append(task.task_id)
                placed += 1
                found = True
                break
        if not found:
            missed += 1
    lines = []
    total = 0
    for index in range(days):
        if plans[index]:
            total += used[index]
            lines.append("PLAN day=%d used=%d tasks=%s" % (
                start + index, used[index], ",".join(plans[index])))
    days_used = sum(1 for amount in used if amount > 0)
    utilization = 0
    if days_used > 0:
        utilization = total * 10000 // (days_used * capacity)
    lines.append("SUMMARY scheduled=%d unscheduled=%d days_used=%d utilization=%d" % (
        placed, missed, days_used, utilization))
    return lines
