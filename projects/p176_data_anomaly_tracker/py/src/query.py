"""Inclusive range scans over stored observations."""
import analytics


def select_points(series, low, high):
    chosen = []
    for point in series["points"]:
        if point["ts"] < low:
            continue
        if point["ts"] > high:
            break
        chosen.append(point)
    return chosen


def anomaly_count(state, series_id, low, high):
    count = 0
    for anomaly in state["anomalies"]:
        if anomaly["sid"] != series_id:
            continue
        if low <= anomaly["ts"] <= high:
            count += 1
    return count


def query_range(state, series, low, high):
    points = select_points(series, low, high)
    stats = analytics.range_summary(points)
    alerts = anomaly_count(state, series["id"], low, high)
    return "OK QUERY {} n={} min={} max={} mean={} anomalies={}".format(
        series["id"], stats["count"], stats["min"], stats["max"],
        stats["mean"], alerts)
