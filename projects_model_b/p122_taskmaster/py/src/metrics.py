"""Integer-only statistical rollups and canonical report rendering."""


def _median(values):
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def _p90(values):
    if not values:
        return 0
    rank = (9 * len(values) + 9) // 10
    return values[rank - 1]


def calculate(repo):
    """Compute report fields from the current repository."""
    total, pending, done, duration = repo.counts()
    durations = sorted(task.duration for task in repo.tasks.values())
    pending_load = sum(
        task.duration for task in repo.tasks.values() if task.status == "pending"
    )
    long_tasks = sum(1 for value in durations if value > 120)
    mean = duration // total if total else 0
    return {
        "tasks": total,
        "pending": pending,
        "done": done,
        "total": duration,
        "mean": mean,
        "median": _median(durations),
        "p90": _p90(durations),
        "long": long_tasks,
        "load": pending_load,
        "alert": "high" if pending_load > 480 else "normal",
    }


def report(repo):
    """Render one integer-only REPORT record."""
    data = calculate(repo)
    return (
        f"REPORT tasks={data['tasks']} pending={data['pending']} "
        f"done={data['done']} total={data['total']} mean={data['mean']} "
        f"median={data['median']} p90={data['p90']} long={data['long']} "
        f"load={data['load']} alert={data['alert']}"
    )
