"""Read-only filters and scans over the live unit roster."""

import store


def filter_units(state, terr_name):
    """Every unit stationed in the given territory (all units when None)."""
    result = []
    for unit in state["units"]:
        if terr_name is None or unit["terr"] == terr_name:
            result.append(unit)
    return result


def count_in(state, terr_name):
    """Count units stationed in one territory."""
    total = 0
    for unit in filter_units(state, terr_name):
        total += 1
    return total


def strongest(state, terr_name):
    """Best unit by power, tie-broken by the lexicographically smaller id."""
    best = None
    for unit in filter_units(state, terr_name):
        if best is None:
            best = unit
            continue
        power = unit["count"] * store.UNIT_ATK[unit["type"]]
        best_power = best["count"] * store.UNIT_ATK[best["type"]]
        if power > best_power:
            best = unit
        elif power == best_power and unit["id"] < best["id"]:
            best = unit
    return best
