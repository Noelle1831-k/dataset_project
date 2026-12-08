"""Predicate scans, deterministic ordering, and top-K risk ranking."""


def in_range(record, minimum, maximum):
    """Inclusive basis-point range predicate."""
    return minimum <= record.bps <= maximum


def filter_records(records, minimum, maximum):
    """Select records in a coverage band and order them for display."""
    selected = [record for record in records if in_range(record, minimum, maximum)]
    selected.sort(key=lambda record: (-record.bps, record.path, record.file_id))
    return selected


def risk_order(records):
    """Order weakest coverage first, breaking ties by path then id."""
    ordered = list(records)
    ordered.sort(key=lambda record: (record.bps, record.path, record.file_id))
    return ordered


def top_k(records, k):
    """Return up to k records from the low-coverage risk ordering."""
    ordered = risk_order(records)
    if k <= 0:
        return []
    return ordered[:k]


def format_filter(records):
    """Render a RESULT header followed by canonical file rows."""
    lines = ["RESULT %d" % len(records)]
    for record in records:
        lines.append("%s %s %d %s" % (record.file_id, record.path, record.bps, record.heat))
    return lines


def format_leaderboard(records):
    """Render ranked rows with one-based positions."""
    lines = ["LEADERBOARD %d" % len(records)]
    for position, record in enumerate(records, start=1):
        lines.append(
            "%d %s %s %d %s"
            % (position, record.file_id, record.path, record.bps, record.heat)
        )
    return lines
