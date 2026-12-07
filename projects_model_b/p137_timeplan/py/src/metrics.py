"""Statistical rollups and canonical output formatting."""
from domain import STATUS_DONE, STATUS_PLANNED, STATUS_OPEN


def median(values):
    """Integer median; even counts use floor of the two central values."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def analyze(registry):
    """Compute integer-only productivity aggregates for every task."""
    tasks = registry.all()
    total_est = 0
    total_spent = 0
    done = 0
    planned = 0
    open_count = 0
    for task in tasks:
        total_est += task.est
        total_spent += task.spent
        if task.status() == STATUS_DONE:
            done += 1
        elif task.status() == STATUS_PLANNED:
            planned += 1
        elif task.status() == STATUS_OPEN:
            open_count += 1
    count = len(tasks)
    util = (total_spent * 10000) // total_est if total_est > 0 else 0
    completion = (done * 10000) // count if count > 0 else 0
    top = None
    if tasks:
        top = min(tasks, key=lambda task: (-task.priority, -task.spent, task.id))
    return {"count": count, "done": done, "planned": planned, "open": open_count,
            "total_est": total_est, "total_spent": total_spent,
            "mean": total_spent // count if count > 0 else 0,
            "median": median([task.spent for task in tasks]), "util": util,
            "completion": completion, "top": top}


def render_task(task):
    """Render one task as a stable single-line record."""
    return "TASK id=%s title=%s priority=%d est=%d spent=%d status=%s deadline=%d start=%d len=%d" % (
        task.id, task.title, task.priority, task.est, task.spent,
        task.status(), task.deadline, task.start, task.length)


def render(stats):
    """Render the three canonical REPORT lines."""
    top = stats["top"]
    top_id = top.id if top is not None else "-"
    top_priority = top.priority if top is not None else 0
    top_spent = top.spent if top is not None else 0
    return [
        "REPORT count=%d done=%d planned=%d open=%d" % (
            stats["count"], stats["done"], stats["planned"], stats["open"]),
        "REPORT total_est=%d total_spent=%d mean=%d median=%d util_bp=%d completion_bp=%d" % (
            stats["total_est"], stats["total_spent"], stats["mean"],
            stats["median"], stats["util"], stats["completion"]),
        "REPORT top=%s priority=%d spent=%d" % (top_id, top_priority, top_spent),
    ]
