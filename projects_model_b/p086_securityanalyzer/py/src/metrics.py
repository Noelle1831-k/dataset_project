"""Statistical rollups and canonical output formatting."""


def summarise(values):
    """Return integer mean/median/p90/spread/outlier counts."""
    stats = {"count": 0, "mean": 0, "median": 0, "p90": 0, "spread": 0, "outliers": 0}
    if not values:
        return stats
    ordered = sorted(values)
    size = len(ordered)
    total = 0
    for value in ordered:
        total += value
    mean = total // size
    median = ordered[(size - 1) // 2]
    index = (9 * size) // 10
    if index > size - 1:
        index = size - 1
    p90 = ordered[index]
    spread = ordered[size - 1] - ordered[0]
    outliers = 0
    limit = 2 * mean
    for value in ordered:
        if value > limit:
            outliers += 1
    stats["count"] = size
    stats["mean"] = mean
    stats["median"] = median
    stats["p90"] = p90
    stats["spread"] = spread
    stats["outliers"] = outliers
    return stats


def format_asset(asset):
    return "ASSET id=%s host=%s crit=%d open=%d closed=%d risk=%d posture=%d top=%s" % (
        asset.asset_id,
        asset.host,
        asset.crit,
        len(asset.open_rows()),
        asset.closed_count(),
        asset.risk(),
        asset.posture(),
        asset.top_severity(),
    )


def format_finding(row):
    return "FINDING asset=%s cve=%s sev=%s cvss=%d status=%s risk=%d" % (
        row.asset_id,
        row.cve,
        row.sev,
        row.cvss,
        row.status,
        row.risk(),
    )


def format_stats(stats):
    return "METRICS mean=%d median=%d p90=%d spread=%d outliers=%d" % (
        stats["mean"],
        stats["median"],
        stats["p90"],
        stats["spread"],
        stats["outliers"],
    )
