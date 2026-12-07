"""Integer statistical rollups and canonical line formatters."""
from domain import predict


def _median(values):
    if not values:
        return 0
    n = len(values)
    mid = n // 2
    if n % 2:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def _nearest_rank(values, numerator, denominator):
    if not values:
        return 0
    index = (numerator * len(values) + denominator - 1) // denominator - 1
    return values[index]


def report(registry, hour, alerts):
    values = []
    for segment in registry.open_segments():
        values.append(predict(segment, hour)["delay"])
    values.sort()
    total_delay = sum(values)
    count = len(values)
    mean_tenths = total_delay * 10 // count if count else 0
    congested = 0
    for value in values:
        if value >= 300:
            congested += 1
    return {
        "total": registry.count(), "open": count,
        "closed": registry.count() - count, "alerts": alerts,
        "mean_tenths": mean_tenths, "median": _median(values),
        "p90": _nearest_rank(values, 9, 10),
        "max": values[-1] if values else 0, "congested": congested,
    }


def format_filter(corridor, hour, max_delay, rows):
    ids = ",".join(row[0] for row in rows) if rows else "-"
    return "FILTER corridor=%s hour=%d max_delay=%d count=%d ids=%s" % (
        corridor, hour, max_delay, len(rows), ids)


def format_leaderboard(hour, limit, rows, total):
    lines = ["LEADERBOARD hour=%d k=%d count=%d total=%d" % (
        hour, limit, len(rows), total)]
    rank = 0
    for delay, sid, level in rows:
        rank += 1
        lines.append("RANK rank=%d id=%s delay_sec=%d level=%s" % (
            rank, sid, delay, level))
    return lines


def format_report(hour, stats):
    return ("REPORT hour=%d total=%d open=%d closed=%d alerts=%d "
            "mean_delay_tenths=%d median_delay=%d p90_delay=%d "
            "max_delay=%d congested=%d") % (
        hour, stats["total"], stats["open"], stats["closed"], stats["alerts"],
        stats["mean_tenths"], stats["median"], stats["p90"],
        stats["max"], stats["congested"])
