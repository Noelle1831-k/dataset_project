"""Integer statistical rollups and canonical output formatters."""

from domain import TRACK_LEN
from search import laps_of, sort_cars


def integer_mean(values):
    """Return a floor mean for a non-empty integer list."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def integer_median(values):
    """Return a lower-middle median without floating point."""
    ordered = sorted(values)
    count = len(ordered)
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Return the nearest-rank 90th percentile."""
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[max(0, index)]


def format_state(race, registry, history):
    """Render the race-wide state summary."""
    flag = 1 if race.initialized else 0
    return "OK STATE initialized=%d track=%s laps=%d tick=%d cars=%d gridded=%d history=%d" % (
        flag, race.track, race.laps, race.tick, registry.count(),
        registry.gridded_count(), history)


def format_row(position, car):
    """Render one leaderboard row with absolute and lap-local distance."""
    return "ROW pos=%d car=%s laps=%d progress=%d energy=%d status=%s" % (
        position, car.car_id, laps_of(car), car.dist % TRACK_LEN,
        car.energy, car.status)


def format_standings(cars, top_k):
    """Render already ranked cars as a header and numbered rows."""
    lines = ["OK STANDINGS count=%d" % len(cars[:top_k])]
    for position, car in enumerate(cars[:top_k], start=1):
        lines.append(format_row(position, car))
    return "\n".join(lines)


def format_stats(cars):
    """Compute and render all integer statistics in one pass."""
    distances = [car.dist for car in cars]
    mean = integer_mean(distances)
    median = integer_median(distances)
    low = min(distances)
    high = max(distances)
    p90 = percentile90(distances)
    outliers = sum(1 for value in distances if value < mean // 2)
    leader = sort_cars(cars, "total")[0]
    return ("OK STAT cars=%d active=%d finished=%d retired=%d mean=%d "
            "median=%d min=%d max=%d p90=%d outliers=%d leader=%s") % (
        len(cars), sum(1 for c in cars if c.status == "ACTIVE"),
        sum(1 for c in cars if c.status == "FINISHED"),
        sum(1 for c in cars if c.status == "RETIRED"), mean, median,
        low, high, p90, outliers, leader.car_id)
