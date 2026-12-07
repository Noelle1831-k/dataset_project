"""Filtering, range scans and listing/pretty-print projections over the store."""

from store import MOODS


def filter_by_mood(tracks, mood):
    """Keep only tracks whose derived mood equals the requested descriptor."""
    kept = []
    for track in tracks:
        if track.mood == mood:
            kept.append(track)
    return kept


def scan_score(tracks, low, high):
    """Inclusive integer score range scan over an already ordered track list."""
    found = []
    for track in tracks:
        if track.score < low:
            continue
        if track.score > high:
            break
        found.append(track)
    return found


def resolve_mood(text):
    """Return the canonical mood name for a case-insensitive filter token."""
    candidate = text.lower()
    for mood in MOODS:
        if mood == candidate:
            return mood
    return None


def format_show(track):
    """One-line canonical projection of a track."""
    parts = ["OK", "SHOW", track.track_id]
    for value in track.features():
        parts.append(str(value))
    parts.append(track.mood)
    parts.append(str(track.score))
    return " ".join(parts)


def format_list(store, mood, limit):
    """Render the LIST header plus at most `limit` track lines."""
    tracks = store.all_tracks()
    if mood is not None:
        tracks = filter_by_mood(tracks, mood)
    rows = []
    emitted = 0
    for track in tracks:
        if limit is not None and emitted >= limit:
            break
        rows.append(track.track_id + " " + track.mood + " " + str(track.score))
        emitted += 1
    header = "OK LIST " + str(len(rows))
    return [header] + rows


def describe_filters(mood, limit):
    """Human readable echo used by HELP/verbose listings."""
    pieces = []
    if mood is not None:
        pieces.append("mood=" + mood)
    if limit is not None:
        pieces.append("limit=" + str(limit))
    if len(pieces) == 0:
        return "all"
    return ",".join(pieces)


def summarize_ids(tracks):
    """Comma-joined id string, capped at 6 entries with an ellipsis marker."""
    if len(tracks) == 0:
        return "-"
    names = []
    index = 0
    while index < len(tracks) and index < 6:
        names.append(tracks[index].track_id)
        index += 1
    suffix = ""
    if len(tracks) > 6:
        suffix = ",..."
    return ",".join(names) + suffix
