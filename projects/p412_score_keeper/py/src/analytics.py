"""Aggregate statistics with integer-only arithmetic."""

import store


def collect_points(state):
    points = []
    for event in state["events"]:
        points.append(event["points"])
    return points


def floor_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def lower_median(points):
    if len(points) == 0:
        return 0
    ordered = sorted(points)
    return ordered[(len(ordered) - 1) // 2]


def buckets(points):
    counts = {}
    for value in points:
        if value in counts:
            counts[value] += 1
        else:
            counts[value] = 1
    ordered = sorted(counts.keys())
    rows = []
    for value in ordered:
        rows.append([value, counts[value]])
    return rows


def handle_stats(state, args):
    if not state["active"]:
        return ["ERR STATE"]
    if len(args) != 0:
        return ["ERR STATS_ARGS"]
    points = collect_points(state)
    total = store.total_points(state)
    home = store.team_score(state, store.HOME)
    away = store.team_score(state, store.AWAY)
    lead = home - away
    if lead < 0:
        lead = -lead
    maximum = 0
    for value in points:
        if value > maximum:
            maximum = value
    count = len(points)
    lines = [
        "OK STATS events=%d home=%d away=%d lead=%d mean=%d median=%d max=%d"
        % (count, home, away, lead, floor_mean(total, count), lower_median(points), maximum)
    ]
    for row in buckets(points):
        lines.append("BUCKET %d %d" % (row[0], row[1]))
    return lines
