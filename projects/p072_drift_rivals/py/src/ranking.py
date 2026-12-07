"""Deterministic multi-key ranking with explicit tie-breaking."""



def sort_key(car):
    return (-car.best, car.damage, car.cid)


def ranked_cars(world):
    picks = []
    for cid in world.ordered_ids():
        picks.append(world.cars[cid])
    if not picks:
        return []
    picks.sort(key=sort_key)
    return picks


def leader(world):
    picks = ranked_cars(world)
    if not picks:
        return None
    return picks[0]


def top_best(world, limit):
    if limit <= 0:
        return []
    picks = ranked_cars(world)
    if limit > len(picks):
        limit = len(picks)
    trimmed = picks[:limit]
    return trimmed
