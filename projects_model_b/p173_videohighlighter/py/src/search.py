"""Candidate filtering, multi-key ordering, and greedy reel selection."""


def interval_conflict(left, right):
    """Return True when two half-open millisecond intervals overlap."""
    return left.start < right.end and right.start < left.end


def select_reel(video, budget):
    """Greedily choose high-value non-overlapping candidates under a budget."""
    ordered = sorted(
        video.segments.values(),
        key=lambda segment: (
            -segment.score,
            segment.length(),
            segment.start,
            segment.sid,
        ),
    )
    chosen = []
    used = 0
    for segment in ordered:
        if segment.length() > budget - used:
            continue
        blocked = False
        for picked in chosen:
            if interval_conflict(segment, picked):
                blocked = True
                break
        if blocked:
            continue
        chosen.append(segment)
        used += segment.length()
    chosen.sort(key=lambda segment: (segment.start, segment.sid))
    return chosen, used


def rank_videos(registry, top_k, min_total, min_segments):
    """Filter videos by inclusive thresholds, then sort by aggregate and id."""
    rows = []
    for video in registry.all_videos():
        total = video.total_score()
        count = video.count()
        if total < min_total or count < min_segments:
            continue
        rows.append((video, total, count))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0].video_id))
    return rows[:top_k]
