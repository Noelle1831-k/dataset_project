"""Productivity statistics and canonical protocol formatters."""

from domain import URGENT_DEADLINE


def task_line(task):
    """Render one filter-visible task record."""
    return "TASK id={} priority={} effort={} deadline={} category={} score={}".format(
        task.task_id, task.priority, task.effort, task.deadline,
        task.category, task.score
    )


def rank_line(position, task):
    """Render one leaderboard entry."""
    return "RANK {} id={} score={} priority={} deadline={}".format(
        position, task.task_id, task.score, task.priority, task.deadline
    )


def aggregate(tasks):
    """Compute the deterministic report fields over all live tasks."""
    count = len(tasks)
    if count == 0:
        return {
            "count": 0, "total_effort": 0, "mean_effort": 0,
            "median_effort": 0, "p90_effort": 0, "urgent": 0,
            "top_category": "none",
        }
    efforts = sorted(task.effort for task in tasks)
    total = sum(efforts)
    median = efforts[count // 2]
    if count % 2 == 0:
        median = (efforts[count // 2 - 1] + median) // 2
    p90 = efforts[min(count - 1, (9 * count) // 10)]
    urgent = sum(1 for task in tasks if task.deadline <= URGENT_DEADLINE)
    category_counts = {}
    for task in tasks:
        category_counts[task.category] = category_counts.get(task.category, 0) + 1
    top_category = sorted(category_counts.items(), key=lambda pair: (-pair[1], pair[0]))[0][0]
    return {
        "count": count,
        "total_effort": total,
        "mean_effort": total // count,
        "median_effort": median,
        "p90_effort": p90,
        "urgent": urgent,
        "top_category": top_category,
    }


def report_line(tasks):
    """Render the single-line productivity report."""
    data = aggregate(tasks)
    return ("REPORT count={} total_effort={} mean_effort={} median_effort={} "
            "p90_effort={} urgent={} top_category={}").format(
        data["count"], data["total_effort"], data["mean_effort"],
        data["median_effort"], data["p90_effort"], data["urgent"],
        data["top_category"])
