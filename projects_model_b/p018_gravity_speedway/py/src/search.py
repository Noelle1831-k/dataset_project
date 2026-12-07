"""Predicate filtering, canonical records, and deterministic ranking."""


def filter_racers(racers, craft=None, status=None):
    """Return racers satisfying optional craft and status predicates."""
    selected = []
    for racer in racers:
        if craft is not None and racer.craft != craft:
            continue
        if status is not None and racer.status != status:
            continue
        selected.append(racer)
    return selected


def rank_racers(racers, limit):
    """Sort by distance, best gain, fewer runs, then id; return top K."""
    ordered = sorted(
        racers,
        key=lambda racer: (-racer.distance, -racer.best_gain, racer.runs, racer.racer_id),
    )
    return ordered[:limit]


def render_racer(racer):
    """Format one racer as a canonical FILTER record."""
    return (
        f"RACER id={racer.racer_id} craft={racer.craft} status={racer.status} "
        f"distance={racer.distance} energy={racer.energy} "
        f"accel={racer.accel} handling={racer.handling}"
    )
