"""Deterministic multi-key ordering and median helpers."""

ORDERS = ("id", "beats", "bars")


def order_tracks(tracks, order):
    """Sort a track list with an explicit deterministic tie-break."""
    if order == "id":
        return sorted(tracks, key=lambda track: track.id)
    if order == "beats":
        return sorted(tracks, key=lambda track: (-track.beats, track.id))
    return sorted(tracks, key=lambda track: (-track.bars, -track.beats, track.id))


def top_by_bars(tracks, limit):
    """Return at most limit tracks ordered by descending bar length."""
    ranked = order_tracks(tracks, "bars")
    if limit < 0:
        return []
    return ranked[:limit]


def median_of(values):
    """Integer median: middle element or floor average of the middle pair."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def bar_span(tracks):
    """Total bars covered by the given tracks."""
    span = 0
    for track in tracks:
        span += track.bars
    return span
