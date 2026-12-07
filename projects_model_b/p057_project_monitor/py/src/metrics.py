"""Portfolio statistics, integer percentiles and canonical output formatting."""

from domain import PROGRESS_MAX, RISK_CRITICAL, derive_status, risk_score


def integer_mean(values):
    """Floor integer mean, with an explicit empty-case zero."""
    if not values:
        return 0
    return sum(values) // len(values)


def integer_median(sorted_values):
    """Exact lower-middle integer median for even counts."""
    if not sorted_values:
        return 0
    middle = len(sorted_values) // 2
    if len(sorted_values) % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def nearest_rank_p90(sorted_values):
    """Return the nearest-rank 90th percentile using integer indexing."""
    if not sorted_values:
        return 0
    index = ((len(sorted_values) - 1) * 9) // 10
    return sorted_values[index]


def calculate(projects):
    """Build the complete integer report summary."""
    if not projects:
        return {"count": 0, "budget": 0, "spent": 0, "utilization": 0,
                "avg_progress": 0, "median_progress": 0, "p90_progress": 0,
                "risk_mean": 0, "outliers": 0, "done": 0, "critical": 0}
    progress_values = sorted(project.progress for project in projects)
    total_budget = sum(project.budget for project in projects)
    total_spent = sum(project.spent for project in projects)
    risks = [risk_score(project) for project in projects]
    return {
        "count": len(projects),
        "budget": total_budget,
        "spent": total_spent,
        "utilization": (total_spent * 10000) // total_budget if total_budget else 0,
        "avg_progress": integer_mean(progress_values),
        "median_progress": integer_median(progress_values),
        "p90_progress": nearest_rank_p90(progress_values),
        "risk_mean": integer_mean(risks),
        "outliers": sum(1 for value in risks if value >= RISK_CRITICAL),
        "done": sum(1 for item in progress_values if item >= PROGRESS_MAX),
        "critical": sum(1 for item in projects
                        if derive_status(item) == "critical"),
    }


def render_report(projects):
    """Format the one-line aggregate report."""
    summary = calculate(projects)
    return ("OK REPORT count=%d total_budget=%d total_spent=%d utilization_bp=%d "
            "avg_progress=%d median_progress=%d p90_progress=%d risk_mean=%d "
            "outliers=%d done=%d critical=%d" %
            (summary["count"], summary["budget"], summary["spent"],
             summary["utilization"], summary["avg_progress"],
             summary["median_progress"], summary["p90_progress"],
             summary["risk_mean"], summary["outliers"], summary["done"],
             summary["critical"]))


def render_project(project):
    """Format one stable project line used by FILTER output."""
    return ("PROJECT id=%s status=%s budget=%d deadline=%d progress=%d "
            "spent=%d risk=%d" %
            (project.ident, derive_status(project), project.budget,
             project.deadline, project.progress, project.spent,
             risk_score(project)))
