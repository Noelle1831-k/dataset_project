"""Integer audit metrics, risk rollups, and canonical output formatters."""

from domain import EXPIRED, FAIR, STRONG, WEAK, policy_ok


def format_record(row):
    """Render one filter result in stable field order."""
    verdict = "OK" if policy_ok(row) else "FAIL"
    return "REC id=%s service=%s score=%d status=%s age=%d version=%d policy=%s" % (
        row.ident, row.service, row.score, row.status, row.age, row.version,
        verdict)


def format_rank(rank, row):
    """Render one leaderboard entry with its one-based rank."""
    return "RANK rank=%d id=%s score=%d age=%d status=%s" % (
        rank, row.ident, row.score, row.age, row.status)


def median(values):
    """Return the lower-middle integer median for an ordered value list."""
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def percentile_nearest(values, percent):
    """Nearest-rank percentile with integer-only index arithmetic."""
    count = len(values)
    if count == 0:
        return 0
    rank = (percent * count + 99) // 100
    index = min(count - 1, max(0, rank - 1))
    return values[index]


def compute_report(registry):
    """Build all deterministic rollups from the current active registry."""
    rows = registry.active_rows()
    total = len(rows)
    counts = {STRONG: 0, FAIR: 0, WEAK: 0, EXPIRED: 0}
    scores = []
    risk = 0
    for row in rows:
        counts[row.status] = counts.get(row.status, 0) + 1
        scores.append(row.score)
        if row.status in (WEAK, EXPIRED):
            risk += 1
    scores.sort()
    total_score = 0
    for value in scores:
        total_score += value
    mean = total_score // total if total else 0
    return {
        "total": total,
        "strong": counts[STRONG],
        "fair": counts[FAIR],
        "weak": counts[WEAK],
        "expired": counts[EXPIRED],
        "at_risk": risk,
        "mean": mean,
        "median": median(scores),
        "p90": percentile_nearest(scores, 90),
        "services": registry.service_count(),
    }


def render_report(registry):
    """Format the REPORT command as a fixed ordered line block."""
    data = compute_report(registry)
    return [
        "TOTAL %d" % data["total"],
        "STRONG %d" % data["strong"],
        "FAIR %d" % data["fair"],
        "WEAK %d" % data["weak"],
        "EXPIRED %d" % data["expired"],
        "AT_RISK %d" % data["at_risk"],
        "MEAN %d" % data["mean"],
        "MEDIAN %d" % data["median"],
        "P90 %d" % data["p90"],
        "SERVICES %d" % data["services"],
    ]
