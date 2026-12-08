"""Integer statistical rollups and canonical report formatting."""
from domain import DONE, trunc_div
from registry import summarize


def mean_of(values):
    """Truncating-toward-zero integer mean."""
    return trunc_div(sum(values), len(values))


def median_of(values):
    """Lower-middle integer median for even-sized samples."""
    if not values:
        return 0
    mid = len(values) // 2
    if len(values) % 2 == 1:
        return values[mid]
    return trunc_div(values[mid - 1] + values[mid], 2)


def percentile_of(values, pct):
    """Nearest-rank percentile over a pre-sorted sample."""
    if not values:
        return 0
    idx = (pct * (len(values) - 1)) // 100
    return values[idx]


def score_summary(tasks):
    """Return sorted score sample plus mean/median/p90/min/max."""
    values = sorted(task.score() for task in tasks)
    return {
        "values": values,
        "mean": mean_of(values),
        "median": median_of(values),
        "p90": percentile_of(values, 90),
        "min": values[0] if values else 0,
        "max": values[-1] if values else 0,
    }


def report_lines(registry, tick):
    """Four-line canonical REPORT payload."""
    snap = summarize(registry)
    counts = snap["counts"]
    effort = snap["effort"]
    stats = score_summary(snap["tasks"])
    late = 0
    for task in snap["tasks"]:
        if task.due <= tick and task.status != DONE:
            late += 1
    head = "REPORT tick=%d total=%d todo=%d doing=%d done=%d blocked=%d" % (
        tick, snap["total"], counts["TODO"], counts["DOING"], counts["DONE"], counts["BLOCKED"])
    load = "EFFORT todo=%d doing=%d done=%d blocked=%d" % (
        effort["TODO"], effort["DOING"], effort["DONE"], effort["BLOCKED"])
    score = "SCORE mean=%d median=%d p90=%d max=%d min=%d" % (
        stats["mean"], stats["median"], stats["p90"], stats["max"], stats["min"])
    return [head, load, score, "LATE n=%d" % late]
