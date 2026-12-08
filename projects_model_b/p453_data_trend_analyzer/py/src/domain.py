"""Series entities and invariant-preserving observation helpers."""

from dataclasses import dataclass, field


@dataclass
class Series:
    """One named time series; points are [period, value] integer pairs."""

    ident: str
    label: str
    points: list = field(default_factory=list)


def make_series(ident, label):
    """Build an empty, validated series entity."""
    return Series(ident, label, [])


def latest_period(series):
    """Return the greatest period, or zero for an empty series."""
    if not series.points:
        return 0
    return series.points[-1][0]


def find_index(series, period):
    """Locate an observation period by linear scan."""
    for index, point in enumerate(series.points):
        if point[0] == period:
            return index
    return -1


def can_append(series, period):
    """Append order is strict and monotone in period."""
    return not series.points or period > series.points[-1][0]


def append_point(series, period, value):
    """Append a point after order validation and return a status word."""
    if not can_append(series, period):
        return "ERR ORDER"
    series.points.append([period, value])
    return "OK"


def remove_point(series, period):
    """Remove an observation by period, preserving the remaining order."""
    index = find_index(series, period)
    if index < 0:
        return "ERR NOTFOUND"
    del series.points[index]
    return "OK"


def point_count(series):
    """Small aggregate used by ranking and reports."""
    return len(series.points)


def values_of(series):
    """Return a detached list of observation values."""
    result = []
    for point in series.points:
        result.append(point[1])
    return result


def window_points(series, window):
    """Select the trailing window, or every point when window is zero."""
    if window <= 0 or window >= len(series.points):
        return list(series.points)
    return list(series.points[-window:])
