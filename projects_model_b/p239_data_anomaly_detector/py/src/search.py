"""Predicate filtering, deterministic multi-key ordering, and leaderboards."""

from functools import cmp_to_key
from lexer import allow_keys, decode_int
import metrics

FILTERS = ("all", "flagged", "clean")
SORTS = ("id", "name", "baseline", "points", "anomalies", "score")
ORDERS = ("asc", "desc")


def parse_query(pairs):
    """Validate LIST options and apply the documented defaults."""
    allow_keys(pairs, (), ("filter", "sort", "order", "limit"))
    mode = pairs.get("filter", "all")
    sort_key = pairs.get("sort", "id")
    order = pairs.get("order", "asc")
    limit = decode_int(pairs["limit"], 1, 100) if "limit" in pairs else 100
    if mode not in FILTERS or sort_key not in SORTS or order not in ORDERS:
        from lexer import LexError
        raise LexError("BAD_ARG")
    return mode, sort_key, order, limit


def _matches(entity, mode):
    flagged = entity.anomaly_count() > 0
    if mode == "flagged":
        return flagged
    if mode == "clean":
        return not flagged
    return True


def _primary(entity, sort_key):
    if sort_key == "id":
        return entity.ident
    if sort_key == "name":
        return entity.name
    if sort_key == "baseline":
        return entity.baseline
    if sort_key == "points":
        return len(entity.points)
    if sort_key == "anomalies":
        return entity.anomaly_count()
    return metrics.entity_score(entity)


def _compare(left, right, sort_key, order):
    lv = _primary(left, sort_key)
    rv = _primary(right, sort_key)
    primary = (lv > rv) - (lv < rv)
    if primary == 0 and sort_key != "id":
        return (left.ident > right.ident) - (left.ident < right.ident)
    if order == "desc":
        primary = -primary
    return primary


def select_entities(registry, mode, sort_key, order, limit):
    """Filter, order, and truncate the live registry."""
    rows = [entity for entity in registry.ordered() if _matches(entity, mode)]
    rows.sort(key=cmp_to_key(lambda a, b: _compare(a, b, sort_key, order)))
    return rows[:limit]


def list_entities(registry, pairs):
    """Render a complete LIST response including the count header."""
    mode, sort_key, order, limit = parse_query(pairs)
    rows = select_entities(registry, mode, sort_key, order, limit)
    lines = ["OK LIST n=%d" % len(rows)]
    lines.extend(metrics.render_item(entity) for entity in rows)
    return lines
