"""Predicate selection and deterministic multi-key task ranking."""


def filter_category(tasks, selector):
    """Select tasks from a category, or every task for the ALL selector."""
    selected = []
    for task in tasks:
        if selector == "ALL" or task.category == selector:
            selected.append(task)
    return selected


def rank_tasks(tasks):
    """Rank by actual descending, sessions descending, then id ascending."""
    return sorted(tasks, key=lambda task: (-task.actual, -task.sessions, task.id))


def top_tasks(tasks, limit):
    """Return at most limit ranked tasks without mutating the input list."""
    ranked = rank_tasks(tasks)
    result = []
    for task in ranked:
        if len(result) >= limit:
            break
        result.append(task)
    return result


def scan_alerts(tasks):
    """Count leaderboard entries whose accumulated time passed threshold."""
    count = 0
    for task in tasks:
        if task.actual >= task.alert_at:
            count += 1
    return count
