"""Integer statistical rollups, forecast generation, and row formats."""

from domain import (ST_BAD_ID, ST_EMPTY, ST_NOT_FOUND, ST_OK, valid_id)
from lexer import parse_horizon, require


def trunc_div(total, count):
    """Divide toward zero so every language agrees on negative values."""
    if count <= 0:
        return 0
    if total >= 0:
        return total // count
    return -((-total) // count)


def mean_value(series):
    total = sum(series.values)
    return trunc_div(total, len(series.values))


def median_value(series):
    """Return the middle observation, averaging the two middles when even."""
    if not series.values:
        return 0
    ordered = sorted(series.values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return trunc_div(ordered[middle - 1] + ordered[middle], 2)


def latest_value(series):
    return series.values[-1] if series.values else 0


def trend_value(series):
    """Average consecutive delta, truncated toward zero."""
    if len(series.values) < 2:
        return 0
    total = 0
    for index in range(1, len(series.values)):
        total += series.values[index] - series.values[index - 1]
    return trunc_div(total, len(series.values) - 1)


def format_row(series):
    return "ROW id={} mean={} median={} latest={} n={} trend={}".format(
        series.series_id, mean_value(series), median_value(series),
        latest_value(series), len(series.values), trend_value(series))


def forecast_lines(registry, args):
    """Validate and render a deterministic linear continuation."""
    require(args, ("id", "horizon"), ("id", "horizon"))
    series_id = args["id"]
    if not valid_id(series_id):
        return ST_BAD_ID, []
    series = registry.find(series_id)
    if series is None:
        return ST_NOT_FOUND, []
    if len(series.values) < 2:
        return ST_EMPTY, []
    horizon = parse_horizon(args["horizon"])
    slope = trend_value(series)
    base = series.values[-1]
    lines = ["FORECAST id={} slope={} base={} horizon={}".format(
        series_id, slope, base, horizon)]
    for step in range(1, horizon + 1):
        lines.append("PREDICT step={} value={}".format(step, base + slope * step))
    return ST_OK, lines
