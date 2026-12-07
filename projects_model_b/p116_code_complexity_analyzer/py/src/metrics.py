"""Statistical rollups and canonical response formatters."""

RISK_KEYS = ("LOW", "MEDIUM", "HIGH", "CRITICAL")


def mean_value(values):
    return sum(values) // len(values)


def median_value(values):
    """Use the lower-middle value for even samples."""
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile90(values):
    """Nearest-rank p90 using integer rank arithmetic."""
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def risk_counts(records):
    counts = {name: 0 for name in RISK_KEYS}
    for record in records:
        counts[record.risk()] += 1
    return counts


def format_rank(position, record):
    return "OK RANK rank=%d id=%s score=%d risk=%s" % (
        position, record.ident, record.score(), record.risk())


def format_inspection(record):
    return ("OK INSPECT id=%s score=%d risk=%s cyclomatic=%d nesting=%d "
            "duplication=%d loc=%d revisions=%d suggestions=%s") % (
        record.ident, record.score(), record.risk(), record.cyclomatic,
        record.nesting, record.duplication, record.loc, record.revisions,
        "|".join(record.suggestions()))


def format_report(records):
    scores = [item.score() for item in records]
    counts = risk_counts(records)
    return ("OK REPORT count=%d mean=%d median=%d p90=%d min=%d max=%d "
            "low=%d medium=%d high=%d critical=%d") % (
        len(records), mean_value(scores), median_value(scores),
        percentile90(scores), min(scores), max(scores), counts["LOW"],
        counts["MEDIUM"], counts["HIGH"], counts["CRITICAL"])
