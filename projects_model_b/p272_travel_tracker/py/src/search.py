"""Predicate filtering, stable multi-key sorting, and top-K rankings."""
from functools import cmp_to_key
from domain import ACTIVITIES, decode_int

SORT_KEYS = ("id", "dest", "year", "days", "cost", "rating", "photos", "activity")
LEADER_KEYS = ("rating", "cost", "days", "photos")
FILTER_KEYS = {"activity", "status", "year", "min_rating", "max_rating", "min_days",
               "max_days", "max_cost", "sort", "order", "top"}


def _value(trip, key):
    return getattr(trip, key)


def _compare(left, right, key, descending):
    lv = _value(left, key)
    rv = _value(right, key)
    if lv != rv:
        if descending:
            return -1 if lv > rv else 1
        return -1 if lv < rv else 1
    if left.id == right.id:
        return 0
    return -1 if left.id < right.id else 1


def _sorted(trips, key, order):
    descending = order == "desc"
    return sorted(trips, key=cmp_to_key(lambda a, b: _compare(a, b, key, descending)))


def filter_trips(trips, fields):
    """Apply validated predicates then deterministic primary/id sorting."""
    for key in fields:
        if key not in FILTER_KEYS:
            return None, "BAD_ARG"
    activity = fields.get("activity")
    if activity is not None and activity not in ACTIVITIES:
        return None, "BAD_ARG"
    status = fields.get("status")
    if status is not None and status not in ("past", "future"):
        return None, "BAD_ARG"
    integers = (("year", 1900, 2100), ("min_rating", 0, 10000), ("max_rating", 0, 10000),
                ("min_days", 1, 365), ("max_days", 1, 365),
                ("max_cost", 0, 100000000), ("top", 1, 100))
    limits = {}
    for name, low, high in integers:
        if name in fields:
            value, error = decode_int(fields[name], low, high)
            if error:
                return None, error
            limits[name] = value
    sort_key = fields.get("sort", "id")
    if sort_key not in SORT_KEYS:
        return None, "BAD_ARG"
    order = fields.get("order", "asc")
    if order not in ("asc", "desc"):
        return None, "BAD_ARG"
    selected = []
    for trip in trips:
        if activity is not None and trip.activity != activity:
            continue
        if status is not None and trip.status() != status:
            continue
        if "year" in limits and trip.year != limits["year"]:
            continue
        if "min_rating" in limits and trip.rating < limits["min_rating"]:
            continue
        if "max_rating" in limits and trip.rating > limits["max_rating"]:
            continue
        if "min_days" in limits and trip.days < limits["min_days"]:
            continue
        if "max_days" in limits and trip.days > limits["max_days"]:
            continue
        if "max_cost" in limits and trip.cost > limits["max_cost"]:
            continue
        selected.append(trip)
    ordered = _sorted(selected, sort_key, order)
    if "top" in limits:
        ordered = ordered[:limits["top"]]
    return ordered, ""


def leaderboard(trips, fields):
    """Rank by one descending integer metric with an ascending id tie-break."""
    if any(key not in ("key", "top") for key in fields):
        return None, None, "BAD_ARG"
    metric = fields.get("key", "rating")
    if metric not in LEADER_KEYS:
        return None, None, "BAD_ARG"
    top = 10
    if "top" in fields:
        top, error = decode_int(fields["top"], 1, 100)
        if error:
            return None, None, error
    ordered = _sorted(trips, metric, "desc")[:top]
    return metric, ordered, ""
