"""Predicate filtering, deterministic sorting and top-K selection."""

from domain import strength
from lexer import LexError, parse_color, parse_direction, parse_int, parse_pair


FILTER_KEYS = ("minopacity", "maxopacity", "minposition",
               "maxposition", "direction", "color")


def parse_filters(tokens):
    """Decode FILTER predicates and reject contradictory bounds."""
    query = {}
    for token in tokens:
        key, value = parse_pair(token)
        if key not in FILTER_KEYS:
            raise LexError("BAD_KEY")
        if key in query:
            raise LexError("DUP_KEY")
        if key == "direction":
            query[key] = parse_direction(value)
        elif key == "color":
            query[key] = parse_color(value)
        else:
            query[key] = parse_int(value, 0, 10000)
    if ("minopacity" in query and "maxopacity" in query
            and query["minopacity"] > query["maxopacity"]):
        raise LexError("RANGE")
    if ("minposition" in query and "maxposition" in query
            and query["minposition"] > query["maxposition"]):
        raise LexError("RANGE")
    return query


def matches(entity, query):
    """Evaluate every supplied predicate with inclusive numeric bounds."""
    low_opacity = query.get("minopacity", 0)
    high_opacity = query.get("maxopacity", 10000)
    low_position = query.get("minposition", 0)
    high_position = query.get("maxposition", 10000)
    if entity.opacity < low_opacity or entity.opacity > high_opacity:
        return False
    if entity.position < low_position or entity.position > high_position:
        return False
    if "direction" in query and entity.direction != query["direction"]:
        return False
    if "color" in query and entity.color != query["color"]:
        return False
    return True


def filter_stops(entities, tokens):
    """Return matching stops ordered by position, opacity and id."""
    query = parse_filters(tokens)
    chosen = [entity for entity in entities if matches(entity, query)]
    chosen.sort(key=lambda entity: (entity.position, -entity.opacity, entity.ident))
    return chosen


def leaderboard(entities, amount):
    """Select the strongest stops with stable multi-key tie-breaking."""
    ranked = sorted(entities,
                    key=lambda entity: (-strength(entity), -entity.opacity,
                                        entity.ident))
    return ranked[:amount]


def render_ids(entities):
    """Render a canonical comma-separated identifier list, or dash."""
    if not entities:
        return "-"
    return ",".join(entity.ident for entity in entities)
