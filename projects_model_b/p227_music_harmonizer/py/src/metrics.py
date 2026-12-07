"""Track/global metrics and canonical output line formatting."""


def track_line(track):
    """Render the compact row used by FILTER result sets."""
    return (f"TRACK id={track.track_id} key={track.key} style={track.style} "
            f"level={track.level} score={track.score} notes={len(track.notes)} "
            f"harmony={len(track.harmony)}")


def report_track(track, version):
    """Render one full track inspection with integer rollup values."""
    mean = track.total_interval // len(track.harmony) if track.harmony else 0
    return (f"REPORT id={track.track_id} key={track.key} style={track.style} "
            f"level={track.level} notes={len(track.notes)} "
            f"harmony={len(track.harmony)} mean={mean} span={track.span} "
            f"tension={track.tension} score={track.score} version={version}")


def report_global(registry, version):
    """Render an aggregate summary over all live tracks."""
    totals = registry.aggregate()
    if totals["tracks"] == 0:
        return ("REPORT tracks=0 notes=0 harmony=0 mean=0 span=0 tension=0 "
                f"score=0 top=- version={version}")
    mean = totals["total_interval"] // totals["harmony"] if totals["harmony"] else 0
    span = totals["max_note"] - totals["min_note"] if totals["harmony"] else 0
    average = totals["score"] // totals["tracks"]
    ordered = sorted(registry.all_tracks(), key=lambda item: (-item.score, item.track_id))
    top = ordered[0].track_id if ordered else "-"
    return (f"REPORT tracks={totals['tracks']} notes={totals['notes']} "
            f"harmony={totals['harmony']} mean={mean} span={span} "
            f"tension={totals['tension']} score={average} top={top} "
            f"version={version}")
