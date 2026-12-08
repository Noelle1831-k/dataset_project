"""Integer statistical rollups and canonical protocol formatters."""
from domain import MAX_BPS


def median_priority(values) -> int:
    """Return an exact integer median, flooring the even middle pair."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    if size % 2 == 1:
        return ordered[size // 2]
    middle = size // 2
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_90(values) -> int:
    """Nearest-rank 90th percentile with a stable integer index."""
    ordered = sorted(values)
    if not ordered:
        return 0
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def render_report(registry) -> str:
    """Build the single-line productivity report."""
    tasks = registry.all_tasks()
    counts = registry.counts()
    estimate, spent = registry.totals()
    size = len(tasks)
    priorities = [task.priority for task in tasks]
    estimates = [task.estimate for task in tasks]
    completion = min(MAX_BPS, spent * MAX_BPS // estimate) if estimate else 0
    average = sum(priorities) * MAX_BPS // size if size else 0
    return (f"OK REPORT tasks={size} open={counts['OPEN']} active={counts['ACTIVE']} "
            f"done={counts['DONE']} estimate={estimate} spent={spent} "
            f"completion_bps={completion} avg_priority_bps={average} "
            f"median_priority={median_priority(priorities)} "
            f"p90_estimate={percentile_90(estimates)}")


def render_task(task) -> str:
    """Render one task using a fixed field order."""
    return (f"TASK id={task.task_id} title={task.title} priority={task.priority} "
            f"estimate={task.estimate} spent={task.spent} "
            f"progress_bps={task.progress_bps()} status={task.status()}")
