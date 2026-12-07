"""Aggregate productivity statistics with integer-only reductions."""

import store


def median_duration(tasks):
    """Lower median for odd counts, floor mean of the middle pair for even."""
    if len(tasks) == 0:
        return 0
    values = []
    for task in tasks:
        values.append(task["duration"])
    values.sort()
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    total = values[middle - 1] + values[middle]
    return total // 2


def compute_stats(db):
    """Reduce the whole store into seven deterministic counters."""
    tasks = store.ordered_tasks(db)
    todo = 0
    done = 0
    duration_sum = 0
    priority_sum = 0
    deadline_min = -1
    for task in tasks:
        if task["status"] == "TODO":
            todo += 1
        else:
            done += 1
        duration_sum += task["duration"]
        priority_sum += task["priority"]
        if deadline_min < 0 or task["deadline"] < deadline_min:
            deadline_min = task["deadline"]
    total = len(tasks)
    average = priority_sum // total if total > 0 else 0
    return {
        "total": total,
        "todo": todo,
        "done": done,
        "duration_sum": duration_sum,
        "avg_priority": average,
        "median_duration": median_duration(tasks),
        "min_deadline": deadline_min,
    }


def handle_stats(db):
    """Format the single STATS response line."""
    stats = compute_stats(db)
    fields = [
        "STATS",
        str(stats["total"]),
        str(stats["todo"]),
        str(stats["done"]),
        str(stats["duration_sum"]),
        str(stats["avg_priority"]),
        str(stats["median_duration"]),
        str(stats["min_deadline"]),
    ]
    return [" ".join(fields)]
