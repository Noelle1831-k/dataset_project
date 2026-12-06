"""Predicate filtering and ordered scans over the structure index."""

from parser import parse_int_code, valid_kind
from ranking import score


def select(state, kind, min_income):
    """Return structures matching the kind filter and income floor, id ascending."""
    selected = []
    for sid in state.ordered_ids():
        structure = state.get(sid)
        if kind != "ALL" and structure.kind != kind:
            continue
        if structure.income < min_income:
            continue
        selected.append(structure)
    return selected


def income_total(state, kind):
    """Sum of incomes for one kind, or every kind when kind is ALL."""
    total = 0
    for sid in state.ordered_ids():
        structure = state.get(sid)
        if kind != "ALL" and structure.kind != kind:
            continue
        total += structure.income
    return total


def build_row(structure, turn):
    """Canonical single-line rendering of a scanned structure."""
    return "ROW {} {} {} {}".format(
        structure.sid, structure.kind, structure.income, score(structure, turn))


def parse_filter(args):
    """Validate the (KIND|ALL, min_income) argument pair."""
    if len(args) != 2:
        return "ALL", 0, "ERR ARGS"
    kind = args[0]
    if kind != "ALL" and not valid_kind(kind):
        return "ALL", 0, "ERR RANGE"
    floor, code = parse_int_code(args[1], 0, 1000000)
    if code != "":
        return "ALL", 0, code
    return kind, floor, ""
