"""Deterministic multi-key ranking: score descending, then id ascending."""


def better(left, right):
    """Comparator predicate: is `left` ranked ahead of `right`?"""
    if left.score != right.score:
        return left.score > right.score
    return left.track_id < right.track_id


def insertion_sort(tracks):
    """Stable insertion sort driven by the `better` comparator."""
    ordered = list(tracks)
    index = 1
    while index < len(ordered):
        current = ordered[index]
        cursor = index - 1
        while cursor >= 0 and better(current, ordered[cursor]):
            ordered[cursor + 1] = ordered[cursor]
            cursor -= 1
        ordered[cursor + 1] = current
        index += 1
    return ordered


def rank_tracks(tracks, k):
    """Sort then truncate to the top-k. Returns (rows, actual_count)."""
    ordered = insertion_sort(tracks)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    rows = []
    position = 1
    while position <= limit:
        track = ordered[position - 1]
        rows.append(str(position) + " " + track.track_id + " " + str(track.score))
        position += 1
    return rows, limit


def format_rank(rows, actual):
    """Rank output block: header first, then positional rows."""
    lines = ["OK RANK " + str(actual)]
    for row in rows:
        lines.append(row)
    return lines


def percentile_bucket(score, maximum):
    """Map a score onto a 0..100 coarse percentile without floating point."""
    if maximum <= 0:
        return 0
    scaled = score * 100
    return scaled // maximum


def mood_mix(ranked):
    """Return the mood of the top ranked track, or '-' when the list is empty."""
    if len(ranked) == 0:
        return "-"
    return ranked[0].mood
