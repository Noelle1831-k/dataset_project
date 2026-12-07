"""Predicate scans, multi-key ranking, and corridor filtering."""
from domain import predict


def delay_of(segment, hour):
    return predict(segment, hour)["delay"]


def filter_corridor(registry, corridor, hour, max_delay):
    rows = []
    for segment in registry.in_corridor(corridor):
        if segment.status == "OPEN":
            forecast = predict(segment, hour)
            if forecast["delay"] <= max_delay:
                rows.append((segment.sid, forecast["delay"]))
    rows.sort(key=lambda row: row[0])
    return rows


def leaderboard(registry, hour, limit):
    rows = []
    for segment in registry.open_segments():
        forecast = predict(segment, hour)
        rows.append((forecast["delay"], segment.sid, forecast["level"]))
    rows.sort(key=lambda row: (-row[0], row[1]))
    return rows[:limit], len(rows)


def corridor_counts(registry):
    counts = {}
    for segment in registry.segments():
        counts[segment.corridor] = counts.get(segment.corridor, 0) + 1
    return counts
