"""Predicate filtering and deterministic multi-key ranking."""

from metrics import compute_stats


def summarize(track):
    """Attach the aggregate values used by filters and rankings."""
    stats = compute_stats(track)
    return {
        "track": track,
        "mean": stats["mean"],
        "peak": stats["peak"],
        "variance": stats["variance"],
    }


def filter_tracks(registry, minimum, maximum, style=None):
    """Filter tracks by inclusive mean bounds and optional style."""
    picked = []
    for track in registry.all_tracks():
        summary = summarize(track)
        if summary["mean"] < minimum * 100 or summary["mean"] > maximum * 100:
            continue
        if style is not None and track.style != style:
            continue
        picked.append(summary)
    picked.sort(key=lambda item: (-item["mean"], item["track"].track_id))
    lines = ["FILTER count=%d" % len(picked)]
    for item in picked:
        track = item["track"]
        lines.append(
            "TRACK id=%s mean_x100=%d style=%s bars=%d"
            % (track.track_id, item["mean"], track.style, track.bars)
        )
    return "\n".join(lines)


def leaderboard(registry, metric, limit):
    """Rank tracks by one summary metric, then id ascending."""
    rows = []
    for track in registry.all_tracks():
        summary = summarize(track)
        rows.append((summary[metric], track.track_id))
    rows.sort(key=lambda row: (-row[0], row[1]))
    visible = rows[:limit]
    lines = ["LEADERBOARD metric=%s count=%d" % (metric, len(visible))]
    for position, row in enumerate(visible, 1):
        lines.append("RANK pos=%d id=%s value=%d" % (position, row[1], row[0]))
    return "\n".join(lines)
