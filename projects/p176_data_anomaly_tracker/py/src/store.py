"""In-memory model and deterministic state initialization."""

MAX_SERIES = 100
MAX_POINTS = 2000
MAX_SNAPSHOTS = 50


def new_state():
    return {"series": {}, "anomalies": [], "snapshots": [], "next_anomaly": 1}


def new_series(series_id, window, threshold_bp):
    return {
        "id": series_id,
        "window": window,
        "threshold_bp": threshold_bp,
        "points": [],
    }


def find_point(points, timestamp):
    for index, point in enumerate(points):
        if point["ts"] == timestamp:
            return index
    return -1


def insert_point(points, point):
    pos = 0
    while pos < len(points) and points[pos]["ts"] < point["ts"]:
        pos += 1
    if pos < len(points) and points[pos]["ts"] == point["ts"]:
        points[pos]["value"] = point["value"]
        return False
    points.insert(pos, point)
    return True


def find_anomaly(state, anomaly_id):
    for anomaly in state["anomalies"]:
        if anomaly["aid"] == anomaly_id:
            return anomaly
    return None


def find_anomaly_at(state, series_id, timestamp):
    for anomaly in state["anomalies"]:
        if anomaly["sid"] == series_id and anomaly["ts"] == timestamp:
            return anomaly
    return None
