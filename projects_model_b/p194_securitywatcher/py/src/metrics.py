"""Exact integer security rollups and report formatting."""

from domain import HIGH_RISK


def collect_metrics(entities):
    """Compute status counts and risk percentiles in basis points."""
    total = len(entities)
    active = 0
    quarantined = 0
    removed = 0
    alerts = 0
    risk_sum = 0
    risks = []
    for entity in entities:
        risk_sum += entity.risk
        risks.append(entity.risk)
        if entity.status == "active":
            active += 1
            if entity.risk >= HIGH_RISK:
                alerts += 1
        elif entity.status == "quarantined":
            quarantined += 1
        else:
            removed += 1
    risks.sort()
    if total == 0:
        average = 0
        median = 0
        p90 = 0
    else:
        average = risk_sum * 100 // total
        middle = total // 2
        if total % 2 == 1:
            median = risks[middle] * 100
        else:
            median = (risks[middle - 1] + risks[middle]) * 50
        rank = (9 * total + 9) // 10
        p90 = risks[rank - 1]
    health = 10000 - average - 250 * alerts
    if health < 0:
        health = 0
    return {"total": total, "active": active, "quarantined": quarantined,
            "removed": removed, "alerts": alerts, "avg_bp": average,
            "median_bp": median, "p90": p90, "health": health}


def format_report(summary):
    """Format a stable REPORT line with all metrics in fixed order."""
    return ("REPORT total=%(total)d active=%(active)d "
            "quarantined=%(quarantined)d removed=%(removed)d "
            "alerts=%(alerts)d avg_bp=%(avg_bp)d median_bp=%(median_bp)d "
            "p90=%(p90)d health=%(health)d") % summary
