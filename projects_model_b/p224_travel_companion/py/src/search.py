"""Predicate filtering, range scans and top-K ranking."""

DEFAULT_K = 5


def matches(trip, route, lo, hi, status):
    """Conjunction of optional predicate filters."""
    if route is not None and trip.route != route:
        return False
    if status is not None and trip.status != status:
        return False
    if lo is not None and trip.score < lo:
        return False
    if hi is not None and trip.score > hi:
        return False
    return True


def filter_trips(registry, route=None, lo=None, hi=None, status=None, descending=False):
    """Collect matches in canonical primary-key order."""
    found = []
    for trip in registry.ordered(descending):
        if matches(trip, route, lo, hi, status):
            found.append(trip)
    return found


def rank_key(trip):
    """Multi-key ordering key: score desc, distance desc, id asc."""
    return (-trip.score, -trip.dist, trip.trip_id)


def leaderboard(registry, k, route=None, status=None):
    """Top-K trips by descending score under deterministic tie-breaks."""
    if k <= 0:
        return []
    pool = filter_trips(registry, route=route, status=status)
    pool.sort(key=rank_key)
    return pool[:k]


def scan_range(registry, lo, hi):
    """Inclusive score-range scan in ascending id order."""
    return filter_trips(registry, lo=lo, hi=hi)


def best_by_route(registry):
    """Highest scoring trip id per route code."""
    winners = {}
    for trip in registry.items.values():
        held = winners.get(trip.route)
        if held is None or rank_key(trip) < rank_key(held):
            winners[trip.route] = trip
    ordered = {}
    for route in sorted(winners.keys()):
        ordered[route] = winners[route].trip_id
    return ordered


def count_matches(registry, status):
    """Count trips sitting in one status bucket."""
    total = 0
    for trip in registry.items.values():
        if trip.status == status:
            total += 1
    return total
