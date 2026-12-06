"""Filtering, range predicates and canonical listing output."""

import parser
from parser import parse_int, in_bounds


def format_trip(trip):
    return "TRIP {0} {1} {2} {3} {4} {5}".format(
        trip["id"], trip["dest"], trip["year"], trip["days"],
        trip["rating"], trip["cost"])


def parse_filter(argv):
    """Return (mode, value, error) for the optional LIST predicate."""
    if len(argv) == 0:
        return "ALL", None, None
    if len(argv) != 2:
        return None, None, "ERR SYNTAX"
    key, token = argv[0], argv[1]
    if key == "YEAR":
        value = parse_int(token)
        if value is None:
            return None, None, "ERR SYNTAX"
        if not in_bounds("year", value):
            return None, None, "ERR DOMAIN"
        return "YEAR", value, None
    if key == "RATING":
        value = parse_int(token)
        if value is None:
            return None, None, "ERR SYNTAX"
        if not in_bounds("rating", value):
            return None, None, "ERR DOMAIN"
        return "RATING", value, None
    return None, None, "ERR ARG"


def matches(trip, mode, value):
    if mode == "YEAR":
        return trip["year"] == value
    if mode == "RATING":
        return trip["rating"] >= value
    return True


def select(store, mode, value):
    """Year/rating predicate applied over the canonical ordering."""
    chosen = []
    for trip in store.ordered():
        if matches(trip, mode, value):
            chosen.append(trip)
    return chosen


def render_list(store, mode, value):
    chosen = select(store, mode, value)
    lines = ["LIST {0}".format(len(chosen))]
    for trip in chosen:
        lines.append(format_trip(trip))
    return lines


def lookup(store, token):
    """Exact identifier lookup with structural validation."""
    if not parser.valid_name(token, 16):
        return None
    return store.get(token)
