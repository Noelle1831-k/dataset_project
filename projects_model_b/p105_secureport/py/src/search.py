"""Predicate filtering and deterministic ranking."""
from lexer import normalize, parse_int

OPERATORS = ("=", ">=", "<=", ">", "<")


def _field_value(entry, field):
    """Read a normalized comparison value from one record."""
    if field == "PORT":
        return entry.port
    if field == "PROTO":
        return entry.proto.lower()
    if field == "PEER":
        return entry.peer
    if field == "TIER":
        return entry.tier.lower()
    if field == "RISK":
        return entry.risk
    if field == "STATUS":
        return "active" if entry.active else "removed"
    return None


def _decode_target(field, raw):
    """Decode a filter operand using the field's scalar type."""
    if field in ("PORT", "RISK"):
        return parse_int(raw, -1000000, 1000000)
    if field in ("PROTO", "TIER", "STATUS"):
        return normalize(raw).lower()
    return raw


def _matches(actual, operator, target):
    """Apply one inclusive/exclusive comparison operator."""
    if operator == "=":
        return actual == target
    if operator == ">=":
        return actual >= target
    if operator == "<=":
        return actual <= target
    if operator == ">":
        return actual > target
    return actual < target


def filter_entries(entries, raw_field, operator, raw_value):
    """Return matching records in identifier order, or None on bad syntax."""
    field = normalize(raw_field)
    if field not in ("PORT", "PROTO", "PEER", "TIER", "RISK", "STATUS"):
        return None
    if operator not in OPERATORS:
        return None
    target = _decode_target(field, raw_value)
    if target is None:
        return None
    rows = [entry for entry in entries if _matches(_field_value(entry, field), operator, target)]
    return sorted(rows, key=lambda entry: entry.ident)


def leaderboard(entries, limit):
    """Rank active entries by risk, port and identifier and cut to top K."""
    ordered = sorted(entries, key=lambda entry: (-entry.risk, entry.port, entry.ident))
    if limit < 0:
        return []
    return ordered[:limit]
