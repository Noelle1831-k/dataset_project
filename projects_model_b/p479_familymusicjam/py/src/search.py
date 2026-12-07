"""Predicate filtering, multi-key ordering and top-K leaderboard selection."""


def score_key(track):
    """Composite ranking key: score desc, skill desc, tempo asc, id asc."""
    return (-track.score(), -track.level, track.tempo, track.tid)


def sort_tracks(tracks, mode):
    """Return a new list ordered by the requested canonical mode."""
    items = list(tracks)
    if mode == "id":
        items.sort(key=lambda track: track.tid)
        return items
    if mode == "tempo":
        items.sort(key=lambda track: (track.tempo, track.tid))
        return items
    if mode == "bars":
        items.sort(key=lambda track: (-track.bars, track.tid))
        return items
    items.sort(key=score_key)
    return items


def accepts(track, instrument, min_level, max_tempo):
    """Evaluate the FILTER guard chain, returning False on the first miss."""
    if instrument is not None and track.instrument != instrument:
        return False
    if min_level is not None and track.level < min_level:
        return False
    if max_tempo is not None and track.tempo > max_tempo:
        return False
    return True


def filter_tracks(tracks, instrument, min_level, max_tempo, mode):
    """Predicate scan followed by canonical ordering of the survivors."""
    selected = []
    for track in tracks:
        if accepts(track, instrument, min_level, max_tempo):
            selected.append(track)
        else:
            continue
    return sort_tracks(selected, mode)


def top_k(tracks, k):
    """First k tracks of the leaderboard ordering."""
    ordered = sort_tracks(tracks, "score")
    if k >= len(ordered):
        return ordered
    return ordered[:k]
