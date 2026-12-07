"""Statistical rollups and canonical output formatting."""

from domain import STATUSES, risk_score


def _median(sorted_values):
    """Compute floor median from an already sorted integer list."""
    count = len(sorted_values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def compute_metrics(records):
    """Aggregate counts, confidence statistics, and risk totals."""
    count = len(records)
    confidences = sorted(record["confidence"] for record in records)
    total_conf = sum(confidences)
    total_risk = sum(risk_score(record) for record in records)
    maxima = max((risk_score(record) for record in records), default=0)
    counts = {status: 0 for status in STATUSES}
    for record in records:
        counts[record["status"]] += 1
    p90_index = (90 * (count - 1)) // 100 if count else 0
    return {
        "total": count,
        "status": counts,
        "avg_confidence": total_conf // count if count else 0,
        "median_confidence": _median(confidences),
        "p90_confidence": confidences[p90_index] if count else 0,
        "total_risk": total_risk,
        "max_risk": maxima,
    }


def format_summary(stats):
    """Render the single-line REPORT aggregate."""
    counts = stats["status"]
    return (
        "REPORT total={} open={} investigating={} mitigated={} closed={} "
        "avg_confidence={} median_confidence={} p90_confidence={} "
        "total_risk={} max_risk={}".format(
            stats["total"], counts["OPEN"], counts["INVESTIGATING"],
            counts["MITIGATED"], counts["CLOSED"], stats["avg_confidence"],
            stats["median_confidence"], stats["p90_confidence"],
            stats["total_risk"], stats["max_risk"],
        )
    )


def format_threat(record):
    """Render one canonical threat detail line."""
    return (
        "THREAT id={} severity={} confidence={} status={} source={} host={} "
        "risk={}".format(
            record["id"], record["severity"], record["confidence"],
            record["status"], record["source"], record["host"],
            risk_score(record),
        )
    )
