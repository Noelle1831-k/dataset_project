"""Predicate matching and filtered segment scans."""

from store import STATUS_VALUES


def status_matches(segment, wanted):
    if wanted == "ANY":
        return True
    return segment.status == wanted


def select_segments(store, wanted):
    chosen = []
    for sid in sorted(store.segments):
        segment = store.get(sid)
        if status_matches(segment, wanted):
            chosen.append(segment)
    return chosen


def count_by_status(segments):
    counts = {"FREE": 0, "MODERATE": 0, "HEAVY": 0, "SEVERE": 0}
    for segment in segments:
        if segment.status in counts:
            counts[segment.status] += 1
    return counts


def valid_filter(value):
    return value == "ANY" or value in STATUS_VALUES
