"""Predicate filtering, multi-key ordering and top-K leaderboards."""
from __future__ import annotations

import domain

COMPARATORS = ("EQ", "NE", "LT", "LE", "GT", "GE")
LEADERBOARD_CAP = 20


def compare(op, left, right):
    """Apply one comparison operator to two integers."""
    if op == "EQ":
        return left == right
    if op == "NE":
        return left != right
    if op == "LT":
        return left < right
    if op == "LE":
        return left <= right
    if op == "GT":
        return left > right
    return left >= right


def matches(record, kind, status, op, target):
    """True when a record satisfies the kind/status/operator predicate."""
    if kind != "ALL" and record.kind != kind:
        return False
    if status != "ALL" and record.status != status:
        return False
    return compare(op, record.value, target)


def ranked(records):
    """Sort by descending value, ascending id as the total tie-break."""
    def key(record):
        return (-record.value, record.rid)
    return sorted(records, key=key)


def filter_records(registry, kind, status, op, target):
    """Scan the registry and return ordered predicate matches."""
    picked = [rec for rec in registry.records() if matches(rec, kind, status, op, target)]
    return ranked(picked)


def leaderboard(registry, limit, kind):
    """Return the top-`limit` active records as (rank, record) pairs."""
    cap = limit if limit < LEADERBOARD_CAP else LEADERBOARD_CAP
    pool = [rec for rec in registry.active() if kind == "ALL" or rec.kind == kind]
    ordered = ranked(pool)[:cap]
    return [(index + 1, rec) for index, rec in enumerate(ordered)]


def render_filter(records):
    """Format a FILTER response block."""
    lines = ["FILTER %d" % len(records)]
    for rec in records:
        lines.append("%d %s %s %d %s" % (rec.rid, rec.name, rec.kind, rec.value, rec.status))
    return lines


def render_leaderboard(rows):
    """Format a LEADERBOARD response block with 1-based ranks."""
    lines = ["LEADERBOARD %d" % len(rows)]
    for rank, rec in rows:
        lines.append("%d %d %s %d" % (rank, rec.rid, rec.name, rec.value))
    return lines


def kind_total(registry, kind):
    """Sum of active micro-unit values for one kind (or ALL)."""
    total = 0
    for rec in registry.active():
        if kind == "ALL" or rec.kind == kind:
            total += rec.value
    return total


def scope_label(kind):
    """Normalise a scope token for report headers."""
    return "ALL" if kind == "ALL" else kind


def is_kind_token(token):
    """True when the token is a legal scope selector."""
    return token == "ALL" or token in domain.KINDS
