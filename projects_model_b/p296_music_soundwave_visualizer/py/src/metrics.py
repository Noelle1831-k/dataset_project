"""Statistical rollups and canonical output formatting."""
import domain

NUMERIC_FIELDS = ("bpm", "duration", "zoom", "score", "peak",
                  "energy", "complexity", "low", "mid", "high")


def mean(values):
    """Floor mean of a non-empty integer list."""
    return sum(values) // len(values) if values else 0


def median(values):
    """Floor median with an exact average for an even-sized sample."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Nearest-rank percentile over non-negative integers."""
    ordered = sorted(values)
    if not ordered:
        return 0
    index = (len(ordered) * percent + 99) // 100 - 1
    return ordered[min(max(index, 0), len(ordered) - 1)]


def view(track):
    """Flatten an entity and its visual metrics for search and output."""
    data = domain.visual_metrics(track)
    data.update({
        "id": track.track_id, "bpm": track.bpm, "duration": track.duration,
        "style": track.style, "color": track.color, "zoom": track.zoom,
    })
    return data


def format_row(data):
    """Render one compact FILTER result row."""
    return ("ROW id=%s score=%d peak=%d energy=%d complexity=%d band=%s"
            % (data["id"], data["score"], data["peak"], data["energy"],
               data["complexity"], data["band"]))


def format_track(data):
    """Render one detailed REPORT record."""
    return ("TRACK id=%s bpm=%d duration=%d style=%s color=%s zoom=%d "
            "score=%d peak=%d energy=%d complexity=%d band=%s "
            "low=%d mid=%d high=%d"
            % (data["id"], data["bpm"], data["duration"], data["style"],
               data["color"], data["zoom"], data["score"], data["peak"],
               data["energy"], data["complexity"], data["band"],
               data["low"], data["mid"], data["high"]))


def aggregate_lines(repository):
    """Build the deterministic multi-track REPORT section."""
    tracks = repository.all_tracks()
    rows = [view(track) for track in tracks]
    scores = [row["score"] for row in rows]
    peaks = [row["peak"] for row in rows]
    focus = {"low": 0, "mid": 0, "high": 0}
    for row in rows:
        focus[row["band"]] += 1
    first = ("REPORT tracks=%d score_mean=%d score_median=%d score_p90=%d "
             "peak_mean=%d energy_total=%d complexity_max=%d "
             "focus_low=%d focus_mid=%d focus_high=%d"
             % (len(rows), mean(scores), median(scores), percentile(scores, 90),
                mean(peaks), sum(row["energy"] for row in rows),
                max(row["complexity"] for row in rows),
                focus["low"], focus["mid"], focus["high"]))
    style_line = "STYLE " + " ".join(
        "%s=%d" % (name, sum(1 for row in rows if row["style"] == name))
        for name in sorted(domain.STYLES))
    color_line = "COLOR " + " ".join(
        "%s=%d" % (name, sum(1 for row in rows if row["color"] == name))
        for name in sorted(domain.COLORS))
    return [first, style_line, color_line]
