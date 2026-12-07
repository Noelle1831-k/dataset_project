"""Predicate filtering, multi-key ordering and top-K leaderboard selection."""


def rank_key(frame):
    """Sort key: bigger area first, wider border, then shallow depth, then id."""
    return (-frame.area(), -frame.border, frame.zorder, frame.photo)


def rank_frames(frames, limit):
    """Return the first `limit` frames under the canonical ranking key."""
    if limit <= 0 or not frames:
        return []
    ordered = sorted(frames, key=rank_key)
    return ordered[:limit]


def filter_frames(frames, predicate):
    """Keep frames satisfying a caller supplied predicate."""
    selected = []
    for frame in frames:
        if predicate(frame):
            selected.append(frame)
    return selected


def largest_frame(frames):
    """Return the top ranked frame, or None for an empty composition."""
    if not frames:
        return None
    best = frames[0]
    for frame in frames:
        if rank_key(frame) < rank_key(best):
            best = frame
    return best
