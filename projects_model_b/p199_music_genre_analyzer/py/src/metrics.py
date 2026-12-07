"""Integer-only rollups and canonical output renderers."""


def mean_int(values):
    """Non-negative floor mean, or zero for an empty sequence."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    """Median using the lower middle element for even cardinality."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile_90(values):
    """Nearest-rank 90th percentile with integer index arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * 90 + 99) // 100 - 1
    return ordered[max(0, index)]


def summarize(tracks):
    """Compute protocol summary fields over a track collection."""
    confidences = [track.confidence for track in tracks]
    return {
        "count": len(tracks),
        "mean_confidence": mean_int(confidences),
        "median_confidence": lower_median(confidences),
        "p90_confidence": percentile_90(confidences),
        "high": sum(1 for track in tracks if track.confidence >= 8500),
    }


def render_summary(summary):
    """Render aggregate metrics as one protocol line."""
    return (f"SUMMARY count={summary['count']} mean_confidence={summary['mean_confidence']} "
            f"median_confidence={summary['median_confidence']} p90_confidence={summary['p90_confidence']} "
            f"high={summary['high']}")


def render_track(track):
    """Render one detailed track line."""
    tier = "high" if track.confidence >= 8500 else "medium" if track.confidence >= 6500 else "low"
    return (f"TRACK {track.ident} genre={track.genre} confidence={track.confidence} "
            f"energy={track.energy} tempo={track.tempo} tier={tier}")
