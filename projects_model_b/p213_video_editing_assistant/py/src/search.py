"""Predicate filtering, stable ordering and top-K selection."""

from domain import ACTIONS, SORTS


def clip_row(clip):
    """Render one canonical clip row."""
    return (f"ROW id={clip['id']} dur={clip['dur']} quality={clip['quality']} "
            f"motion={clip['motion']} tilt={clip['tilt']} score={clip['score']} "
            f"action={clip['action']}")


def order_clips(clips, sort_key, descending):
    """Sort by a supported metric with id as the final tie-break."""
    if sort_key == "id":
        return sorted(clips, key=lambda clip: clip["id"], reverse=descending)
    field = "dur" if sort_key == "duration" else sort_key
    sign = -1 if descending else 1
    return sorted(clips, key=lambda clip: (sign * clip[field], clip["id"]))


def filter_clips(clips, qmin=0, qmax=100, dmax=600000, action=None,
                 sort_key="score", descending=True, limit=100):
    """Apply all predicate guards, sort, then cap the result."""
    if sort_key not in SORTS or limit < 0:
        raise ValueError("ARG")
    selected = []
    for clip in clips:
        if clip["quality"] < qmin or clip["quality"] > qmax:
            continue
        if clip["dur"] > dmax:
            continue
        if action is not None and clip["action"] != action:
            continue
        selected.append(clip)
    ordered = order_clips(selected, sort_key, descending)
    return ordered[:limit]


def leaderboard(clips, limit, metric="score", descending=True):
    """Return ranked tuples for a single integer metric."""
    if metric not in ("score", "quality", "duration"):
        raise ValueError("ARG")
    field = "dur" if metric == "duration" else metric
    ordered = order_clips(clips, metric, descending)
    rows = []
    for index, clip in enumerate(ordered[:limit], 1):
        rows.append(f"RANK rank={index} id={clip['id']} value={clip[field]}")
    return rows


def filter_lines(clips, **kwargs):
    """Format a filtered count followed by matching rows."""
    rows = filter_clips(clips, **kwargs)
    return [f"COUNT {len(rows)}"] + [clip_row(clip) for clip in rows]


def is_action(value):
    """Return whether a normalized action token is supported."""
    return value.upper() in ACTIONS
