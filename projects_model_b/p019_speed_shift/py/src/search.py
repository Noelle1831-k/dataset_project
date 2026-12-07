"""Predicate filtering, multi-key ordering and top-K leaderboards."""

from domain import STATUS_ERR


def sort_cars(cars):
    """Order cars by top speed desc, grip desc, identifier asc."""
    return sorted(cars, key=lambda car: (-car["top"], -car["grip"], car["id"]))


def filter_cars(cars, min_top, min_grip):
    """Keep cars meeting both inclusive lower bounds, then order."""
    kept = []
    for car in cars:
        if car["top"] < min_top:
            continue
        if car["grip"] < min_grip:
            continue
        kept.append(car)
    return sort_cars(kept)


def standings(race):
    """Rank entrants by distance desc, speed desc, identifier asc."""
    rows = list(race["entrants"].values())
    return sorted(rows, key=lambda row: (-row["dist"], -row["speed"], row["id"]))


def render_filter(cars, min_top, min_grip):
    """Emit the FILTER reply block."""
    kept = filter_cars(cars, min_top, min_grip)
    lines = ["CARS %d" % len(kept)]
    for car in kept:
        lines.append("CAR %s %d %d %d" % (car["id"], car["top"], car["accel"], car["grip"]))
    return lines


def render_board(race, limit):
    """Emit the LEADERBOARD reply block for at most limit rows."""
    if race is None:
        return [STATUS_ERR["missing"]]
    rows = standings(race)
    if limit is None or limit > len(rows):
        limit = len(rows)
    lines = ["BOARD %s %d" % (race["id"], limit)]
    position = 1
    for row in rows[:limit]:
        flag = "FIN" if row["finished"] else "RUN"
        lines.append(
            "P%d %s %d %d %d %d %s"
            % (position, row["id"], row["dist"], row["speed"], row["gear"], row["laps"], flag)
        )
        position += 1
    return lines
