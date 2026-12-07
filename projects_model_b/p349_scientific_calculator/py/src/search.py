"""Predicate filtering, stable ordering and top-K ranking."""
from lexer import LexError, parse_int


class SearchError(Exception):
    """Query validation failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_filters(parts):
    """Decode min/max/band key-value filters."""
    criteria = {"min": None, "max": None, "band": None}
    for part in parts:
        if "=" not in part:
            raise SearchError("SYNTAX")
        key, value = part.split("=", 1)
        if key not in criteria or criteria[key] is not None:
            raise SearchError("ARG")
        if key == "band":
            criteria[key] = value
        else:
            try:
                criteria[key] = parse_int(value)
            except LexError:
                raise SearchError("ARG")
    if criteria["min"] is not None and criteria["max"] is not None:
        if criteria["min"] > criteria["max"]:
            raise SearchError("ARG")
    return criteria


def filter_calculations(records, criteria):
    """Apply range/band predicates and sort by value then id."""
    selected = []
    for calc in records:
        if criteria["min"] is not None and calc.value < criteria["min"]:
            continue
        if criteria["max"] is not None and calc.value > criteria["max"]:
            continue
        if criteria["band"] is not None and calc.band != criteria["band"]:
            continue
        selected.append(calc)
    selected.sort(key=lambda calc: (calc.value, calc.calc_id))
    return selected


def leaderboard(records, limit):
    """Highest values first, with ascending id as the tie break."""
    if limit <= 0:
        raise SearchError("RANGE")
    ranked = sorted(records, key=lambda calc: (-calc.value, calc.calc_id))
    return ranked[:limit]


def format_ids(records):
    if not records:
        return "-"
    return ",".join(calc.calc_id for calc in records)


def format_ranked(records):
    if not records:
        return "-"
    return ",".join(f"{calc.calc_id}:{calc.value}" for calc in records)
