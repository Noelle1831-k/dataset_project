"""Statistical rollups and canonical report formatters."""

from domain import is_stalled


def compute_median(values):
    """Integer floor median; empty input yields zero."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def collect_stats(registry):
    """Accumulate totals, floored means, median and status buckets."""
    projects = registry.all_projects()
    count = len(projects)
    budget_total = 0
    progress_total = 0
    risk_total = 0
    progress_values = []
    for project in projects:
        budget_total += project.budget
        progress_total += project.progress
        risk_total += project.risk()
        progress_values.append(project.progress)
    budget_mean = 0
    progress_mean = 0
    if count > 0:
        budget_mean = budget_total // count
        progress_mean = progress_total // count
    counts = registry.status_counts()
    return {
        "count": count,
        "budget_total": budget_total,
        "budget_mean": budget_mean,
        "progress_mean": progress_mean,
        "progress_median": compute_median(progress_values),
        "risk_total": risk_total,
        "status_open": counts["OPEN"],
        "status_hold": counts["HOLD"],
        "status_done": counts["DONE"],
    }


def format_report(stats):
    """Render the aggregate REPORT line."""
    return ("REPORT count=%d budget_total=%d budget_mean=%d progress_mean=%d "
            "progress_median=%d risk_total=%d status_open=%d status_hold=%d "
            "status_done=%d" % (stats["count"], stats["budget_total"],
                                stats["budget_mean"], stats["progress_mean"],
                                stats["progress_median"], stats["risk_total"],
                                stats["status_open"], stats["status_hold"],
                                stats["status_done"]))


def build_report(registry):
    """Full report output: aggregate line followed by stall alerts."""
    stats = collect_stats(registry)
    lines = [format_report(stats)]
    for project in registry.all_projects():
        if is_stalled(project):
            lines.append("ALERT id=%s reason=STALLED" % project.pid)
    return lines
