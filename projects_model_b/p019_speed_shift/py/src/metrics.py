"""Statistical rollups and canonical output formatting."""

from domain import STATUS_ERR


def numeric_values(race):
    """Speeds of every entrant, in identifier order for stability."""
    values = []
    for car_id in sorted(race["entrants"].keys()):
        values.append(race["entrants"][car_id]["speed"])
    return values


def mean_of(values):
    """Floor integer mean; zero for an empty sample."""
    total = 0
    for value in values:
        total += value
    if len(values) == 0:
        return 0
    return total // len(values)


def upper_median(values):
    """Upper median (index n//2 of the ascending list), always integer."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[len(ordered) // 2]


def spread(values):
    """(min, max) pair, or (0, 0) for an empty sample."""
    if len(values) == 0:
        return 0, 0
    low = values[0]
    high = values[0]
    for value in values:
        if value < low:
            low = value
        elif value > high:
            high = value
    return low, high


def total_distance(race):
    """Sum of every entrant's covered metres."""
    total = 0
    for row in race["entrants"].values():
        total += row["dist"]
    return total


def leader_id(race):
    """Identifier of the current leader, '-' when the field is empty."""
    best = None
    for row in race["entrants"].values():
        if best is None:
            best = row
            continue
        if row["dist"] > best["dist"]:
            best = row
        elif row["dist"] == best["dist"] and row["speed"] > best["speed"]:
            best = row
        elif row["dist"] == best["dist"] and row["speed"] == best["speed"] and row["id"] < best["id"]:
            best = row
    return best["id"] if best is not None else "-"


def render_stats(race):
    """Emit the one-line STATS reply."""
    if race is None:
        return [STATUS_ERR["missing"]]
    if len(race["entrants"]) == 0:
        return [STATUS_ERR["empty"]]
    values = numeric_values(race)
    low, high = spread(values)
    line = (
        "STATS %s ticks=%d cars=%d mean=%d median=%d min=%d max=%d leader=%s dist=%d"
        % (
            race["id"], race["tick"], len(race["entrants"]),
            mean_of(values), upper_median(values), low, high,
            leader_id(race), total_distance(race),
        )
    )
    return [line]
