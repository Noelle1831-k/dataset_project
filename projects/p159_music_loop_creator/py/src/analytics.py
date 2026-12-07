"""Aggregate statistics and report line formatting."""

from query import count_active, total_beats
from ranking import median_of


def compute_stats(store):
    """Return the numeric aggregate tuple for the current store."""
    tracks = store.all_tracks()
    count = len(tracks)
    beats = total_beats(tracks)
    active = count_active(tracks)
    values = []
    for track in tracks:
        values.append(track.beats)
    mean = beats // count if count > 0 else 0
    median = median_of(values)
    millis = beats * 60000 // store.tempo if store.tempo > 0 else 0
    return count, beats, mean, median, active, store.tempo, millis


def build_stats(store):
    """Format the STATS response line."""
    count, beats, mean, median, active, tempo, millis = compute_stats(store)
    return "STATS %d %d %d %d %d %d %d" % (
        count, beats, mean, median, active, tempo, millis)


def histogram(tracks):
    """Bar-length histogram rendered as sorted label counts."""
    buckets = {}
    for track in tracks:
        key = track.bars
        if key not in buckets:
            buckets[key] = 0
        buckets[key] += 1
    parts = []
    for key in sorted(buckets.keys()):
        parts.append("%d:%d" % (key, buckets[key]))
    return " | ".join(parts)
