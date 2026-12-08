"""Integer statistical rollups and canonical report formatting."""


def calculate_metrics(entries):
    """Compute count, policy hits, integer mean/median and p90."""
    scores = sorted(entry.risk for entry in entries)
    count = len(scores)
    if count == 0:
        return {"count": 0, "blocked": 0, "mean": 0, "median": 0,
                "min": 0, "max": 0, "p90": 0}
    total = 0
    for score in scores:
        total += score
    blocked = sum(1 for score in scores if score >= 700)
    return {
        "count": count,
        "blocked": blocked,
        "mean": total // count,
        "median": scores[(count - 1) // 2],
        "min": scores[0],
        "max": scores[-1],
        "p90": scores[((count - 1) * 90) // 100],
    }


def format_report(metrics):
    """Render the fixed key order for the REPORT command."""
    return "REPORT active=%d blocked=%d mean=%d median=%d min=%d max=%d p90=%d" % (
        metrics["count"], metrics["blocked"], metrics["mean"],
        metrics["median"], metrics["min"], metrics["max"], metrics["p90"])


def build_report(entries):
    """Calculate and format a report in one stable call."""
    return format_report(calculate_metrics(entries))
