"""Predicate scans and deterministic ranked selections."""


def filter_units(units, low, high, wanted_status):
    """Return all units within the inclusive basis-point band."""
    result = []
    for unit in units:
        if unit.bps < low or unit.bps > high:
            continue
        if wanted_status is not None and unit.status != wanted_status:
            continue
        result.append(unit)
    result.sort(key=lambda unit: unit.uid)
    return result


def top_k(units, count):
    """Select at most count leaders, ordered by bps desc then id asc."""
    ordered = sorted(units, key=lambda unit: (-unit.bps, unit.uid))
    return ordered[:count]


def rank_key(unit):
    """Expose the canonical tie-break tuple for callers and tests."""
    return (-unit.bps, unit.uid)


def find_by_path(units, path):
    """Find the lexicographically first unit with an exact path match."""
    matches = [unit for unit in units if unit.path == path]
    return min(matches, key=lambda unit: unit.uid) if matches else None
