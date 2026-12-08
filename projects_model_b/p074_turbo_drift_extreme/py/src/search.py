"""Predicate filtering, deterministic ranking and top-K leaderboards."""

from domain import normalize_car
from lexer import LexError, parse_int, require_keys
from metrics import format_item, format_rank


def filter_drivers(drivers, car=None, min_score=None):
    """Apply optional car and best-score predicates to an id-ordered list."""
    selected = []
    for driver in drivers:
        if car is not None and driver.car != car:
            continue
        if min_score is not None and driver.best < min_score:
            continue
        selected.append(driver)
    return selected


def rank_drivers(drivers):
    """Sort by best score descending, then identifier ascending."""
    return sorted(drivers, key=lambda driver: (-driver.best, driver.ident))


def execute_filter(repository, fields):
    """Validate FILTER fields and return canonical response lines."""
    require_keys(fields, (), ("car", "min_score"))
    car = None
    if "car" in fields:
        car = normalize_car(fields["car"])
        if car is None:
            raise LexError("bad car")
    min_score = None
    if "min_score" in fields:
        min_score = parse_int(fields["min_score"], 0, 1000000)
    matches = filter_drivers(repository.all_drivers(), car, min_score)
    lines = ["OK FILTER %d" % len(matches)]
    lines.extend(format_item(driver) for driver in matches)
    return lines, False


def execute_leaderboard(repository, fields):
    """Validate LEADERBOARD and emit only the requested top slice."""
    require_keys(fields, (), ("n",))
    limit = 5 if "n" not in fields else parse_int(fields["n"], 1, 64)
    ranked = rank_drivers(repository.all_drivers())[:limit]
    lines = ["OK LEADERBOARD %d" % len(ranked)]
    for position, driver in enumerate(ranked, 1):
        lines.append(format_rank(position, driver))
    return lines, False
