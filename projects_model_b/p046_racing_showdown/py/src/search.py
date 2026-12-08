"""Predicate filtering, range selection and deterministic multi-key ranking."""
SORTS = ("score", "dist", "energy")


def select_cars(state, team=None, min_score=0):
    """Filter registered cars by team membership and inclusive score floor."""
    picked = []
    for car in state.cars:
        if team is not None and car.team != team:
            continue
        if car.score < min_score:
            continue
        picked.append(car)
    return picked


def sort_key(car, mode):
    """Return a total-order key with explicit id tie-breaking."""
    if mode == "dist":
        return (-car.dist, -car.score, car.cid)
    if mode == "energy":
        return (-car.energy, -car.score, car.cid)
    return (-car.score, -car.dist, car.cid)


def rank_cars(state, team=None, min_score=0, sort_mode="score", top=128):
    """Return the top-K racers after filtering and stable canonical sorting."""
    picked = select_cars(state, team, min_score)
    picked.sort(key=lambda car: sort_key(car, sort_mode))
    return picked[:top]


def distance_span(cars):
    """Return the max-min distance range for a selected cohort."""
    if not cars:
        return 0
    low = cars[0].dist
    high = cars[0].dist
    for car in cars:
        if car.dist < low:
            low = car.dist
        if car.dist > high:
            high = car.dist
    return high - low


def status_buckets(cars):
    """Count active and finished racers in a filtered cohort."""
    active = 0
    finished = 0
    for car in cars:
        if car.status == "ACTIVE":
            active += 1
        else:
            finished += 1
    return active, finished
