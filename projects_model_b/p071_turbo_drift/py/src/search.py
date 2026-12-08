"""Predicate filtering and deterministic top-K leaderboard selection."""

def rank_key(car):
    """Order by best score, then total points, then stable car id."""
    return (-car.best, -car.total, car.car_id)

def filter_cars(cars, min_score=0, car_id=None):
    """Apply optional identity and minimum-best predicates."""
    result = []
    for car in cars:
        if car_id is not None and car.car_id != car_id:
            continue
        if car.best < min_score:
            continue
        result.append(car)
    return result

def leaderboard(cars, limit, min_score=0, car_id=None):
    """Return ranked car rows after filtering and multi-key sorting."""
    selected = filter_cars(cars, min_score, car_id)
    selected.sort(key=rank_key)
    rows = []
    rank = 1
    for car in selected:
        if rank > limit:
            break
        rows.append({"rank": rank, "car": car.car_id, "best": car.best,
                     "total": car.total, "runs": car.runs})
        rank += 1
    return rows

def score_span(cars):
    """Return the best and worst best-score pair for diagnostics."""
    if not cars:
        return (0, 0)
    values = [car.best for car in cars]
    return (max(values), min(values))
