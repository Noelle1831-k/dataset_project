"""Integer statistical rollups and fixed-format report rendering."""
from domain import DomainError, STATUS_COMPLETED


def median_value(values):
    """Lower median by integer index, avoiding float interpolation."""
    ordered = sorted(values)
    index = (len(ordered) - 1) // 2
    return ordered[index]


def percentile90(values):
    """Nearest-rank p90 using a floored integer index."""
    ordered = sorted(values)
    index = ((len(ordered) - 1) * 90) // 100
    return ordered[index]


def summarize(items):
    """Compute the integer metric bundle shared by all report lines."""
    count = len(items)
    planned = sum(item.minutes for item in items)
    actual = sum(item.actual for item in items)
    scores = [item.score for item in items]
    total = 0
    for score in scores:
        total = total + score
    mean = total // count
    completed = 0
    for item in items:
        if item.status == STATUS_COMPLETED:
            completed = completed + 1
    return {
        "count": count,
        "planned": planned,
        "actual": actual,
        "mean": mean,
        "median": median_value(scores),
        "p90": percentile90(scores),
        "best": max(scores),
        "completed": completed,
    }


def report_lines(registry, lang):
    """REPORT <lang>: four canonical lines or ERR EMPTY."""
    items = registry.by_lang(lang)
    if not items:
        raise DomainError("EMPTY")
    stats = summarize(items)
    return [
        "LANG {} COUNT {}".format(lang, stats["count"]),
        "MINUTES planned={} actual={}".format(stats["planned"], stats["actual"]),
        "SCORE mean={} median={} p90={} best={}".format(
            stats["mean"], stats["median"], stats["p90"], stats["best"]),
        "STATUS completed={} planned={}".format(
            stats["completed"], stats["count"] - stats["completed"]),
    ]
