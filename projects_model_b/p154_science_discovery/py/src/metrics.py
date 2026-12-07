"""Integer-only aggregate metrics and report formatting."""
from domain import STATUS_LABELS, STATUS_REMOVED, status_name


def calculate(registry):
    """Compute counts, lower median, nearest-rank p90, and outlier count."""
    values = []
    states = [0, 0, 0, 0]
    total = 0
    for experiment in registry.all():
        states[experiment.status] += 1
        if experiment.status == STATUS_REMOVED:
            continue
        total += experiment.score
        values.append(experiment.score)
    visible = len(values)
    if visible == 0:
        return {"visible": 0, "states": states, "sum": 0, "mean": 0,
                "median": 0, "p90": 0, "max": 0, "min": 0, "outliers": 0}
    values.sort()
    mean = total // visible
    median = values[(visible - 1) // 2]
    percentile = values[(9 * visible + 9) // 10 - 1]
    outliers = 0
    if mean > 0:
        for value in values:
            if value > mean * 2:
                outliers += 1
    return {"visible": visible, "states": states, "sum": total, "mean": mean,
            "median": median, "p90": percentile, "max": values[-1],
            "min": values[0], "outliers": outliers}


def render_report(stats):
    """Build the three stable REPORT output lines."""
    states = stats["states"]
    state_line = "STATE open=%d active=%d verified=%d removed=%d" % tuple(states)
    stat_line = ("STAT mean=%d median=%d p90=%d max=%d min=%d sum=%d outliers=%d"
                 % (stats["mean"], stats["median"], stats["p90"], stats["max"],
                    stats["min"], stats["sum"], stats["outliers"]))
    return ["COUNT %d" % stats["visible"], state_line, stat_line]
