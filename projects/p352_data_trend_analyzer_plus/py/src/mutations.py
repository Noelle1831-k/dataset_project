"""Successful state transitions with snapshot hooks for every mutation."""

from store import MAX_POINTS, MAX_SERIES, create_series, get_series, put_point, drop_point


def apply_create(store, history, sid, label):
    if get_series(store, sid) is not None:
        return "EXISTS"
    if len(store.series) >= MAX_SERIES:
        return "FULL"
    history.record(store, "CREATE")
    create_series(store, sid, label)
    return "OK"


def apply_add(store, history, sid, x, y):
    series = get_series(store, sid)
    if series is None:
        return "ID"
    points = series["points"]
    if x not in points and len(points) >= MAX_POINTS:
        return "FULL"
    history.record(store, "ADD")
    put_point(store, sid, x, y)
    return "OK"


def apply_del(store, history, sid, x):
    series = get_series(store, sid)
    if series is None:
        return "ID"
    if x not in series["points"]:
        return "EMPTY"
    history.record(store, "DEL")
    drop_point(store, sid, x)
    return "OK"
