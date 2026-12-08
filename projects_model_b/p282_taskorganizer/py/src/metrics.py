"""Statistical rollups and canonical output formatters."""
from domain import score


def task_line(task):
    """Render one task row in stable field order."""
    return "TASK id=%s pri=%d start=%d dur=%d done=%d score=%d" % (
        task.task_id, task.pri, task.start, task.dur, task.done, score(task))


def _earliest(tasks):
    if not tasks:
        return "-"
    return min(tasks, key=lambda task: (task.start, task.task_id)).task_id


def _latest(tasks):
    if not tasks:
        return "-"
    return min(tasks, key=lambda task: (-task.start, task.task_id)).task_id


def report(registry):
    """Compute integer-only descriptive statistics for the current state."""
    tasks = list(registry.tasks.values())
    total, pending, done = registry.counters()
    duration = sum(task.dur for task in tasks)
    scores = sorted(score(task) for task in tasks)
    if total == 0:
        average = median = p90 = 0
    else:
        average = sum(scores) // total
        median = scores[(total - 1) // 2]
        p90 = scores[((total - 1) * 9) // 10]
    line = "REPORT count=%d pending=%d done=%d dur_total=%d avg_score=%d median_score=%d p90_score=%d earliest=%s latest=%s"
    return line % (total, pending, done, duration, average, median, p90, _earliest(tasks), _latest(tasks))
