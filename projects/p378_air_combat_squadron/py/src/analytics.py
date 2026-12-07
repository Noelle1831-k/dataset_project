"""Aggregate squadron statistics and report formatting."""


def mean_of(total, count):
    """Floor mean, guarding the empty roster."""
    if count == 0:
        return 0
    return total // count


def median_of(sorted_values):
    """Lower median of an already sorted integer list."""
    if len(sorted_values) == 0:
        return 0
    return sorted_values[(len(sorted_values) - 1) // 2]


def count_outliers(values, mean):
    """Planes whose power exceeds twice the roster mean."""
    hits = 0
    if mean <= 0:
        return hits
    for value in values:
        if value > mean * 2:
            hits += 1
    return hits


def cmd_stats(sq):
    """STATS — roster totals, integer mean/median and outlier count."""
    if not sq.active:
        return "ERR NO_INIT"
    values = []
    kills = 0
    damage = 0
    for plane in sq.planes:
        values.append(plane.power())
        kills += plane.kills
        damage += plane.damage
    count = len(values)
    total = 0
    for value in values:
        total += value
    mean = mean_of(total, count)
    ordered = sorted(values)
    median = median_of(ordered)
    if count == 0:
        maximum = 0
        minimum = 0
    else:
        maximum = ordered[count - 1]
        minimum = ordered[0]
    outliers = count_outliers(values, mean)
    return "OK STATS %d %d %d %d %d %d %d %d %d" % (
        count,
        total,
        mean,
        median,
        maximum,
        minimum,
        kills,
        damage,
        outliers,
    )
