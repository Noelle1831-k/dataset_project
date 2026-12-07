"""Predicate filtering, multi-key ordering and top-K leaderboards."""


def matches(trip, params):
    """Check optional mode and integer range predicates."""
    if "mode" in params and trip.mode != params["mode"]:
        return False
    if "min_days" in params and trip.days < params["min_days"]:
        return False
    if "max_days" in params and trip.days > params["max_days"]:
        return False
    if "min_score" in params and trip.score < params["min_score"]:
        return False
    return True


def _sort_value(trip, key):
    if key == "days":
        return trip.days
    if key == "budget":
        return trip.budget
    if key == "score":
        return trip.score
    return 0


def select(registry, params, sort_key="id", descending=False, limit=None):
    """Filter, order by primary key with id tie-break, then truncate."""
    rows = [trip for trip in registry.all() if matches(trip, params)]
    rows.sort(key=lambda trip: trip.trip_id)
    if sort_key != "id":
        rows.sort(key=lambda trip: _sort_value(trip, sort_key), reverse=descending)
    elif descending:
        rows.reverse()
    if limit is not None:
        rows = rows[:limit]
    return rows


def leaderboard(registry, top):
    """Rank by score descending, ties by ascending id."""
    rows = registry.all()
    rows.sort(key=lambda trip: trip.trip_id)
    rows.sort(key=lambda trip: trip.score, reverse=True)
    return rows[:top]
