"""Aggregate empire statistics and integer median computation."""

import parser
import query
import store


def power_sum(state):
    """Total combat power across every live unit."""
    total = 0
    for unit in state["units"]:
        total += unit["count"] * store.UNIT_ATK[unit["type"]]
    return total


def median_power(state):
    """Lower integer median of the power distribution, zero when empty."""
    powers = []
    for unit in state["units"]:
        powers.append(unit["count"] * store.UNIT_ATK[unit["type"]])
    powers.sort()
    size = len(powers)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return powers[middle]
    return (powers[middle - 1] + powers[middle]) // 2


def stats(state):
    """Build the multi-line STATS report."""
    if not state["inited"]:
        return [parser.error("NOT_INIT")]
    best = query.strongest(state, None)
    top_id = "-" if best is None else best["id"]
    lines = [
        "UNITS %d" % len(state["units"]),
        "GOLD %d" % state["gold"],
        "SUPPLY %d %d" % (store.supply_used(state), state["cap"]),
        "TERR %d %d" % (store.owned_count(state), len(state["terrs"])),
        "POWER %d" % power_sum(state),
        "TOP %s" % top_id,
        "MEDIAN %d" % median_power(state),
    ]
    return lines
