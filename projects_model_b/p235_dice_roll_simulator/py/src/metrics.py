"""Integer statistics rollups, percentile selection and output formatters."""

def isqrt(value):
    """Exact floor square root using binary search (no floating point)."""
    if value < 0:
        return 0
    low = 0
    high = value + 1
    while low + 1 < high:
        mid = (low + high) // 2
        if mid * mid <= value:
            low = mid
        else:
            high = mid
    return low

def percentile(values, pct):
    """Nearest-rank percentile over an already sorted integer list."""
    if not values:
        return 0
    index = ((len(values) - 1) * pct) // 100
    return values[index]

def compute_stats(sums):
    """Compute integer mean/median/spread and floor standard deviation."""
    values = sorted(sums)
    count = len(values)
    total = 0
    squares = 0
    for value in values:
        total += value
        squares += value * value
    mean = total // count
    if count % 2 == 1:
        median = values[count // 2]
    else:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    numerator = squares * count - total * total
    variance = numerator // (count * count)
    stats = {
        "n": count,
        "mean": mean,
        "median": median,
        "min": values[0],
        "max": values[-1],
        "p25": percentile(values, 25),
        "p75": percentile(values, 75),
        "sd": isqrt(variance),
    }
    return stats

def format_stats(stats):
    """Canonical one-line STATS rendering."""
    return ("STATS N=%d MEAN=%d MEDIAN=%d MIN=%d MAX=%d P25=%d P75=%d SD=%d" % (
        stats["n"], stats["mean"], stats["median"], stats["min"],
        stats["max"], stats["p25"], stats["p75"], stats["sd"]))
