"""Aggregate statistics and report formatting."""

from ranking import score_of


def total_duration(tracks):
    total = 0
    for track in tracks:
        total += track.dur
    return total


def mean_bpm(tracks):
    if not tracks:
        return 0
    total = 0
    for track in tracks:
        total += track.bpm
    return total // len(tracks)


def median_bpm(tracks):
    if not tracks:
        return 0
    values = sorted(track.bpm for track in tracks)
    n = len(values)
    if n % 2 == 1:
        return values[n // 2]
    left = values[n // 2 - 1]
    right = values[n // 2]
    return (left + right) // 2


def loudest(tracks):
    """Track with the highest gain; smallest id wins ties."""
    best = None
    for track in tracks:
        if best is None:
            best = track
            continue
        if track.gain > best.gain:
            best = track
        elif track.gain == best.gain and track.id < best.id:
            best = track
    return best


def stats_line(store):
    tracks = [store.get(track_id) for track_id in store.ids()]
    tracks = [t for t in tracks if t is not None]
    if not tracks:
        return "STATS count=0 dur=0 mean_bpm=0 median_bpm=0 max_gain=-:0"
    best = loudest(tracks)
    return "STATS count=%d dur=%d mean_bpm=%d median_bpm=%d max_gain=%s:%d" % (
        len(tracks),
        total_duration(tracks),
        mean_bpm(tracks),
        median_bpm(tracks),
        best.id,
        best.gain,
    )


def summary(store):
    """Compact diagnostic used by the RANK/STATS cross-check path."""
    tracks = [store.get(track_id) for track_id in store.ids()]
    tracks = [t for t in tracks if t is not None]
    if not tracks:
        return (0, 0)
    return (len(tracks), sum(score_of(t) for t in tracks))
