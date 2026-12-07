"""Statistical rollups (mean/median/percentiles) and protocol formatters."""


def sorted_samples(clip):
    """Ascending copy of every motion sample in the clip."""
    return sorted(clip.marks.values())


def median_of(values):
    """Integer median: middle element, or floor mean of the two middles."""
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def percentile_of(values, percent):
    """Nearest-rank percentile using non-negative integer floor division."""
    count = len(values)
    if count == 0:
        return 0
    return values[((count - 1) * percent) // 100]


def peak_sample(clip):
    """Highest-bps frame, smallest frame index winning every tie."""
    peak = -1
    peak_bps = 0
    for frame in sorted(clip.marks):
        bps = clip.marks[frame]
        if peak < 0 or bps > peak_bps:
            peak, peak_bps = frame, bps
    return peak, peak_bps


def report_stats(clip):
    """Full statistical rollup for one clip."""
    values = sorted_samples(clip)
    count = len(values)
    total = sum(values)
    mean = total // count if count else 0
    peak, peak_bps = peak_sample(clip)
    coverage = (count * 10000) // clip.frames
    return {
        "marks": count,
        "sum": total,
        "mean": mean,
        "median": median_of(values),
        "p90": percentile_of(values, 90),
        "peak": peak,
        "peak_bps": peak_bps,
        "coverage": coverage,
    }


def format_report(clip):
    """Render the rollup as the single OK REPORT record."""
    stats = report_stats(clip)
    return [
        "OK REPORT %s marks=%d sum=%d mean=%d median=%d p90=%d peak=%d peak_bps=%d coverage=%d"
        % (
            clip.clip_id,
            stats["marks"],
            stats["sum"],
            stats["mean"],
            stats["median"],
            stats["p90"],
            stats["peak"],
            stats["peak_bps"],
            stats["coverage"],
        )
    ]


def format_frame_lines(clip_id, rows):
    """Render a filtered sample list: header plus FRAME records."""
    lines = ["OK FILTER %s count=%d" % (clip_id, len(rows))]
    for frame, bps in rows:
        lines.append("FRAME %d %d" % (frame, bps))
    return lines
