"""Exact integer metrics and canonical output formatting."""

from domain import status_of, is_alerting


def utilization_bp(actual, budget):
    """Scaled percentage rounded down, always non-negative."""
    if budget <= 0:
        return 0
    return (actual * 10_000) // budget


def median_value(values):
    """Integer median: middle value, or floor mean of the two middles."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest-rank 90th percentile using zero-based integer indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * (len(ordered) - 1)) // 10
    return ordered[index]


def report_line(task):
    """Format one task report, including threshold and running state."""
    util = utilization_bp(task.actual, task.budget)
    alert = 1 if is_alerting(task) else 0
    return (
        f"REPORT {task.id} {task.name} {task.category} {task.budget} "
        f"{task.actual} {util} {task.sessions} {task.alert_at} "
        f"{status_of(task)} {alert}"
    )


def summary_line(tasks):
    """Roll up count, totals, floor mean, median, p90, and alert count."""
    count = len(tasks)
    total_actual = 0
    total_budget = 0
    alerts = 0
    values = []
    for task in tasks:
        total_actual += task.actual
        total_budget += task.budget
        values.append(task.actual)
        if is_alerting(task):
            alerts += 1
    average = total_actual // count if count else 0
    return (
        f"SUMMARY {count} {total_actual} {total_budget} {average} "
        f"{median_value(values)} {percentile90(values)} {alerts}"
    )


def rank_line(position, task):
    """Format one stable leaderboard row."""
    util = utilization_bp(task.actual, task.budget)
    alert = 1 if is_alerting(task) else 0
    return (
        f"RANK {position} {task.id} {task.actual} {util} "
        f"{task.sessions} {alert}"
    )


def leaderboard_header(selector, shown):
    return f"LEADERBOARD {selector} {shown}"
