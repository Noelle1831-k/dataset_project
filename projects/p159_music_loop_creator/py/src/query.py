"""Predicate filtering and simple scans over stored tracks."""


def matches(track, instrument, min_bars):
    if instrument != "*" and track.instrument != instrument:
        return False
    if track.bars < min_bars:
        return False
    return True


def filter_tracks(store, instrument, min_bars):
    """Collect tracks satisfying the instrument and bar predicates."""
    result = []
    for track in store.all_tracks():
        if matches(track, instrument, min_bars):
            result.append(track)
    return result


def count_active(tracks):
    active = 0
    for track in tracks:
        if track.active == 1:
            active += 1
    return active


def total_beats(tracks):
    total = 0
    for track in tracks:
        total += track.beats
    return total


def lookup(store, ids):
    """Return only tracks whose ids are present, in ascending id order."""
    found = []
    for track_id in ids:
        track = store.get(track_id)
        if track is not None:
            found.append(track)
    found.sort(key=lambda track: track.id)
    return found
