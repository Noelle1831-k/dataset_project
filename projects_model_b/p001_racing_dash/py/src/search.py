"""Predicate filters, stable multi-key sorts, and top-K standings."""

from domain import STATUS_ACTIVE, STATUS_FINISHED, STATUS_RETIRED, TRACK_LEN


def laps_of(car):
    """Return completed laps from absolute distance."""
    return car.dist // TRACK_LEN


def sort_cars(cars, mode):
    """Return a new list sorted by one of four deterministic policies."""
    if mode == "energy":
        key = lambda car: (-car.energy, -car.dist, car.car_id)
    elif mode == "laps":
        key = lambda car: (-laps_of(car), -car.dist, car.car_id)
    elif mode == "name":
        key = lambda car: (car.name, car.car_id)
    else:
        key = lambda car: (
            0 if car.status == STATUS_FINISHED else 1,
            car.finish_tick if car.status == STATUS_FINISHED else 0,
            car.finish_seq if car.status == STATUS_FINISHED else 0,
            -car.dist,
            car.car_id,
        )
    return sorted(cars, key=key)


def filter_cars(cars, status_filter, min_energy):
    """Apply lifecycle and energy predicates before ranking."""
    chosen = []
    for car in cars:
        if status_filter is not None and car.status != status_filter:
            continue
        if car.energy < min_energy:
            continue
        chosen.append(car)
    return chosen


def leaderboard(cars, status_filter, min_energy, sort_mode, top_k):
    """Filter, rank and truncate the requested standings view."""
    ranked = sort_cars(filter_cars(cars, status_filter, min_energy), sort_mode)
    return ranked[:top_k]


def status_choices():
    """Expose the accepted lifecycle filter vocabulary."""
    return {STATUS_ACTIVE, STATUS_FINISHED, STATUS_RETIRED}
