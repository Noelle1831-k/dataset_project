"""Predicate filtering, window scanning, multi-key sorting and top-K ranks."""


def scan_window(clip, start, end):
    """Ascending (frame, bps) samples whose frame lies in the window."""
    samples = []
    for frame in sorted(clip.marks):
        if frame < start:
            continue
        if frame > end:
            break
        samples.append((frame, clip.marks[frame]))
    return samples


def filter_frames(clip, min_bps, start, end):
    """Keep samples at or above the threshold, frame order preserved."""
    return [(frame, bps) for frame, bps in scan_window(clip, start, end) if bps >= min_bps]


def rank_key(sample):
    """Descending motion first, ascending frame as the tie-break."""
    frame, bps = sample
    return (-bps, frame)


def leaderboard(clip, k):
    """Top-K hotspots with deterministic multi-key ordering."""
    ranked = sorted(scan_window(clip, 0, clip.frames - 1), key=rank_key)
    return ranked[:k]


def track_window(clip, start, end):
    """Aggregate a motion window into count/mean/peak/span statistics."""
    samples = scan_window(clip, start, end)
    count = len(samples)
    total = sum(bps for _, bps in samples)
    mean = total // count if count else 0
    peak = -1
    peak_bps = 0
    for frame, bps in samples:
        if peak < 0 or bps > peak_bps:
            peak = frame
            peak_bps = bps
    span = samples[-1][0] - samples[0][0] if count >= 2 else 0
    return {"count": count, "mean": mean, "peak": peak, "peak_bps": peak_bps, "span": span}


def rank_lines(clip, k):
    """Render the ordered hotspots as protocol RANK records."""
    rows = leaderboard(clip, k)
    lines = ["OK LEADERBOARD %s count=%d" % (clip.clip_id, len(rows))]
    for index, (frame, bps) in enumerate(rows, 1):
        lines.append("RANK %d frame=%d bps=%d" % (index, frame, bps))
    return lines
