"""Deterministic multi-key ordering and the RANK report."""

from parser import parse_int, parse_count, in_range, STATUS_NAMES
from mutations import READY, RACING, FINISHED, RETIRED, ERR_ARGS, ERR_NUM, ERR_RANGE
from store import CAPACITY


def status_name(vehicle):
    return STATUS_NAMES[vehicle["status"]]


def rank_key(vehicle):
    """Finished first by time, then racing, ready, retired."""
    code = vehicle["status"]
    if code == FINISHED:
        return (0, vehicle["total_ms"], vehicle["vid"])
    if code == RACING:
        return (1, -vehicle["done"], vehicle["total_ms"], vehicle["vid"])
    if code == READY:
        return (2, 0, 0, vehicle["vid"])
    return (3, -vehicle["done"], 0, vehicle["vid"])


def ordered(store):
    """Return the garage sorted by the canonical ranking keys."""
    return sorted(store.vehicles, key=rank_key)


def top(store, limit):
    """First `limit` entries of the canonical order."""
    rows = ordered(store)
    if len(rows) > limit:
        rows = rows[:limit]
    return rows


def format_row(position, vehicle):
    return "%d %s %s %d %d" % (
        position,
        vehicle["vid"],
        status_name(vehicle),
        vehicle["total_ms"],
        vehicle["damage"],
    )


def do_rank(store, tokens):
    if not parse_count(tokens, 1, 2):
        return ([ERR_ARGS], False)
    limit = CAPACITY
    if len(tokens) == 2:
        value, ok = parse_int(tokens[1])
        if not ok:
            return ([ERR_NUM], False)
        if not in_range(value, 1, CAPACITY):
            return ([ERR_RANGE], False)
        limit = value
    rows = top(store, limit)
    lines = ["RANK %d" % len(rows)]
    position = 1
    for vehicle in rows:
        lines.append(format_row(position, vehicle))
        position += 1
    return (lines, False)


def finished_rows(store):
    """Finished vehicles in canonical best-first order."""
    out = []
    for vehicle in ordered(store):
        if vehicle["status"] == FINISHED:
            out.append(vehicle)
    return out
