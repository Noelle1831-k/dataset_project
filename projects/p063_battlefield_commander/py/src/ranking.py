"""Deterministic power ranking with identifier tie-breaking."""

from parser import parse_int, fail
from store import active_units, unit_power


def rank_units(state):
    ranked = []
    for unit in active_units(state):
        ranked.append((unit_power(unit), unit["id"]))
    ranked.sort(key=lambda pair: (-pair[0], pair[1]))
    return ranked


def run_top(state, args):
    if not state["initialized"]:
        return fail("E_STATE")
    if len(args) != 1:
        return fail("E_ARGS")
    limit = parse_int(args[0], 0, 100)
    if limit is None:
        return fail("E_ARGS")
    ranked = rank_units(state)
    count = len(ranked)
    if limit < count:
        count = limit
    lines = ["TOP " + str(limit) + " " + str(count)]
    for index in range(count):
        power, unit_id = ranked[index]
        lines.append("RANK " + str(index + 1) + " " + unit_id + " " + str(power))
    return "\n".join(lines)
