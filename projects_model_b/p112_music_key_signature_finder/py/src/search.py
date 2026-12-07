"""Predicate scans, multi-key ordering and top-K selection for analyses."""


def filter_tracks(tracks, mode=None, tonic=None, min_confidence=0):
    """Return analyzed tracks satisfying all supplied predicates, ID-sorted."""
    rows = []
    for track in sorted(tracks, key=lambda item: item.track_id):
        if not track.analyzed:
            continue
        if mode is not None and track.mode != mode:
            continue
        if tonic is not None and track.tonic != tonic:
            continue
        if track.confidence < min_confidence:
            continue
        rows.append(track)
    return rows


def leaderboard(tracks, limit, mode=None):
    """Rank analyzed tracks by confidence, evidence size, then stable ID."""
    eligible = []
    for track in tracks:
        if not track.analyzed:
            continue
        if mode is not None and track.mode != mode:
            continue
        eligible.append(track)
    eligible.sort(key=lambda item: (-item.confidence, -len(item.notes), item.track_id))
    return eligible[:limit]
