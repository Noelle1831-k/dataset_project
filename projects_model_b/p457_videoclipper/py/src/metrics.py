"""Integer statistical rollups and canonical output formatting."""

from domain import LONG_CLIP_MS


def percentile_value(values, percentile):
    """Nearest-rank percentile using zero-based floor indexing."""
    if not values:
        return 0
    index = ((len(values) - 1) * percentile) // 100
    return values[index]


def summarize(clips):
    """Compute the deterministic report tuple for the current clip set."""
    count = len(clips)
    if count == 0:
        return (0, 0, 0, 0, 0, 0, 0, 0, 0)
    lengths = sorted(clip.length_ms for clip in clips)
    total_len = sum(lengths)
    mean_len = total_len // count
    if count % 2 == 1:
        median_len = lengths[count // 2]
    else:
        median_len = (lengths[count // 2 - 1] + lengths[count // 2]) // 2
    p90_len = percentile_value(lengths, 90)
    total_score = sum(clip.score_bp for clip in clips)
    avg_score = total_score // count
    long_count = sum(1 for clip in clips if clip.length_ms > LONG_CLIP_MS)
    return (
        count, total_len, mean_len, median_len, p90_len, lengths[0],
        lengths[-1], avg_score, long_count
    )


def render_report(clips):
    count, total_len, mean_len, median_len, p90_len, min_len, max_len, \
        avg_score, long_count = summarize(clips)
    return [
        "OK REPORT count={} total_len={} mean_len={} median_len={} "
        "p90_len={} min_len={} max_len={} avg_score={} long_clips={}".format(
            count, total_len, mean_len, median_len, p90_len, min_len,
            max_len, avg_score, long_count
        )
    ]


def render_clip(clip):
    return (
        "CLIP id={} source={} start={} end={} len={} priority={} score={}".format(
            clip.ident, clip.source, clip.start_ms, clip.end_ms,
            clip.length_ms, clip.priority, clip.score_bp
        )
    )


def render_filter(total, rows):
    lines = ["OK FILTER total={} shown={}".format(total, len(rows))]
    lines.extend(render_clip(clip) for clip in rows)
    return lines


def render_inspect(clip, revision):
    return [
        "OK INSPECT id={} source={} start={} end={} len={} priority={} "
        "score={} rev={}".format(
            clip.ident, clip.source, clip.start_ms, clip.end_ms,
            clip.length_ms, clip.priority, clip.score_bp, revision
        )
    ]
