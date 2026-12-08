"""Predicate filtering, multi-key ordering and top-K selection."""


def matches(unit, side=None, zone=None, uid=None):
    """Conjunction of the optional report predicates."""
    if not unit.active:
        return False
    if side is not None and unit.side != side:
        return False
    if zone is not None and unit.zone != zone:
        return False
    if uid is not None and unit.uid != uid:
        return False
    return True


def filter_units(units, side=None, zone=None, uid=None):
    """Collect the active formations satisfying every supplied predicate."""
    kept = []
    for unit in units:
        if matches(unit, side, zone, uid):
            kept.append(unit)
    return kept


def order_key(unit):
    """Strength first, morale next, deployment sequence last."""
    return (-unit.str, -unit.morale, unit.seq)


def sort_units(units):
    """Stable multi-key descending ordering with an ascending id tie-break."""
    ordered = list(units)
    ordered.sort(key=order_key)
    return ordered


def top_k(units, limit):
    """First K rows of the canonical ordering."""
    if limit is None:
        return list(units)
    if limit <= 0:
        return []
    return list(units)[:limit]


def strongest(units):
    """Highest-strength formation, sequence order winning full ties."""
    best = None
    for unit in units:
        if not unit.active:
            continue
        if best is None or order_key(unit) < order_key(best):
            best = unit
    return best


def zone_scan(units, zones):
    """Occupancy map for every declared zone, empty zones included."""
    buckets = {}
    for zone in range(1, zones + 1):
        buckets[zone] = []
    for unit in units:
        if unit.active and unit.zone in buckets:
            buckets[unit.zone].append(unit)
    return buckets
