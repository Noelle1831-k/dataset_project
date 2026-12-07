"""Predicate parsing, range selection and deterministic ordering."""

from lexer import parse_uint, parse_enum, normalize_region, valid_ident
from domain import territory_score
from lexer import STATUS_VALUES, SORT_VALUES, ORDER_VALUES

FILTER_KEYS = {
    "region", "rep", "status", "min_potential", "max_potential",
    "min_score", "max_score", "sort", "order", "limit",
}


def parse_filter(args):
    """Parse key=value filter arguments into a normalized specification."""
    spec = {
        "region": None, "rep": None, "status": "active",
        "min_potential": None, "max_potential": None,
        "min_score": None, "max_score": None,
        "sort": "id", "order": "asc", "limit": 0,
    }
    seen = set()
    for token in args:
        if token.count("=") != 1:
            raise ValueError("malformed filter")
        key, value = token.split("=", 1)
        key = key.lower()
        if key not in FILTER_KEYS or key in seen:
            raise ValueError("duplicate or unknown filter key")
        seen.add(key)
        if key == "region":
            spec[key] = normalize_region(value)
            if spec[key] is None:
                raise ValueError("bad region")
        elif key == "rep":
            if not valid_ident(value):
                raise ValueError("bad representative")
            spec[key] = value
        elif key == "status":
            spec[key] = parse_enum(value, STATUS_VALUES + ("all",))
            if spec[key] is None:
                raise ValueError("bad status")
        elif key in ("sort", "order"):
            allowed = SORT_VALUES if key == "sort" else ORDER_VALUES
            spec[key] = parse_enum(value, allowed)
            if spec[key] is None:
                raise ValueError("bad ordering")
        else:
            number = parse_uint(value)
            if number is None or (key == "limit" and number > 200):
                raise ValueError("bad numeric filter")
            spec[key] = number
    if spec["min_potential"] is not None and spec["max_potential"] is not None:
        if spec["min_potential"] > spec["max_potential"]:
            raise ValueError("inverted potential range")
    if spec["min_score"] is not None and spec["max_score"] is not None:
        if spec["min_score"] > spec["max_score"]:
            raise ValueError("inverted score range")
    return spec


def matches(territory, spec):
    """Apply a conjunction of predicates to one territory."""
    if spec["region"] is not None and territory.region != spec["region"]:
        return False
    if spec["rep"] is not None and territory.rep_id != spec["rep"]:
        return False
    if spec["status"] != "all" and territory.status != spec["status"]:
        return False
    score = territory_score(territory)
    if spec["min_potential"] is not None and territory.potential < spec["min_potential"]:
        return False
    if spec["max_potential"] is not None and territory.potential > spec["max_potential"]:
        return False
    if spec["min_score"] is not None and score < spec["min_score"]:
        return False
    if spec["max_score"] is not None and score > spec["max_score"]:
        return False
    return True


def select(territories, spec):
    """Filter, order and top-limit a territory sequence."""
    chosen = [territory for territory in territories if matches(territory, spec)]
    if spec["sort"] == "id":
        chosen.sort(key=lambda item: item.territory_id, reverse=spec["order"] == "desc")
    else:
        chosen.sort(key=lambda item: item.territory_id)
        key = (lambda item: item.potential) if spec["sort"] == "potential" else None
        if spec["sort"] == "target":
            key = lambda item: item.target
        elif spec["sort"] == "actual":
            key = lambda item: item.actual
        elif spec["sort"] == "score":
            key = territory_score
        chosen.sort(key=key, reverse=spec["order"] == "desc")
    if spec["limit"] > 0:
        chosen = chosen[:spec["limit"]]
    return chosen
