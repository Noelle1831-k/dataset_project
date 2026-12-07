"""Predicate scans, best-lap tables and multi-key leaderboards."""


def best_times(registry, track_id):
    """Fold every lap on a track into the fastest time per car."""
    table = {}
    for lap in registry.laps_on_track(track_id):
        current = table.get(lap.car)
        if current is None or lap.time < current:
            table[lap.car] = lap.time
    return table


def lap_counts(registry, track_id):
    """Count attempts per car on a single circuit."""
    counts = {}
    for lap in registry.laps_on_track(track_id):
        counts[lap.car] = counts.get(lap.car, 0) + 1
    return counts


def rank(registry, track_id, limit):
    """Return the top-K (car, best) pairs ordered by time then id."""
    table = best_times(registry, track_id)
    entries = sorted(table.items(), key=lambda item: (item[1], item[0]))
    return entries[:limit]


def format_rank(entries, registry, track_id):
    """Render canonical RANK output lines."""
    counts = lap_counts(registry, track_id)
    lines = []
    position = 1
    for car_id, best in entries:
        lines.append(
            "RANK pos=%d car=%s best=%d laps=%d"
            % (position, car_id, best, counts.get(car_id, 0))
        )
        position += 1
    return lines


def scan_within(registry, track_id, ceiling):
    """Predicate scan used by range checks and diagnostics."""
    selected = []
    for lap in registry.laps_on_track(track_id):
        if lap.time <= ceiling:
            selected.append(lap)
    return selected
