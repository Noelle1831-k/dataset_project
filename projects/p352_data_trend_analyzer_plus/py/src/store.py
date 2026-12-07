"""Core series container, point index, limits, and state cloning."""

MAX_SERIES = 100
MAX_POINTS = 2000


class Store:
    def __init__(self):
        self.series = {}


def empty_store():
    return Store()


def create_series(store, sid, label):
    if sid in store.series:
        return False
    if len(store.series) >= MAX_SERIES:
        return False
    store.series[sid] = {"id": sid, "label": label, "points": {}}
    return True


def get_series(store, sid):
    return store.series.get(sid)


def has_series(store, sid):
    return sid in store.series


def put_point(store, sid, x, y):
    series = get_series(store, sid)
    if series is None:
        return "ID"
    points = series["points"]
    if x not in points and len(points) >= MAX_POINTS:
        return "FULL"
    points[x] = y
    return "OK"


def drop_point(store, sid, x):
    series = get_series(store, sid)
    if series is None:
        return "ID"
    if x not in series["points"]:
        return "EMPTY"
    del series["points"][x]
    return "OK"


def sorted_points(series):
    points = series["points"]
    return [(x, points[x]) for x in sorted(points)]


def series_count(series):
    return len(series["points"])


def list_series(store):
    ids = sorted(store.series)
    return [store.series[sid] for sid in ids]


def clone_store(store):
    copy = Store()
    for sid, series in store.series.items():
        points = {}
        for x, y in series["points"].items():
            points[x] = y
        copy.series[sid] = {"id": sid, "label": series["label"], "points": points}
    return copy
