"""Integer statistical rollups and canonical output formatting."""


def aggregate(confidences):
    """Compute count, floor mean/median, nearest-rank P95 and Tukey outliers."""
    values = sorted(confidences)
    count = len(values)
    if count == 0:
        return {
            "count": 0, "total": 0, "avg": 0, "median": 0,
            "p95": 0, "outliers": 0, "minimum": 0, "maximum": 0,
        }
    total = 0
    for value in values:
        total += value
    middle = count // 2
    if count % 2 == 1:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    p95 = values[(95 * count + 99) // 100 - 1]
    q1 = values[(count + 3) // 4 - 1]
    q3 = values[(3 * count + 2) // 4 - 1]
    iqr = q3 - q1
    low = q1 - (3 * iqr) // 2
    high = q3 + (3 * iqr) // 2
    outliers = 0
    for value in values:
        if value < low or value > high:
            outliers += 1
    return {
        "count": count, "total": total, "avg": total // count, "median": median,
        "p95": p95, "outliers": outliers, "minimum": values[0], "maximum": values[-1],
    }


def cue_line(track, cue):
    """Render one canonical cue record in milliseconds and basis points."""
    return (
        f"CUE track={track.track_id} start={cue.start_ms} end={cue.end_ms} "
        f"dur={cue.duration()} conf={cue.confidence} size={cue.size} "
        f"color={cue.color} text={cue.text}"
    )


def summary_line(tracks, cues, total_duration, agg):
    """Render the global report header."""
    return (
        f"OK REPORT tracks={tracks} cues={cues} total_duration_ms={total_duration} "
        f"avg_conf={agg['avg']} median_conf={agg['median']} p95_conf={agg['p95']} "
        f"outliers={agg['outliers']}"
    )


def track_line(track, agg):
    """Render a detailed track header without emitting cue rows."""
    return (
        f"OK REPORT track={track.track_id} lang={track.lang} "
        f"duration_ms={track.duration_ms} cues={track.cue_count()} "
        f"total_duration_ms={track.total_duration()} avg_conf={agg['avg']} "
        f"median_conf={agg['median']} min_conf={agg['minimum']} max_conf={agg['maximum']}"
    )


def rank_line(position, track):
    """Render one leaderboard row using floor average confidence."""
    return (
        f"RANK pos={position} track={track.track_id} cues={track.cue_count()} "
        f"avg_conf={track.average_conf()} total_duration_ms={track.total_duration()}"
    )
