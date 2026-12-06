"""Aggregate statistics and report formatting for race results."""


def progress_values(race):
    """Collect the per car progress numbers in field order."""
    vals = []
    for rc in race.cars:
        vals.append(rc.progress)
    return vals


def floor_mean(vals):
    """Integer mean using non-negative floor division."""
    if not vals:
        return 0
    total = 0
    for v in vals:
        total += v
    return total // len(vals)


def median_value(vals):
    """Lower/upper median mean with floor semantics for even counts."""
    if not vals:
        return 0
    ordered = sorted(vals)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def damaged_count(race):
    """Count cars that took any damage."""
    count = 0
    for rc in race.cars:
        if rc.damage > 0:
            count += 1
    return count


def finished_count(race):
    """Count cars that already crossed the finish line."""
    count = 0
    for rc in race.cars:
        if rc.finished:
            count += 1
    return count


def stats_line(race):
    """Render the STATS report for a race."""
    vals = progress_values(race)
    total = 0
    for v in vals:
        total += v
    top = 0
    low = 0
    if vals:
        top = vals[0]
        low = vals[0]
        for v in vals:
            if v > top:
                top = v
            if v < low:
                low = v
    parts = [
        "STATS",
        race.rid,
        str(total),
        str(floor_mean(vals)),
        str(median_value(vals)),
        str(top),
        str(low),
        str(damaged_count(race)),
        str(finished_count(race)),
    ]
    return " ".join(parts)
