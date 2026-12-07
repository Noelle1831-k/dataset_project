"""Predicate filtering, deterministic ordering and owner rankings."""


def matches(task, status, min_priority):
    if status != "ANY" and task.status != status:
        return False
    return task.priority >= min_priority


def ordering(task):
    return (-task.priority, task.due, task.task_id)


def filter_tasks(tasks, status, min_priority):
    selected = []
    for task in tasks:
        if matches(task, status, min_priority):
            selected.append(task)
    return sorted(selected, key=ordering)


def leaderboard(tasks, limit):
    rows = []
    for owner in sorted({task.owner for task in tasks}):
        owned = [task for task in tasks if task.owner == owner]
        done = [task for task in owned if task.status == "DONE"]
        done_points = sum(task.points for task in done)
        rows.append((owner, len(done), done_points))
    rows.sort(key=lambda row: (-row[2], -row[1], row[0]))
    return rows[:limit]
