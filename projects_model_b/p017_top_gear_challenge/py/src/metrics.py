"""Integer score rollups, distribution statistics and output formatters."""

from domain import STATUS_FINISHED


def score_of(car, session):
    """Pure integer points: distance, bonuses, time credit and wear penalty."""
    total = car.dist // 5
    total += car.bonus * 20
    if car.status == STATUS_FINISHED:
        total += (session.limit - car.ticks) * 2
    total -= car.wear * 3
    return total


def median_int(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile_int(values, percent):
    if not values:
        return 0
    ordered = sorted(values)
    if percent <= 0:
        return ordered[0]
    if percent >= 100:
        return ordered[-1]
    return ordered[(len(ordered) - 1) * percent // 100]


def car_line(car):
    return ("CAR id=%s name=%s dist=%d ticks=%d fuel=%d wear=%d bonus=%d "
            "moves=%d status=%s"
            % (car.cid, car.name, car.dist, car.ticks, car.fuel, car.wear,
               car.bonus, car.moves, car.status))


def row_line(position, car, score):
    return ("ROW pos=%d id=%s score=%d dist=%d ticks=%d status=%s"
            % (position, car.cid, score, car.dist, car.ticks, car.status))


def snapshot_lines(registry):
    session = registry.session
    cars = registry.sorted_cars()
    tick_values = []
    for car in cars:
        tick_values.append(car.ticks)
    header = ("STATE track=%s laps=%d limit=%d cars=%d moves=%d undo=%d "
              "finished=%d median_ticks=%d p90_ticks=%d"
              % (session.track, session.laps, session.limit, registry.count(),
                 session.moves, session.undos,
                 registry.count_status(STATUS_FINISHED),
                 median_int(tick_values), percentile_int(tick_values, 90)))
    lines = [header]
    for car in cars:
        lines.append(car_line(car))
    return lines
