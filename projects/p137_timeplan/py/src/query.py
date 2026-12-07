"""Predicate filtering and deterministic listing queries."""


def matches(task, mode, low, high):
    """Apply status mode and inclusive deadline range in one pass."""
    if task.deadline < low or task.deadline > high:
        return False
    if mode == "open":
        return not task.done
    if mode == "done":
        return task.done
    return True


def select_tasks(store, mode, low, high):
    """Scan the sorted store and collect matching rows."""
    selected = []
    index = 0
    while index < len(store.tasks):
        task = store.tasks[index]
        if matches(task, mode, low, high):
            selected.append(task)
        index += 1
    return selected


def format_task(task):
    """Render a single task row in the stable protocol shape."""
    return "%d %d %d %d %d %s" % (
        task.id, task.deadline, task.duration, task.priority,
        task.progress, task.status()
    )


def list_rows(store, mode, low, high):
    """Return output rows and the terminal count marker."""
    rows = []
    for task in select_tasks(store, mode, low, high):
        rows.append(format_task(task))
    rows.append("END %d" % (len(rows)))
    return rows
