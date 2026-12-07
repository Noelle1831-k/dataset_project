"""Statistical rollups and canonical output formatters."""
from domain import utilization


def median_of(cents_sorted):
    """Integer median: middle element or floored mean of the two middles."""
    count = len(cents_sorted)
    if count == 0:
        return 0
    if count % 2 == 1:
        return cents_sorted[count // 2]
    left = cents_sorted[count // 2 - 1]
    right = cents_sorted[count // 2]
    return (left + right) // 2


def percentile_of(cents_sorted, pct):
    """Nearest-rank percentile computed with integer index math."""
    if not cents_sorted:
        return 0
    index = pct * (len(cents_sorted) - 1) // 100
    return cents_sorted[index]


def summarize(records):
    """Compute count/total/mean/median/p90/min/max and outlier count."""
    values = [rec.cents for rec in records]
    values.sort()
    result = {"count": len(values), "total": 0, "avg": 0, "median": 0,
              "p90": 0, "max": 0, "min": 0, "outliers": 0, "threshold": 0}
    if not values:
        return result
    total = 0
    for value in values:
        total += value
    avg = total // len(values)
    threshold = avg * 2
    outliers = 0
    for value in values:
        if value > threshold:
            outliers += 1
    result["total"] = total
    result["avg"] = avg
    result["median"] = median_of(values)
    result["p90"] = percentile_of(values, 90)
    result["min"] = values[0]
    result["max"] = values[-1]
    result["threshold"] = threshold
    result["outliers"] = outliers
    return result


def render_report(scope, summary, blocks, categories, rollup, basis, projected):
    """Assemble the REPORT block in canonical line order."""
    label = "all" if scope["category"] is None else "category=" + scope["category"]
    headline = ("REPORT scope=%s count=%d total=%d avg=%d median=%d p90=%d max=%d min=%d"
                % (label, summary["count"], summary["total"], summary["avg"],
                   summary["median"], summary["p90"], summary["max"], summary["min"]))
    lines = [headline]
    lines.append("ROLLUP spend=%d budget=%d remaining=%d util=%d"
                 % (rollup["spend"], rollup["budget"], rollup["remaining"], rollup["util"]))
    for line in blocks:
        lines.append(line)
    lines.append("FORECAST horizon=%d basis_days=%d projected=%d"
                 % (scope["horizon"], basis, projected))
    lines.append("OUTLIERS count=%d threshold=%d"
                 % (summary["outliers"], summary["threshold"]))
    lines.append("END categories=%d" % categories)
    return lines


def render_leaderboard(rows, k, total, categories):
    """Format a LEADERBOARD block with rank, spend and share rows."""
    lines = ["LEADERBOARD k=%d total=%d categories=%d" % (k, total, categories)]
    for row in rows:
        lines.append("%d name=%s spent=%d share=%d"
                     % (row["rank"], row["name"], row["cents"], row["share"]))
    lines.append("END")
    return lines
