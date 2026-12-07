"""Integer statistical rollups and canonical output formatting."""


def percentile90(scores):
    """Return the P90 score using the lower integer index."""
    if not scores:
        return 0
    ordered = sorted(scores)
    index = ((len(ordered) - 1) * 90) // 100
    return ordered[index]


def summarize(registry, journal):
    """Build the integer report fields for the live repository."""
    scores = [track.score() for track in registry.tracks()]
    if not scores:
        mean = median = minimum = maximum = 0
    else:
        mean = sum(scores) // len(scores)
        ordered = sorted(scores)
        middle = len(ordered) // 2
        if len(ordered) % 2 == 1:
            median = ordered[middle]
        else:
            median = (ordered[middle - 1] + ordered[middle]) // 2
        minimum = ordered[0]
        maximum = ordered[-1]
    return {
        "tracks": len(scores),
        "mean": mean,
        "median": median,
        "p90": percentile90(scores),
        "min": minimum,
        "max": maximum,
        "created": registry.created,
        "removed": registry.removed,
        "history": journal.depth(),
    }


def format_track(track):
    """Format one filter result with canonical field order."""
    return (
        f"{track.track_id} lang={track.lang} cues={track.cues} offset={track.offset} "
        f"conf={track.confidence} score={track.score()} status={track.status()}"
    )


def format_report(summary):
    """Format the aggregate report as one deterministic line."""
    return (
        f"REPORT tracks={summary['tracks']} mean_score={summary['mean']} "
        f"median_score={summary['median']} p90_score={summary['p90']} "
        f"min_score={summary['min']} max_score={summary['max']} "
        f"created={summary['created']} removed={summary['removed']} "
        f"history={summary['history']}"
    )


def report_lines(registry, journal):
    """Return the single report line for the current state."""
    return [format_report(summarize(registry, journal))]
