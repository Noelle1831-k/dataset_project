"""Ordered listing and binary-search range scans."""

from store import get_series, list_series, sorted_points


def lower_bound(points, target):
    left = 0
    right = len(points)
    while left < right:
        mid = left + (right - left) // 2
        if points[mid][0] < target:
            left = mid + 1
        else:
            right = mid
    return left


def select_range(series, low, high):
    points = sorted_points(series)
    left = lower_bound(points, low)
    right = lower_bound(points, high + 1)
    return points[left:right]


def query_range(store, sid, low, high):
    series = get_series(store, sid)
    if series is None:
        return None
    return select_range(series, low, high)


def query_list(store):
    return list_series(store)
