"""Integer statistical rollups and canonical output formatters."""

from domain import OUTLIER_RISK


def compute_stats(records):
    """Aggregate counters and integer risk percentiles."""
    total = 0
    clean = 0
    suspect = 0
    infected = 0
    quarantined = 0
    outliers = 0
    drifted = 0
    risks = []
    for rec in records:
        total += 1
        risks.append(rec.risk)
        if rec.risk <= 3000:
            clean += 1
        elif rec.risk <= 7000:
            suspect += 1
        else:
            infected += 1
        if rec.quarantine:
            quarantined += 1
        if rec.risk >= OUTLIER_RISK:
            outliers += 1
        if rec.drifted():
            drifted += 1
    if total == 0:
        return {
            "total": 0, "clean": 0, "suspect": 0, "infected": 0,
            "quarantined": 0, "mean": 0, "median": 0, "p90": 0,
            "max": 0, "outliers": 0, "drifted": 0,
        }
    risks.sort()
    return {
        "total": total,
        "clean": clean,
        "suspect": suspect,
        "infected": infected,
        "quarantined": quarantined,
        "mean": sum(risks) // total,
        "median": risks[(total - 1) // 2],
        "p90": risks[(9 * (total - 1)) // 10],
        "max": risks[-1],
        "outliers": outliers,
        "drifted": drifted,
    }


def format_report(stats):
    """Render the REPORT block as protocol lines."""
    return [
        "count=%d" % stats["total"],
        "clean=%d suspect=%d infected=%d quarantined=%d" % (
            stats["clean"], stats["suspect"], stats["infected"], stats["quarantined"]),
        "meanrisk=%d" % stats["mean"],
        "medianrisk=%d" % stats["median"],
        "p90risk=%d" % stats["p90"],
        "maxrisk=%d" % stats["max"],
        "outliers=%d" % stats["outliers"],
        "drifted=%d" % stats["drifted"],
    ]


def format_record(rec):
    """Render one INSPECT line."""
    return ("id=%s path=%s size=%d risk=%d status=%s quarantine=%d digest=%s drift=%d" % (
        rec.rid, rec.path, rec.size_kb, rec.risk, rec.status(),
        rec.quarantine, rec.digest, rec.sealed()))
