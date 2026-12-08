"""Predicate filtering, multi-key ordering and top-K leaderboards."""


def filter_athletes(athletes, sport=None):
    """Apply the optional sport predicate."""
    if sport is None:
        return list(athletes)
    return [athlete for athlete in athletes if athlete.sport == sport]


def rank_key(athlete):
    """Total descending, sessions descending, then ASCII id ascending."""
    return (-athlete.total, -athlete.completed, athlete.athlete_id)


def rank_athletes(athletes):
    """Return a stable sorted copy using the domain ranking key."""
    return sorted(athletes, key=rank_key)


def top_k(athletes, limit, sport=None):
    """Filter, rank and truncate a candidate collection."""
    candidates = filter_athletes(athletes, sport)
    ranked = rank_athletes(candidates)
    return ranked[:limit]


def leaderboard(repository, limit, sport=None):
    """Build a top-K projection from repository-owned athletes."""
    return top_k(repository.all_athletes(), limit, sport)


def range_scan(athletes, low_total, high_total):
    """Inclusive aggregate range helper used by strategy diagnostics."""
    return [
        athlete for athlete in athletes
        if low_total <= athlete.total <= high_total
    ]
