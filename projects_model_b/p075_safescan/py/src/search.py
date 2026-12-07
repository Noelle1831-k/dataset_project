"""Predicate filtering, ranked ordering and top-K leaderboards."""

from domain import (
    MAX_RISK,
    MAX_SIZE,
    STATUS_CLEAN,
    STATUS_INFECTED,
    STATUS_QUARANTINED,
    STATUS_SUSPECT,
)
from lexer import parse_uint

STATUSES = (STATUS_CLEAN, STATUS_SUSPECT, STATUS_INFECTED, STATUS_QUARANTINED)
FILTER_MODES = ("status", "minrisk", "maxrisk", "minsize", "path")


def rank_key(record):
    """Ordering: risk desc, size desc, id asc."""
    return (-record.risk, -record.size_kb, record.rid)


def order_records(records):
    return sorted(records, key=rank_key)


def matches(record, mode, needle):
    """Evaluate one filter predicate against a record."""
    status = record.status()
    if mode == "status":
        return status == needle
    if mode == "minrisk":
        return record.risk >= needle
    if mode == "maxrisk":
        return record.risk <= needle
    if mode == "minsize":
        return record.size_kb >= needle
    return needle in record.path


def decode_filter(mode, token):
    """Decode the filter operand for the selected mode."""
    if mode == "status":
        return token if token in STATUSES else None
    if mode == "minrisk" or mode == "maxrisk":
        return parse_uint(token, 0, MAX_RISK)
    if mode == "minsize":
        return parse_uint(token, 1, MAX_SIZE)
    if token is None or token == "" or len(token) > 48:
        return None
    return token


def filter_records(records, mode, needle):
    """Rows ordered by rank; empty list when nothing matches."""
    hits = [rec for rec in order_records(records) if matches(rec, mode, needle)]
    return ["%s %s %d %d %s" % (
        rec.rid, rec.status(), rec.risk, rec.size_kb, rec.path) for rec in hits]


def leaderboard(records, k):
    """Top-K rows as (rank, id, risk, status) tuples."""
    ordered = order_records(records)[:k]
    return [(index + 1, rec.rid, rec.risk, rec.status())
            for index, rec in enumerate(ordered)]


def leaderboard_lines(records, k):
    rows = leaderboard(records, k)
    return ["%d %s %d %s" % row for row in rows]
