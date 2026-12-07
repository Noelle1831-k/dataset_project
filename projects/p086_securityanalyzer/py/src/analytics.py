"""Aggregate audit statistics over assets and findings."""

from query import open_findings
from ranking import score_rows


def lower_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) // 2
    return ordered[index]


def critical_count(store):
    count = 0
    for vuln in open_findings(store):
        if vuln.severity == 4:
            count += 1
    return count


def audit_summary(store):
    rows = score_rows(store)
    total = 0
    for row in rows:
        total += row[1]
    assets = store.asset_count()
    if assets > 0:
        mean = total // assets
    else:
        mean = 0
    scores = []
    for row in rows:
        scores.append(row[1])
    median = lower_median(scores)
    vulns = store.vuln_count()
    opened = len(open_findings(store))
    patched = vulns - opened
    text = "AUDIT assets=%d vulns=%d unpatched=%d patched=%d" % (
        assets,
        vulns,
        opened,
        patched,
    )
    text += " total_risk=%d mean_risk=%d median_risk=%d critical=%d" % (
        total,
        mean,
        median,
        critical_count(store),
    )
    return text
