"""Exact statistical rollups and canonical output formatters."""

from domain import score_of, status_name


def compute(tasks):
    """Return the REPORT aggregate dictionary for the current task set."""
    count = len(tasks)
    done = 0
    total_duration = 0
    total_score = 0
    scores = []
    for task in tasks:
        if task.status == 1:
            done += 1
        total_duration += task.duration
        value = score_of(task)
        total_score += value
        scores.append(value)
    if count == 0:
        return {"count": 0, "open": 0, "done": 0, "total_duration": 0,
                "mean_score": 0, "median_score": 0, "p90_score": 0,
                "completion_bp": 0}
    scores.sort()
    median = scores[count // 2]
    if count % 2 == 0:
        median = (scores[count // 2 - 1] + scores[count // 2]) // 2
    rank = ((count * 90 + 99) // 100) - 1
    p90 = scores[max(0, min(rank, count - 1))]
    return {"count": count, "open": count - done, "done": done,
            "total_duration": total_duration,
            "mean_score": total_score // count,
            "median_score": median, "p90_score": p90,
            "completion_bp": done * 10000 // count}


def render_report(stats):
    """Format the aggregate dictionary as one protocol line."""
    return ("REPORT count={count} open={open} done={done} "
            "total_duration={total_duration} mean_score={mean_score} "
            "median_score={median_score} p90_score={p90_score} "
            "completion_bp={completion_bp}").format(**stats)


def task_row(task):
    """Format one FILTER row with its derived end minute and score."""
    return (f"ROW {task.id} {task.title} {task.priority} {task.duration} "
            f"{task.start} {task.end} {status_name(task.status)} "
            f"{task.progress} {score_of(task)}")


def render_rows(tasks):
    """Return a FILTER header followed by ordered row lines."""
    lines = [f"FILTER total={len(tasks)}"]
    lines.extend(task_row(task) for task in tasks)
    return lines


def render_leaderboard(tasks):
    """Return a LEADERBOARD header followed by ranked identifier lines."""
    lines = [f"LEADERBOARD n={len(tasks)}"]
    for index, task in enumerate(tasks, 1):
        lines.append(f"RANK {index} {task.id} {score_of(task)}")
    return lines
