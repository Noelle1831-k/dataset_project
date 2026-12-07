"""Portfolio rollups, exact integer percentiles, and report formatting."""
from domain import territory_score


def compute_report(entities, history_depth):
    """Aggregate active territories without introducing floating point."""
    count = len(entities)
    total_quota = sum(entity.quota for entity in entities)
    total_revenue = sum(entity.revenue for entity in entities)
    total_customers = sum(entity.customers for entity in entities)
    scores = sorted(territory_score(entity) for entity in entities)
    if total_quota > 0:
        attainment = min((total_revenue * 10000) // total_quota, 10000)
    else:
        attainment = 0
    total_score = sum(scores)
    mean_score = total_score // count if count else 0
    if count == 0:
        median_score = 0
        p90_score = 0
    elif count % 2:
        median_score = scores[count // 2]
    else:
        median_score = (scores[count // 2 - 1] + scores[count // 2]) // 2
    if count:
        p90_score = scores[((count - 1) * 90) // 100]
    else:
        p90_score = 0
    low_coverage = sum(1 for score in scores if score < 4000)
    return {
        "count": count,
        "quota": total_quota,
        "revenue": total_revenue,
        "customers": total_customers,
        "attainment": attainment,
        "mean": mean_score,
        "median": median_score,
        "p90": p90_score,
        "low": low_coverage,
        "history": history_depth,
    }


def format_report(report):
    """Render one stable key=value aggregate protocol line."""
    return (
        f"OK REPORT N={report['count']} QUOTA={report['quota']} "
        f"REVENUE={report['revenue']} CUSTOMERS={report['customers']} "
        f"ATTAINMENT_BPS={report['attainment']} MEAN_SCORE={report['mean']} "
        f"MEDIAN_SCORE={report['median']} P90_SCORE={report['p90']} "
        f"LOW_COVERAGE={report['low']} HISTORY={report['history']}"
    )
