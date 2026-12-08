"""Predicate filtering, range scans, and deterministic top-K ranking."""

from domain import DomainError, STATUSES, valid_label
from lexer import ParseError, int_field, require_keys
from metrics import format_record, format_rank


def _status_value(tokens):
    """Normalize and validate an optional status predicate."""
    if "status" not in tokens:
        return None
    status = tokens["status"].upper()
    if status not in STATUSES:
        raise ParseError("ARG")
    return status


def _filter_args(tokens):
    """Decode optional FILTER keys into a compact predicate dictionary."""
    require_keys(tokens, (), ("id", "service", "status", "min", "max"))
    ident = tokens.get("id")
    service = tokens.get("service")
    if ident is not None and not valid_label(ident, 32):
        raise ParseError("ARG")
    if service is not None and not valid_label(service, 24):
        raise ParseError("ARG")
    low = int_field(tokens, "min", 0, 10000) if "min" in tokens else 0
    high = int_field(tokens, "max", 0, 10000) if "max" in tokens else 10000
    if low > high:
        raise ParseError("RANGE")
    return ident, service, _status_value(tokens), low, high


def handle_filter(registry, tokens):
    """Render all matches, ordered by primary key."""
    ident, service, status, low, high = _filter_args(tokens)
    matches = []
    for row in registry.active_rows():
        if ident is not None and row.ident != ident:
            continue
        if service is not None and row.service != service:
            continue
        if status is not None and row.status != status:
            continue
        if row.score < low or row.score > high:
            continue
        matches.append(row)
    lines = ["COUNT %d" % len(matches)]
    for row in matches:
        lines.append(format_record(row))
    return lines


def handle_leaderboard(registry, tokens):
    """Select the top K rows using score, age, and ID tie-breaks."""
    require_keys(tokens, (), ("k", "min", "status"))
    k = int_field(tokens, "k", 1, 100) if "k" in tokens else 5
    low = int_field(tokens, "min", 0, 10000) if "min" in tokens else 0
    status = _status_value(tokens)
    rows = []
    for row in registry.active_rows():
        if row.score < low:
            continue
        if status is not None and row.status != status:
            continue
        rows.append(row)
    rows.sort(key=lambda row: (-row.score, row.age, row.ident))
    selected = rows[:k]
    lines = ["TOP %d" % len(selected)]
    for index, row in enumerate(selected, start=1):
        lines.append(format_rank(index, row))
    return lines
