"""Predicate filtering, multi-key ordering and top-K leaderboard rendering."""

from domain import (COST_MAX, DURATION_MAX, THEMES, parse_choice, parse_range)
from lexer import LexError, field_map

FILTER_SORTS = ("cost", "rating", "duration", "revenue", "id")
ORDERS = ("asc", "desc")
FILTER_FIELDS = ("theme", "min_cost", "max_cost", "min_duration",
                 "max_duration", "sort", "order", "limit")

_PRIMARY = {
    "cost": lambda exp: exp.cost,
    "rating": lambda exp: exp.rating_bp(),
    "duration": lambda exp: exp.duration,
    "revenue": lambda exp: exp.revenue,
    "id": lambda exp: exp.ident,
}


def parse_filter(fields):
    """Decode FILTER options into a normalized predicate descriptor."""
    values = field_map(fields)
    for key in values:
        if key not in FILTER_FIELDS:
            raise LexError("EXTRA_ARG")
    query = {"theme": None, "min_cost": 0, "max_cost": COST_MAX,
             "min_duration": 0, "max_duration": DURATION_MAX,
             "sort": "id", "order": "asc", "limit": 20}
    if "theme" in values:
        query["theme"] = parse_choice(values["theme"], THEMES, "BAD_THEME")
    if "min_cost" in values:
        query["min_cost"] = parse_range(values["min_cost"], 0, COST_MAX)
    if "max_cost" in values:
        query["max_cost"] = parse_range(values["max_cost"], 0, COST_MAX)
    if "min_duration" in values:
        query["min_duration"] = parse_range(values["min_duration"], 0, DURATION_MAX)
    if "max_duration" in values:
        query["max_duration"] = parse_range(values["max_duration"], 0, DURATION_MAX)
    if "sort" in values:
        query["sort"] = parse_choice(values["sort"], FILTER_SORTS, "BAD_FIELD")
    if "order" in values:
        query["order"] = parse_choice(values["order"], ORDERS, "BAD_FIELD")
    if "limit" in values:
        query["limit"] = parse_range(values["limit"], 1, 100)
    if query["min_cost"] > query["max_cost"]:
        raise LexError("RANGE")
    if query["min_duration"] > query["max_duration"]:
        raise LexError("RANGE")
    return query


def matches(exp, query):
    """Evaluate the decoded range and theme predicates against one entity."""
    if query["theme"] is not None and exp.theme != query["theme"]:
        return False
    if exp.cost < query["min_cost"] or exp.cost > query["max_cost"]:
        return False
    if exp.duration < query["min_duration"] or exp.duration > query["max_duration"]:
        return False
    return True


def order_rows(rows, sort_key, order):
    """Sort by the chosen metric, always breaking ties on ascending id."""
    if sort_key == "id":
        return sorted(rows, key=lambda exp: exp.ident, reverse=(order == "desc"))
    direction = -1 if order == "desc" else 1
    primary = _PRIMARY[sort_key]
    return sorted(rows, key=lambda exp: (direction * primary(exp), exp.ident))


def render_filter(entries, fields):
    """Apply the decoded query, truncate to the limit and format ROW lines."""
    query = parse_filter(fields)
    hits = [exp for exp in entries if matches(exp, query)]
    hits = order_rows(hits, query["sort"], query["order"])
    lines = ["RESULT count=%d" % len(hits)]
    for exp in hits[:query["limit"]]:
        lines.append("ROW id=%s theme=%s duration=%d cost=%d rating_bp=%d slots=%d revenue=%d"
                     % (exp.ident, exp.theme, exp.duration, exp.cost,
                        exp.rating_bp(), exp.slots, exp.revenue))
    return lines


def render_leaderboard(entries, fields):
    """Rank candidates by rating, then review volume, then ascending id."""
    values = field_map(fields)
    for key in values:
        if key not in ("k", "theme"):
            raise LexError("EXTRA_ARG")
    if "k" not in values:
        raise LexError("BAD_FIELD")
    top = parse_range(values["k"], 1, 50)
    theme = None
    if "theme" in values:
        theme = parse_choice(values["theme"], THEMES, "BAD_THEME")
    hits = []
    for exp in entries:
        if theme is None or exp.theme == theme:
            hits.append(exp)
    if not hits:
        raise LexError("EMPTY")
    hits.sort(key=lambda exp: (-exp.rating_bp(), -exp.rating_count, exp.ident))
    lines = []
    position = 0
    while position < len(hits) and position < top:
        exp = hits[position]
        lines.append("RANK %d %s rating_bp=%d reviews=%d"
                     % (position + 1, exp.ident, exp.rating_bp(), exp.rating_count))
        position += 1
    return lines
