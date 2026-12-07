"""Exact integer statistics, least-squares trend, and deterministic forecasting."""

from store import sorted_points


def div_trunc(numerator, denominator):
    if denominator <= 0:
        return 0
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def compute_stats(series):
    points = sorted_points(series)
    if len(points) == 0:
        return None
    values = [p[1] for p in points]
    total = 0
    minimum = values[0]
    maximum = values[0]
    for value in values:
        total += value
        if value < minimum:
            minimum = value
        if value > maximum:
            maximum = value
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        median = ordered[middle]
    else:
        median = div_trunc(ordered[middle - 1] + ordered[middle], 2)
    deviation = 0
    for value in values:
        if value >= median:
            deviation += value - median
        else:
            deviation += median - value
    mad = div_trunc(deviation, len(values))
    mean = div_trunc(total, len(values))
    return {
        "n": len(values),
        "sum": total,
        "min": minimum,
        "max": maximum,
        "mean": mean,
        "median": median,
        "mad": mad,
    }


def compute_trend(series):
    points = sorted_points(series)
    count = len(points)
    if count == 0:
        return None
    sum_x = 0
    sum_y = 0
    sum_xx = 0
    sum_xy = 0
    for x, y in points:
        sum_x += x
        sum_y += y
        sum_xx += x * x
        sum_xy += x * y
    numerator = count * sum_xy - sum_x * sum_y
    denominator = count * sum_xx - sum_x * sum_x
    if denominator <= 0:
        slope = 0
    else:
        slope = div_trunc(numerator * 1000, denominator)
    if slope > 0:
        direction = "UP"
    elif slope < 0:
        direction = "DOWN"
    else:
        direction = "FLAT"
    return {"n": count, "slope": slope, "direction": direction, "points": points}


def forecast(series, steps):
    points = sorted_points(series)
    if len(points) == 0:
        return None
    trend = compute_trend(series)
    slope = trend["slope"]
    last_x, last_y = points[-1]
    result = []
    for step in range(1, steps + 1):
        future_x = last_x + step
        future_y = last_y + div_trunc(slope * step, 1000)
        result.append((future_x, future_y))
    return result
