"""Predicate filtering, deterministic sorting and top-K selection."""
import domain


def matches(trip, mode, status, low, high):
    """Evaluate the range and enum predicates for one trip."""
    if mode is not None and trip.mode != mode:
        return False
    if status is not None and domain.status_name(trip.status) != status:
        return False
    if trip.distance_m < low or trip.distance_m > high:
        return False
    return True


def sort_value(trip, sort_key):
    """Map the requested presentation key to a comparable integer/text."""
    if sort_key == "distance":
        return trip.distance_m
    if sort_key == "estimate":
        return trip.estimate_min
    if sort_key == "actual":
        return trip.actual_min
    return trip.tid


def select_trips(trips, mode, status, low, high, sort_key, order, limit):
    """Filter, stable multi-key sort and optionally take the first K rows."""
    selected = []
    for trip in trips:
        if matches(trip, mode, status, low, high):
            selected.append(trip)
    selected.sort(key=lambda trip: trip.tid)
    selected.sort(key=lambda trip: sort_value(trip, sort_key),
                  reverse=(order == "desc"))
    if limit > 0 and len(selected) > limit:
        return selected[:limit]
    return selected


def best_by_estimate(trips, limit):
    """Small top-K helper for estimate-oriented leaderboard views."""
    ranked = sorted(trips, key=lambda trip: (-trip.estimate_min, trip.tid))
    return ranked[:limit]
