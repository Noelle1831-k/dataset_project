"""Statistical rollups and canonical output rendering."""
from domain import metric_value


def trunc_div(total, count):
    """Integer division truncating toward zero."""
    magnitude = abs(total) // count
    return -magnitude if total < 0 else magnitude


def compute_stats(items):
    """Compute exact integer summaries for a non-empty sample collection."""
    values = sorted(item.value for item in items)
    count = len(values)
    total = sum(values)
    p25 = values[((count - 1) * 25) // 100]
    median = values[((count - 1) * 50) // 100]
    p75 = values[((count - 1) * 75) // 100]
    iqr = p75 - p25
    outliers = 0
    for value in values:
        if 2 * value < 2 * p25 - 3 * iqr or 2 * value > 2 * p75 + 3 * iqr:
            outliers += 1
    return {
        "n": count,
        "sum": total,
        "min": values[0],
        "max": values[-1],
        "mean": trunc_div(total, count),
        "median": median,
        "p25": p25,
        "p75": p75,
        "iqr": iqr,
        "outliers": outliers,
    }


def render_report(items, group):
    """Render the one-line laboratory summary."""
    stats = compute_stats(items)
    return (
        "OK REPORT group={} n={} sum={} min={} max={} mean={} median={} "
        "p25={} p75={} iqr={} outliers={}"
    ).format(
        group, stats["n"], stats["sum"], stats["min"], stats["max"],
        stats["mean"], stats["median"], stats["p25"], stats["p75"],
        stats["iqr"], stats["outliers"]
    )


def render_filter(items):
    """Render a selected sample table."""
    lines = ["OK FILTER count={}".format(len(items))]
    for item in items:
        lines.append(
            "ROW id={} group={} value={} weight={} score={}".format(
                item.sample_id, item.group, item.value, item.weight, item.score
            )
        )
    return "\n".join(lines)


def render_leaderboard(items):
    """Render descending rank rows of already ordered samples."""
    lines = ["OK LEADERBOARD count={}".format(len(items))]
    position = 1
    for item in items:
        lines.append(
            "RANK pos={} id={} score={} value={} weight={}".format(
                position, item.sample_id, item.score, item.value, item.weight
            )
        )
        position += 1
    return "\n".join(lines)
