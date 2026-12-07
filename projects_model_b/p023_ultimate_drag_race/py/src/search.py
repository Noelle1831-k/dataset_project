"""Predicate filtering, range scanning and multi-key leaderboard ranking."""


def filter_ranked(racers, min_top=None):
    """Keep cars that completed a pass and clear the optional top-speed floor."""
    picked = []
    for racer in racers:
        if racer.best < 0:
            continue
        if min_top is not None and racer.top < min_top:
            continue
        picked.append(racer)
    return picked


def sort_key(racer):
    """Best time ascending, then score descending, then identifier."""
    return (racer.best, -racer.best_score, racer.ident)


def rank(racers, limit, min_top=None):
    """Filter, sort and truncate the field to a top-K ranking."""
    picked = filter_ranked(racers, min_top)
    if limit <= 0:
        return []
    picked.sort(key=sort_key)
    if len(picked) > limit:
        del picked[limit:]
    return picked
