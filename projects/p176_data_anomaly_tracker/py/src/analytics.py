"""Integer summaries used by range queries and global statistics."""


def range_summary(points):
    if not points:
        return {"count": 0, "min": "-", "max": "-", "mean": "-"}
    low = points[0]["value"]
    high = points[0]["value"]
    total = 0
    for point in points:
        value = point["value"]
        total += value
        if value < low:
            low = value
        if value > high:
            high = value
    mean = truncate(total, len(points))
    return {"count": len(points), "min": str(low), "max": str(high), "mean": str(mean)}


def truncate(num, den):
    negative = num < 0
    value = abs(num) // abs(den)
    return -value if negative else value


def global_stats(state):
    points = 0
    for series in state["series"].values():
        points += len(series["points"])
    total_anomalies = len(state["anomalies"])
    unacked = 0
    score = 0
    for anomaly in state["anomalies"]:
        score += anomaly["score"]
        if not anomaly["acked"]:
            unacked += 1
    return "OK STATS series={} points={} anomalies={} unacked={} score={}".format(
        len(state["series"]), points, total_anomalies, unacked, score)
