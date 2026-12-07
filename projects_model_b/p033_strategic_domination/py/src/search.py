"""Predicate filtering, deterministic sorting, and top-K rankings."""
from domain import TERRAINS, score_of
from lexer import ParseError, decode_int


def _bound(pairs, key, low, high):
    if key not in pairs:
        return None
    value = decode_int(pairs[key])
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def filter_rows(items, pairs):
    """Apply inclusive numeric filters, ascending sort, then a hard limit."""
    allowed = {"faction", "terrain", "min_troops", "max_supply", "min_score",
               "sort", "limit"}
    if set(pairs) - allowed:
        raise ParseError("ARG")
    if "terrain" in pairs and pairs["terrain"] not in TERRAINS:
        raise ParseError("ARG")
    min_troops = _bound(pairs, "min_troops", 0, 9999)
    max_supply = _bound(pairs, "max_supply", 0, 9999)
    min_score = _bound(pairs, "min_score", 0, 100000)
    limit = _bound(pairs, "limit", 1, 64) or 64
    sort = pairs.get("sort", "id")
    if sort not in ("id", "score", "troops"):
        raise ParseError("ARG")
    rows = []
    for item in items:
        if "faction" in pairs and item.faction != pairs["faction"]:
            continue
        if "terrain" in pairs and item.terrain != pairs["terrain"]:
            continue
        if min_troops is not None and item.troops < min_troops:
            continue
        if max_supply is not None and item.supply > max_supply:
            continue
        if min_score is not None and score_of(item) < min_score:
            continue
        rows.append(item)
    if sort == "score":
        rows.sort(key=lambda item: (score_of(item), item.tid))
    elif sort == "troops":
        rows.sort(key=lambda item: (item.troops, item.tid))
    else:
        rows.sort(key=lambda item: item.tid)
    return rows[:limit]


def rank_rows(items, pairs):
    """Rank by score descending, troops descending, and id ascending."""
    if set(pairs) - {"limit"}:
        raise ParseError("ARG")
    limit = _bound(pairs, "limit", 1, 64) or 3
    rows = sorted(items, key=lambda item: (-score_of(item), -item.troops, item.tid))
    return rows[:limit]
