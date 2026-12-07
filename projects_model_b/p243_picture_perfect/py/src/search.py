"""Predicate filtering, range scan, multi-key sorting and top-K selection."""
from functools import cmp_to_key

from domain import PLACED, IDLE
from lexer import read_choice, read_int, stray_key

FILTER_KEYS = frozenset(("row", "col", "state", "minfit", "sort", "order", "limit"))
STATES = ("placed", "idle", "any")
SORT_FIELDS = ("fit", "id", "slot", "rot")
ORDERS = ("asc", "desc")
DESCENDING_DEFAULT = ("fit", "rot")


def parse_spec(cmd):
    """Decode FILTER arguments into a predicate/sort specification."""
    if stray_key(cmd, FILTER_KEYS):
        return None, "BAD_ARG"
    spec = {"row": None, "col": None, "state": "any", "minfit": None,
            "sort": "fit", "order": None, "limit": 0}
    for key in ("row", "col"):
        value, err = read_int(cmd, key, 0, 49, default=None)
        if err is not None:
            return None, err
        spec[key] = value
    state, err = read_choice(cmd, "state", STATES, default="any")
    if err is not None:
        return None, err
    spec["state"] = state
    minfit, err = read_int(cmd, "minfit", 0, 100, default=None)
    if err is not None:
        return None, err
    spec["minfit"] = minfit
    sort, err = read_choice(cmd, "sort", SORT_FIELDS, default="fit")
    if err is not None:
        return None, err
    spec["sort"] = sort
    order, err = read_choice(cmd, "order", ORDERS, default=None)
    if err is not None:
        return None, err
    spec["order"] = order if order is not None else ("desc" if sort in DESCENDING_DEFAULT else "asc")
    limit, err = read_int(cmd, "limit", 0, 9999, default=0)
    if err is not None:
        return None, err
    spec["limit"] = limit
    return spec, None


def matches(piece, spec):
    """Conjunctive predicate: slot window, state band and minimum fit."""
    if spec["row"] is not None and piece.row != spec["row"]:
        return False
    if spec["col"] is not None and piece.col != spec["col"]:
        return False
    if spec["state"] != "any" and piece.state() != spec["state"]:
        return False
    if spec["minfit"] is not None and piece.fit < spec["minfit"]:
        return False
    return True


def primary_key(piece, field):
    """Sort key for the requested field."""
    if field == "fit":
        return piece.fit
    if field == "rot":
        return piece.rot
    if field == "slot":
        return (piece.row, piece.col)
    return piece.pid


def compare(left, right, field, descending):
    """Total order: requested key, then piece id ascending."""
    a = primary_key(left, field)
    b = primary_key(right, field)
    if a != b:
        if descending:
            return -1 if a > b else 1
        return -1 if a < b else 1
    if left.pid == right.pid:
        return 0
    return -1 if left.pid < right.pid else 1


def filter_pieces(repo, spec):
    """Scan the repository, sort deterministically and apply top-K."""
    results = [p for p in repo.pieces() if matches(p, spec)]
    results.sort(key=cmp_to_key(lambda a, b: compare(a, b, spec["sort"], spec["order"] == "desc")))
    if spec["limit"] > 0:
        results = results[:spec["limit"]]
    return results
