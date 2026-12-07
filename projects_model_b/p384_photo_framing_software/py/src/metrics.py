"""Integer statistical rollups and canonical report rendering."""


def median(sorted_values):
    """Compute a non-negative integer median with floor midpoint."""
    n = len(sorted_values)
    if n == 0:
        return 0
    if n % 2 == 1:
        return sorted_values[n // 2]
    return (sorted_values[n // 2 - 1] + sorted_values[n // 2]) // 2


def percentile90(sorted_values):
    """Nearest-rank 90th percentile using exact integer index arithmetic."""
    n = len(sorted_values)
    if n == 0:
        return 0
    rank = (9 * n + 9) // 10
    return sorted_values[rank - 1]


def summarize(frames):
    """Render aggregate catalogue statistics."""
    scores = sorted(frame.score() for frame in frames)
    n = len(scores)
    total_score = sum(scores)
    total_width = sum(frame.width for frame in frames)
    total_border = sum(frame.border for frame in frames)
    mean_score = total_score // n if n else 0
    return ("REPORT frames=%d total_score=%d mean=%d median=%d p90=%d "
            "min=%d max=%d total_width=%d total_border=%d" %
            (n, total_score, mean_score, median(scores), percentile90(scores),
             scores[0] if n else 0, scores[-1] if n else 0, total_width, total_border))


def detail(frame, revision):
    """Render a single frame with registry revision metadata."""
    return ("REPORT %s style=%s width=%d border=%d effect=%s score=%d rev=%d" %
            (frame.frame_id, frame.style, frame.width, frame.border,
             frame.effect, frame.score(), revision))
