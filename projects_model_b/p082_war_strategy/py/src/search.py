"""Predicate filtering, stable multi-key sorting, and owner leaderboards."""

from lexer import (ProtocolError, BAD_ARG, optional_int, text_arg)
from domain import TERRAINS

FILTER_KEYS = {
    "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
    "max_troops", "sort", "dir", "limit",
}
SORT_FIELDS = {
    "id", "owner", "terrain", "income", "troops", "defense", "fort",
    "develop", "gold",
}


def _predicate(territory, filters):
    """Evaluate the conjunction of all supplied range and exact filters."""
    if filters.get("owner") is not None and territory.owner != filters["owner"]:
        return False
    if (filters.get("terrain") is not None
            and territory.terrain != filters["terrain"]):
        return False
    for field in ("income", "troops"):
        lower = filters.get("min_" + field)
        upper = filters.get("max_" + field)
        value = getattr(territory, field)
        if lower is not None and value < lower:
            return False
        if upper is not None and value > upper:
            return False
    return True


def filter_territories(items, args):
    """Apply validated filters, stable multi-key ordering, and a row cap."""
    for key in args:
        if key not in FILTER_KEYS:
            raise ProtocolError(BAD_ARG, "unknown " + key)
    filters = {}
    if "owner" in args:
        filters["owner"] = text_arg(args, "owner")
    if "terrain" in args:
        if args["terrain"] not in TERRAINS:
            raise ProtocolError(BAD_ARG, "terrain")
        filters["terrain"] = args["terrain"]
    filters["min_income"] = optional_int(args, "min_income", None, 0, 10000)
    filters["max_income"] = optional_int(args, "max_income", None, 0, 10000)
    filters["min_troops"] = optional_int(args, "min_troops", None, 0, 1000000)
    filters["max_troops"] = optional_int(args, "max_troops", None, 0, 1000000)
    sort_field = args.get("sort", "id")
    if sort_field not in SORT_FIELDS:
        raise ProtocolError(BAD_ARG, "sort")
    direction = args.get("dir", "asc")
    if direction not in ("asc", "desc"):
        raise ProtocolError(BAD_ARG, "dir")
    limit = optional_int(args, "limit", 1000, 0, 1000)
    rows = [item for item in items if _predicate(item, filters)]
    attr = "tid" if sort_field == "id" else sort_field
    rows.sort(key=lambda item: item.tid)
    rows.sort(key=lambda item: getattr(item, attr),
              reverse=direction == "desc")
    return rows[:limit]


def leaderboard(totals, args):
    """Aggregate deterministic owner scores and return the requested top K."""
    k = optional_int(args, "k", 1000, 1, 1000)
    rows = []
    for owner in totals.values():
        score = (owner["income"] * 10 + owner["troops"] * 3
                 + owner["defense"] * 2 + owner["fort"] * 100
                 + owner["develop"] * 150)
        row = dict(owner)
        row["score"] = score
        rows.append(row)
    rows.sort(key=lambda row: row["owner"])
    rows.sort(key=lambda row: row["troops"], reverse=True)
    rows.sort(key=lambda row: row["score"], reverse=True)
    return rows[:k]
