"""Statistical rollups and canonical output formatting."""
from domain import MAX_MINUTE, task_end, task_status


def render_task(task):
    """Render one task in the stable field order."""
    return ("TASK id={} title={} priority={} duration={} start={} end={} "
            "progress={} status={}").format(task.id, task.title, task.priority,
                                            task.duration, task.start,
                                            task_end(task), task.progress,
                                            task_status(task))


def render_rank(position, task):
    """Render one leaderboard row including its derived score."""
    from domain import task_score
    return "RANK rank={} id={} score={} progress={} status={}".format(
        position, task.id, task_score(task), task.progress, task_status(task))


def percent_rollup(tasks):
    """Compute the integer-only report fields."""
    count = len(tasks)
    if count == 0:
        return {"tasks": 0, "pending": 0, "active": 0, "done": 0,
                "total_minutes": 0, "avg_progress": 0, "median_duration": 0,
                "p90_start": 0, "outliers": 0, "utilization_bps": 0}
    pending = sum(1 for task in tasks if task_status(task) == "PENDING")
    active = sum(1 for task in tasks if task_status(task) == "ACTIVE")
    done = sum(1 for task in tasks if task_status(task) == "DONE")
    total_minutes = sum(task.duration for task in tasks)
    avg_progress = sum(task.progress for task in tasks) // count
    durations = sorted(task.duration for task in tasks)
    median_duration = durations[(count - 1) // 2]
    starts = sorted(task.start for task in tasks)
    p90_index = (9 * count + 9) // 10 - 1
    p90_start = starts[max(0, p90_index)]
    mean_duration = total_minutes // count
    outliers = sum(1 for task in tasks if task.duration > 2 * mean_duration)
    utilization_bps = total_minutes * 10000 // MAX_MINUTE
    return {"tasks": count, "pending": pending, "active": active, "done": done,
            "total_minutes": total_minutes, "avg_progress": avg_progress,
            "median_duration": median_duration, "p90_start": p90_start,
            "outliers": outliers, "utilization_bps": utilization_bps}


def render_report(tasks):
    """Render the single-line REPORT response."""
    values = percent_rollup(tasks)
    return ("OK REPORT tasks={tasks} pending={pending} active={active} "
            "done={done} total_minutes={total_minutes} "
            "avg_progress={avg_progress} median_duration={median_duration} "
            "p90_start={p90_start} outliers={outliers} "
            "utilization_bps={utilization_bps}").format(**values)
