"""Statistical rollups and canonical report rendering."""

from domain import band_for
from search import rank_burden

SYMPTOM_TOP = 3


def symptom_rollup(record):
    """Aggregate observations by symptom name, ranked by frequency."""
    groups = {}
    for item in record.symptoms:
        key = item.name
        if key not in groups:
            groups[key] = {"count": 0, "severity": 0, "minutes": 0}
        groups[key]["count"] += 1
        groups[key]["severity"] += item.severity
        groups[key]["minutes"] += item.minutes
    rows = [
        (name, data["count"], data["severity"], data["minutes"])
        for name, data in groups.items()
    ]
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return rows[:SYMPTOM_TOP]


def report_all(registry):
    """Render registry-level totals plus the top three burden records."""
    totals = registry.totals()
    count = totals["count"]
    avg = 0 if count == 0 else totals["severity_sum"] * 100 // count
    lines = [
        "OK REPORT scope=ALL count=%d logs=%d minutes=%d avg_severity_x100=%d "
        "high=%d moderate=%d low=%d"
        % (
            count,
            totals["logs"],
            totals["minutes"],
            avg,
            totals["high"],
            totals["moderate"],
            totals["low"],
        )
    ]
    for index, record in enumerate(rank_burden(registry.all_records(), 3), start=1):
        lines.append(
            "TOP rank=%d id=%s burden=%d severity=%d"
            % (index, record.id, record.burden(), record.severity)
        )
    return lines


def report_condition(record):
    """Render a single record with scalar rollups and symptom leaders."""
    lines = [
        "OK REPORT id=%s condition=%s severity=%d duration=%d updates=%d logs=%d "
        "avg_symptom_x100=%d minutes=%d burden=%d band=%s"
        % (
            record.id,
            record.name,
            record.severity,
            record.duration,
            record.updates,
            record.symptom_count(),
            record.avg_symptom_x100(),
            record.symptom_minutes_sum(),
            record.burden(),
            band_for(record.severity),
        )
    ]
    for index, (name, count, severity_sum, minutes) in enumerate(
        symptom_rollup(record), start=1
    ):
        lines.append(
            "SYMPTOM rank=%d name=%s count=%d severity_sum=%d minutes=%d"
            % (index, name, count, severity_sum, minutes)
        )
    return lines
