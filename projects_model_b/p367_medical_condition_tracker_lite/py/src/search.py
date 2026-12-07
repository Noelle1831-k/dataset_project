"""Predicate filtering and multi-key ranked retrieval."""

from domain import band_for


def apply_filter(records, min_severity, min_duration):
    """Select inclusive threshold matches and sort deterministically."""
    matches = [
        record
        for record in records
        if record.severity >= min_severity and record.duration >= min_duration
    ]
    matches.sort(key=lambda record: (-record.severity, -record.duration, record.id))
    return matches


def rank_burden(records, top_k=None):
    """Order by burden, then severity, then id; optionally keep top K."""
    ordered = sorted(
        records,
        key=lambda record: (-record.burden(), -record.severity, record.id),
    )
    if top_k is not None and top_k >= 0:
        return ordered[:top_k]
    return ordered


def render_filter(records, min_severity, min_duration):
    """Format a filter response with one canonical row per match."""
    matches = apply_filter(records, min_severity, min_duration)
    lines = ["OK FILTER count=%d" % len(matches)]
    for record in matches:
        lines.append(
            "ITEM id=%s severity=%d duration=%d burden=%d band=%s"
            % (
                record.id,
                record.severity,
                record.duration,
                record.burden(),
                band_for(record.severity),
            )
        )
    return lines
